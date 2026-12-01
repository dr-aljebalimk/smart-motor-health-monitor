
/**
 * @file feature_task.h
 * @brief Interface for vibration and temperature
 *        feature extraction.
 */

#pragma once

#include <stdint.h>
#include "sensor_task.h"

/**
 * Features extracted from one analysis window.
 */
typedef struct {

    // Vibration features
    float vibrationRms;
    float vibrationPeakToPeak;
    float vibrationMean;
    float vibrationStdDev;

    // Temperature features
    float temperatureMean;
    float temperatureMax;

    // Window information
    uint32_t sampleCount;
    uint32_t windowStartMs;
    uint32_t windowEndMs;

} FeatureVector;

/**
 * Initialize the feature extraction module.
 */
void featureTaskInit(void);

/**
 * FreeRTOS task responsible for calculating features.
 */
void featureTask(void *parameters);
