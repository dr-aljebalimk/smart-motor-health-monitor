
#include <Arduino.h>

#include "config.h"
#include "inference_task.h"
#include "system_resources.h"

// Consecutive detection counters
static uint8_t warningCounter = 0;
static uint8_t recoveryCounter = 0;

// Current motor condition
static MotorState currentMotorState = MOTOR_STATE_NORMAL;


// --------------------------------
// INITIALIZATION
// --------------------------------

void inferenceTaskInit(void) {

    warningCounter = 0;
    recoveryCounter = 0;

    currentMotorState = MOTOR_STATE_NORMAL;

    Serial.println("[INIT] InferenceTask initialized.");
}


// --------------------------------
// MOTOR STATE TO TEXT
// --------------------------------

const char *motorStateToString(MotorState state) {

    switch (state) {

        case MOTOR_STATE_NORMAL:
            return "NORMAL";

        case MOTOR_STATE_WARNING:
            return "WARNING";

        case MOTOR_STATE_IMBALANCE:
            return "IMBALANCE";

        case MOTOR_STATE_BEARING_FAULT:
            return "BEARING_FAULT";

        case MOTOR_STATE_OVERHEAT:
            return "OVERHEAT";

        default:
            return "UNKNOWN";
    }
}


// --------------------------------
// RULE-BASED MOTOR CLASSIFICATION
// --------------------------------

static MotorState classifyMotor(const FeatureVector &features) {

    // Check for excessive temperature
    if (features.temperatureMean >= TEMPERATURE_FAULT_C ||
        features.temperatureMax >= TEMPERATURE_FAULT_C) {

        return MOTOR_STATE_OVERHEAT;
    }

    // Check for severe vibration
    if (features.vibrationRms >= RMS_FAULT_THRESHOLD) {

        return MOTOR_STATE_IMBALANCE;
    }

    // Check for abnormal vibration
    if (features.vibrationRms >= RMS_WARNING_THRESHOLD) {

        return MOTOR_STATE_WARNING;
    }

    return MOTOR_STATE_NORMAL;
}


// --------------------------------
// FREERTOS INFERENCE TASK
// --------------------------------

void inferenceTask(void *parameters) {

    Serial.println("[TASK] InferenceTask started.");

    FeatureVector features;

    while (true) {

        // Wait for extracted features
        if (xQueueReceive(
                featureQueue,
                &features,
                portMAX_DELAY
            ) == pdPASS) {

            uint32_t startTime = micros();

            // Classify current motor condition
            MotorState detectedState = classifyMotor(features);


            // --------------------------------
            // CONSECUTIVE DETECTION LOGIC
            // --------------------------------

            if (detectedState == MOTOR_STATE_NORMAL) {

                warningCounter = 0;

                // Prevent counter overflow
                if (recoveryCounter < RECOVERY_CONSECUTIVE_DETECTIONS) {
                    recoveryCounter++;
                }

                // Restore normal state after stable recovery
                if (recoveryCounter >= RECOVERY_CONSECUTIVE_DETECTIONS) {

                    currentMotorState = MOTOR_STATE_NORMAL;
                }

            } else {

                recoveryCounter = 0;

                // Prevent counter overflow
                if (warningCounter < ALARM_CONSECUTIVE_DETECTIONS) {
                    warningCounter++;
                }

                // Confirm abnormal condition
                if (warningCounter >= ALARM_CONSECUTIVE_DETECTIONS) {

                    currentMotorState = detectedState;
                }
            }


            // --------------------------------
            // PREPARE INFERENCE RESULT
            // --------------------------------

            InferenceResult result;

            result.predictedState = currentMotorState;

            // No trained AI model is running yet.
            // Therefore, no calibrated AI confidence is available.
            result.confidence = 0.0f;

            result.inferenceTimeUs = micros() - startTime;

            result.timestampMs = millis();


            // --------------------------------
            // UPDATE SYSTEM COUNTERS
            // --------------------------------

            healthCounters.inferenceResultsGenerated++;


            // --------------------------------
            // SEND DATA TO TELEMETRY TASK
            // --------------------------------

            TelemetryMessage message;

            message.inference = result;

            message.features = features;

            if (xQueueSend(telemetryQueue, &message, 0) != pdPASS) {

                healthCounters.telemetryQueueOverflows++;
            }
        }
    }
}
