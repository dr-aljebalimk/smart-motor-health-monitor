#pragma once

#include <stdint.h>

// DEVICE IDENTITY
#define DEVICE_ID                       "motor-node-01"
#define FIRMWARE_VERSION                "1.0.0-milestone-1"

// FREERTOS TASK PRIORITIES
#define SENSOR_TASK_PRIORITY            5
#define FEATURE_TASK_PRIORITY           4
#define INFERENCE_TASK_PRIORITY         3
#define MQTT_TASK_PRIORITY              3
#define HEALTH_TASK_PRIORITY            2

// TASK STACK SIZES (words)
#define SENSOR_TASK_STACK_SIZE          4096
#define FEATURE_TASK_STACK_SIZE         6144
#define INFERENCE_TASK_STACK_SIZE       8192
#define MQTT_TASK_STACK_SIZE            8192
#define HEALTH_TASK_STACK_SIZE          4096

// TIMING CONFIGURATION
#define SENSOR_PERIOD_MS                10
#define FEATURE_PERIOD_MS               1000
#define INFERENCE_PERIOD_MS             1000
#define MQTT_TELEMETRY_PERIOD_MS        5000
#define HEALTH_CHECK_PERIOD_MS          10000

// QUEUE CAPACITIES
#define RAW_SAMPLE_QUEUE_LENGTH         32
#define FEATURE_QUEUE_LENGTH            4
#define TELEMETRY_QUEUE_LENGTH          8

// VIRTUAL MOTOR PARAMETERS
#define VIBRATION_BASE_RMS              0.35f
#define VIBRATION_NOISE_STDDEV          0.03f
#define TEMPERATURE_BASE_C              45.0f
#define TEMPERATURE_NOISE_STDDEV        0.5f

// CLASSICAL DETECTION THRESHOLDS
#define RMS_WARNING_THRESHOLD           0.55f
#define RMS_FAULT_THRESHOLD             0.80f
#define TEMPERATURE_WARNING_C           60.0f
#define TEMPERATURE_FAULT_C             75.0f

// ALARM STABILITY
#define ALARM_CONSECUTIVE_DETECTIONS    3
#define RECOVERY_CONSECUTIVE_DETECTIONS 5
