
/**
 * @file mqtt_task.h
 * @brief Interface for telemetry and MQTT communication.
 *
 * Milestone 1 uses Serial Monitor.
 * Actual MQTT communication comes later.
 */

#pragma once

#include <stdint.h>

#include "inference_task.h"

/**
 * Complete telemetry message.
 *
 * Combines extracted features and motor diagnosis.
 */
typedef struct {

    InferenceResult inference;

    FeatureVector features;

} TelemetryMessage;

/**
 * Initialize the communication module.
 */
void mqttTaskInit(void);

/**
 * FreeRTOS task responsible for telemetry.
 */
void mqttTask(void *parameters);
