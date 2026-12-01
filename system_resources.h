
/**
 * @file system_resources.h
 * @brief Shared FreeRTOS resources for all firmware modules.
 */

#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "sensor_task.h"
#include "feature_task.h"
#include "mqtt_task.h"
#include "health_task.h"

// Shared queue handles
extern QueueHandle_t rawSampleQueue;
extern QueueHandle_t featureQueue;
extern QueueHandle_t telemetryQueue;

// Shared system diagnostic counters
extern SystemHealthCounters healthCounters;
