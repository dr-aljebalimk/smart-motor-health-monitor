
/**
 * @file health_task.h
 * @brief Interface for system health monitoring.
 */

#pragma once

#include <stdint.h>

/**
 * Runtime statistics of the embedded system.
 */
typedef struct {

    uint32_t sensorSamplesGenerated;

    uint32_t sensorQueueOverflows;

    uint32_t featureVectorsGenerated;

    uint32_t featureQueueOverflows;

    uint32_t inferenceResultsGenerated;

    uint32_t telemetryQueueOverflows;

    uint32_t mqttMessagesPrepared;

    uint32_t healthReportsGenerated;

} SystemHealthCounters;

/**
 * Initialize system health monitoring.
 */
void healthTaskInit(void);

/**
 * FreeRTOS task responsible for system diagnostics.
 */
void healthTask(void *parameters);
