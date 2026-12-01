
#include <Arduino.h>

#include "config.h"
#include "health_task.h"
#include "system_resources.h"


// Initialize HealthTask
void healthTaskInit(void) {

    Serial.println("[INIT] HealthTask initialized.");
}


// FreeRTOS system monitoring task
void healthTask(void *parameters) {

    Serial.println("[TASK] HealthTask started.");

    while (true) {

        // Wait before generating the next health report
        vTaskDelay(pdMS_TO_TICKS(HEALTH_CHECK_PERIOD_MS));

        Serial.println();
        Serial.println("========== SYSTEM HEALTH ==========");

        Serial.print("Sensor samples: ");
        Serial.println(healthCounters.sensorSamplesGenerated);

        Serial.print("Sensor queue overflows: ");
        Serial.println(healthCounters.sensorQueueOverflows);

        Serial.print("Feature vectors: ");
        Serial.println(healthCounters.featureVectorsGenerated);

        Serial.print("Feature queue overflows: ");
        Serial.println(healthCounters.featureQueueOverflows);

        Serial.print("Inference results: ");
        Serial.println(healthCounters.inferenceResultsGenerated);

        Serial.print("Telemetry queue overflows: ");
        Serial.println(healthCounters.telemetryQueueOverflows);

        Serial.print("Telemetry reports prepared: ");
        Serial.println(healthCounters.mqttMessagesPrepared);

        Serial.println("===================================");

        healthCounters.healthReportsGenerated++;

        // Report possible queue problems
        if (healthCounters.sensorQueueOverflows > 0 ||
            healthCounters.featureQueueOverflows > 0 ||
            healthCounters.telemetryQueueOverflows > 0) {

            Serial.println("[WARNING] Queue overflow detected!");

        } else {

            Serial.println("[OK] No queue overflows detected.");
        }
    }
}
