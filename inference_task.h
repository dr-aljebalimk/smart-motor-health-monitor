
/**
 * @file inference_task.h
 * @brief Interface for motor fault detection.
 *
 * Milestone 1 uses a placeholder inference stage.
 * Classical detection and TinyML will be developed later.
 */

#pragma once

#include <stdint.h>
#include "feature_task.h"

/**
 * Possible operating conditions of the motor.
 */
typedef enum {

    MOTOR_STATE_NORMAL = 0,
    MOTOR_STATE_WARNING,
    MOTOR_STATE_IMBALANCE,
    MOTOR_STATE_BEARING_FAULT,
    MOTOR_STATE_OVERHEAT,
    MOTOR_STATE_COUNT

} MotorState;

/**
 * Result produced by the inference module.
 */
typedef struct {

    MotorState predictedState;

    float confidence;

    uint32_t inferenceTimeUs;
    uint32_t timestampMs;

} InferenceResult;

/**
 * Convert a motor state into readable text.
 */
const char *motorStateToString(MotorState state);

/**
 * Initialize the inference module.
 */
void inferenceTaskInit(void);

/**
 * FreeRTOS task responsible for motor fault detection.
 */
void inferenceTask(void *parameters);
