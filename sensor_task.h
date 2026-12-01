
/**
 * @file sensor_task.h
 * @brief Virtual motor sensor acquisition interface.
 */

#pragma once

#include <stdint.h>

/**
 * Raw measurement produced by the virtual motor.
 */
typedef struct {

    float vibrationX;
    float vibrationY;
    float vibrationZ;

    float temperatureC;

    uint32_t timestampMs;
    uint32_t sampleIndex;

} RawSensorSample;

/**
 * Initialize the virtual motor model.
 */
void sensorTaskInit(void);

/**
 * FreeRTOS task responsible for sensor acquisition.
 */
void sensorTask(void *parameters);
