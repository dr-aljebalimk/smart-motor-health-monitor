
/**
 * @file main.cpp
 * @brief Main initialization for Smart Motor Health Monitor.
 */

#include <Arduino.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

#include "config.h"
#include "system_resources.h"

#include "sensor_task.h"
#include "feature_task.h"
#include "inference_task.h"
#include "mqtt_task.h"
#include "health_task.h"

// ==================================================
// SHARED RESOURCES
// ==================================================

QueueHandle_t rawSampleQueue = nullptr;
QueueHandle_t featureQueue = nullptr;
QueueHandle_t telemetryQueue = nullptr;

SystemHealthCounters healthCounters = {0};

// ==================================================
// QUEUE CREATION
// ==================================================

static bool createSystemQueues() {

    rawSampleQueue = xQueueCreate(
        RAW_SAMPLE_QUEUE_LENGTH,
        sizeof(RawSensorSample)
    );

    featureQueue = xQueueCreate(
        FEATURE_QUEUE_LENGTH,
        sizeof(FeatureVector)
    );

    telemetryQueue = xQueueCreate(
        TELEMETRY_QUEUE_LENGTH,
        sizeof(TelemetryMessage)
    );

    if (rawSampleQueue == nullptr ||
        featureQueue == nullptr ||
        telemetryQueue == nullptr) {

        Serial.println("[ERROR] Queue creation failed!");

        return false;
    }

    Serial.println("[OK] All three queues created.");

    return true;
}

// ==================================================
// TASK CREATION
// ==================================================

static bool createSystemTasks() {

    bool success = true;

    if (xTaskCreate(
        sensorTask,
        "SensorTask",
        SENSOR_TASK_STACK_SIZE,
        nullptr,
        SENSOR_TASK_PRIORITY,
        nullptr
    ) != pdPASS) {
        success = false;
        Serial.println("[ERROR] SensorTask creation failed");
    }

    if (xTaskCreate(
        featureTask,
        "FeatureTask",
        FEATURE_TASK_STACK_SIZE,
        nullptr,
        FEATURE_TASK_PRIORITY,
        nullptr
    ) != pdPASS) {
        success = false;
        Serial.println("[ERROR] FeatureTask creation failed");
    }

    if (xTaskCreate(
        inferenceTask,
        "InferenceTask",
        INFERENCE_TASK_STACK_SIZE,
        nullptr,
        INFERENCE_TASK_PRIORITY,
        nullptr
    ) != pdPASS) {
        success = false;
        Serial.println("[ERROR] InferenceTask creation failed");
    }

    if (xTaskCreate(
        mqttTask,
        "MqttTask",
        MQTT_TASK_STACK_SIZE,
        nullptr,
        MQTT_TASK_PRIORITY,
        nullptr
    ) != pdPASS) {
        success = false;
        Serial.println("[ERROR] MqttTask creation failed");
    }

    if (xTaskCreate(
        healthTask,
        "HealthTask",
        HEALTH_TASK_STACK_SIZE,
        nullptr,
        HEALTH_TASK_PRIORITY,
        nullptr
    ) != pdPASS) {
        success = false;
        Serial.println("[ERROR] HealthTask creation failed");
    }

    return success;
}

// ==================================================
// ARDUINO INITIALIZATION
// ==================================================

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("SMART MOTOR HEALTH MONITOR");
    Serial.println("================================");

    Serial.print("Device: ");
    Serial.println(DEVICE_ID);

    Serial.print("Firmware: ");
    Serial.println(FIRMWARE_VERSION);

    Serial.println("[INIT] Initializing modules...");

    sensorTaskInit();
    featureTaskInit();
    inferenceTaskInit();
    mqttTaskInit();
    healthTaskInit();

    Serial.println("[INIT] Creating queues...");

    if (!createSystemQueues()) {
        Serial.println("[FATAL] System initialization stopped.");
        return;
    }

    Serial.println("[INIT] Creating FreeRTOS tasks...");

    if (!createSystemTasks()) {
        Serial.println("[FATAL] One or more tasks failed.");
        return;
    }

    Serial.println("[OK] All five tasks created.");
    Serial.println("[SYSTEM] Initialization complete.");
}

// ==================================================
// UNUSED ARDUINO LOOP
// ==================================================

void loop() {

    vTaskDelay(portMAX_DELAY);
}
