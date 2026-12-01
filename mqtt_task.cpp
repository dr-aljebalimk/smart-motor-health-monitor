
#include <Arduino.h>

#include "config.h"
#include "mqtt_task.h"
#include "system_resources.h"


// Initialize MqttTask
void mqttTaskInit(void) {

    Serial.println("[INIT] MqttTask initialized.");
}


// FreeRTOS telemetry task
void mqttTask(void *parameters) {

    Serial.println("[TASK] MqttTask started.");

    TelemetryMessage message;

    while (true) {

        // Wait for telemetry data from InferenceTask
        if (xQueueReceive(
                telemetryQueue,
                &message,
                portMAX_DELAY
            ) == pdPASS) {

            // Display telemetry periodically
            static uint32_t lastPrintTime = 0;

            uint32_t currentTime = millis();

            if (currentTime - lastPrintTime >=
                MQTT_TELEMETRY_PERIOD_MS) {

                Serial.println();
                Serial.println("========== MOTOR TELEMETRY ==========");

                Serial.print("Device ID: ");
                Serial.println(DEVICE_ID);

                Serial.print("Motor State: ");
                Serial.println(
                    motorStateToString(
                        message.inference.predictedState
                    )
                );

                Serial.print("Vibration RMS: ");
                Serial.println(
                    message.features.vibrationRms,
                    4
                );

                Serial.print("Peak-to-Peak: ");
                Serial.println(
                    message.features.vibrationPeakToPeak,
                    4
                );

                Serial.print("Vibration Mean: ");
                Serial.println(
                    message.features.vibrationMean,
                    4
                );

                Serial.print("Vibration StdDev: ");
                Serial.println(
                    message.features.vibrationStdDev,
                    4
                );

                Serial.print("Temperature Mean: ");
                Serial.print(
                    message.features.temperatureMean,
                    2
                );
                Serial.println(" C");

                Serial.print("Temperature Max: ");
                Serial.print(
                    message.features.temperatureMax,
                    2
                );
                Serial.println(" C");

                Serial.print("Inference Time: ");
                Serial.print(
                    message.inference.inferenceTimeUs
                );
                Serial.println(" us");

                Serial.print("Samples in Window: ");
                Serial.println(
                    message.features.sampleCount
                );

                Serial.println("=====================================");

                lastPrintTime = currentTime;

                healthCounters.mqttMessagesPrepared++;
            }
        }
    }
}
