
#include <Arduino.h>
#include <math.h>
#include <Wire.h>

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "config.h"
#include "sensor_task.h"
#include "system_resources.h"

// ------------------------------
// SENSOR CONFIGURATION
// ------------------------------

#define MPU_SDA_PIN 21
#define MPU_SCL_PIN 22
#define DS18B20_PIN 4

static Adafruit_MPU6050 mpu;

static OneWire oneWire(DS18B20_PIN);
static DallasTemperature temperatureSensor(&oneWire);

// Sensor status
static bool mpuReady = false;

// Temperature reading management
static float lastTemperatureC = NAN;
static uint32_t lastTemperatureReadMs = 0;
static uint32_t sampleIndex = 0;

// ------------------------------
// INITIALIZATION
// ------------------------------

void sensorTaskInit(void) {

    sampleIndex = 0;

    // Initialize I2C communication
    Wire.begin(MPU_SDA_PIN, MPU_SCL_PIN);

    // Initialize MPU6050
    if (mpu.begin()) {

        mpuReady = true;

        mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
        mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

        Serial.println("[INIT] MPU6050 detected.");

    } else {

        Serial.println("[ERROR] MPU6050 not detected!");
    }

    // Initialize DS18B20
    temperatureSensor.begin();

    temperatureSensor.setResolution(9);
    temperatureSensor.setWaitForConversion(false);

    temperatureSensor.requestTemperatures();

    lastTemperatureReadMs = millis();

    Serial.println("[INIT] DS18B20 initialized.");
    Serial.println("[INIT] SensorTask initialized.");
}

// ------------------------------
// FREERTOS SENSOR TASK
// ------------------------------

void sensorTask(void *parameters) {

    TickType_t lastWakeTime = xTaskGetTickCount();

    const TickType_t taskPeriod =
        pdMS_TO_TICKS(SENSOR_PERIOD_MS);

    uint32_t lastPrintMs = 0;

    Serial.println("[TASK] SensorTask started.");

    while (true) {

        uint32_t currentTime = millis();

        // Stop sensor acquisition if MPU6050 failed
        if (!mpuReady) {

            vTaskDelayUntil(&lastWakeTime, taskPeriod);
            continue;
        }

        // --------------------------
        // READ MPU6050
        // --------------------------

        sensors_event_t acceleration;
        sensors_event_t gyroscope;
        sensors_event_t sensorTemperature;

        mpu.getEvent(
            &acceleration,
            &gyroscope,
            &sensorTemperature
        );

        float vibrationX = acceleration.acceleration.x;
        float vibrationY = acceleration.acceleration.y;
        float vibrationZ = acceleration.acceleration.z;
      
        // --------------------------
        // READ DS18B20
        // --------------------------

        if (currentTime - lastTemperatureReadMs >= 100) {

            float measuredTemperature =
                temperatureSensor.getTempCByIndex(0);

            if (measuredTemperature != DEVICE_DISCONNECTED_C) {
                lastTemperatureC = measuredTemperature;
            }

            temperatureSensor.requestTemperatures();

            lastTemperatureReadMs = currentTime;
        }

        // --------------------------
        // PACKAGE SENSOR DATA
        // --------------------------

        RawSensorSample sample;

        sample.vibrationX = vibrationX;
        sample.vibrationY = vibrationY;
        sample.vibrationZ = vibrationZ;

        sample.temperatureC = lastTemperatureC;

        sample.timestampMs = currentTime;
        sample.sampleIndex = sampleIndex++;

        // --------------------------
        // SEND DATA TO QUEUE
        // --------------------------

        if (xQueueSend(rawSampleQueue, &sample, 0) == pdPASS) {

            healthCounters.sensorSamplesGenerated++;

        } else {

            healthCounters.sensorQueueOverflows++;
        }

        // --------------------------
        // DEBUG OUTPUT
        // --------------------------

        if (currentTime - lastPrintMs >= 1000) {

            Serial.print("[SENSOR] X: ");
            Serial.print(vibrationX, 2);

            Serial.print(" | Y: ");
            Serial.print(vibrationY, 2);

            Serial.print(" | Z: ");
            Serial.print(vibrationZ, 2);

            Serial.print(" | Temperature: ");
            Serial.println(lastTemperatureC);

            lastPrintMs = currentTime;
        }

        // Maintain sampling period
        vTaskDelayUntil(&lastWakeTime, taskPeriod);
    }
}
