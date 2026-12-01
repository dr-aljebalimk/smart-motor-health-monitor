
#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "feature_task.h"
#include "system_resources.h"

// Expected: approximately 100 samples per second.
// 128 provides some safety margin.
#define MAX_WINDOW_SAMPLES 128

// Store raw acceleration samples for one measurement window.
static float samplesX[MAX_WINDOW_SAMPLES];
static float samplesY[MAX_WINDOW_SAMPLES];
static float samplesZ[MAX_WINDOW_SAMPLES];

// Temperature accumulators
static float sumTemperature = 0.0f;
static float maximumTemperature = 0.0f;
static uint32_t temperatureCount = 0;

// Window information
static uint32_t sampleCount = 0;
static uint32_t windowStartMs = 0;


// Reset measurements for a new window
static void resetWindow() {

    sampleCount = 0;

    sumTemperature = 0.0f;
    maximumTemperature = 0.0f;

    temperatureCount = 0;
}


// Initialize FeatureTask
void featureTaskInit(void) {

    resetWindow();

    windowStartMs = millis();

    Serial.println("[INIT] FeatureTask initialized.");
}


// FreeRTOS feature extraction task
void featureTask(void *parameters) {

    Serial.println("[TASK] FeatureTask started.");

    RawSensorSample sample;

    while (true) {

        // --------------------------------
        // 1. RECEIVE RAW SENSOR DATA
        // --------------------------------

        if (xQueueReceive(
                rawSampleQueue,
                &sample,
                pdMS_TO_TICKS(20)
            ) == pdPASS) {

            // Store acceleration while space remains.
            if (sampleCount < MAX_WINDOW_SAMPLES) {

                samplesX[sampleCount] = sample.vibrationX;
                samplesY[sampleCount] = sample.vibrationY;
                samplesZ[sampleCount] = sample.vibrationZ;

                sampleCount++;
            }

            // --------------------------------
            // 2. COLLECT VALID TEMPERATURE DATA
            // --------------------------------

            if (isfinite(sample.temperatureC)) {

                sumTemperature += sample.temperatureC;

                if (temperatureCount == 0 ||
                    sample.temperatureC > maximumTemperature) {

                    maximumTemperature = sample.temperatureC;
                }

                temperatureCount++;
            }
        }


        // --------------------------------
        // 3. CHECK MEASUREMENT WINDOW
        // --------------------------------

        uint32_t currentTime = millis();

        if (currentTime - windowStartMs >= FEATURE_PERIOD_MS
            && sampleCount > 0) {

            FeatureVector features;


            // --------------------------------
            // 4. CALCULATE MEAN OF EACH AXIS
            // --------------------------------

            float meanX = 0.0f;
            float meanY = 0.0f;
            float meanZ = 0.0f;

            for (uint32_t i = 0; i < sampleCount; i++) {

                meanX += samplesX[i];
                meanY += samplesY[i];
                meanZ += samplesZ[i];
            }

            meanX /= sampleCount;
            meanY /= sampleCount;
            meanZ /= sampleCount;


            // --------------------------------
            // 5. REMOVE STATIONARY COMPONENT
            // --------------------------------

            float sumMagnitude = 0.0f;
            float sumMagnitudeSquared = 0.0f;

            float minimumMagnitude = 0.0f;
            float maximumMagnitude = 0.0f;

            for (uint32_t i = 0; i < sampleCount; i++) {

                float dynamicX = samplesX[i] - meanX;
                float dynamicY = samplesY[i] - meanY;
                float dynamicZ = samplesZ[i] - meanZ;

                float magnitude = sqrtf(
                    dynamicX * dynamicX +
                    dynamicY * dynamicY +
                    dynamicZ * dynamicZ
                );

                if (i == 0) {

                    minimumMagnitude = magnitude;
                    maximumMagnitude = magnitude;

                } else {

                    if (magnitude < minimumMagnitude) {
                        minimumMagnitude = magnitude;
                    }

                    if (magnitude > maximumMagnitude) {
                        maximumMagnitude = magnitude;
                    }
                }

                sumMagnitude += magnitude;

                sumMagnitudeSquared += magnitude * magnitude;
            }


            // --------------------------------
            // 6. CALCULATE VIBRATION FEATURES
            // --------------------------------

            features.vibrationRms = sqrtf(
                sumMagnitudeSquared / sampleCount
            );

            features.vibrationPeakToPeak =
                maximumMagnitude - minimumMagnitude;

            features.vibrationMean =
                sumMagnitude / sampleCount;

            float variance =
                (sumMagnitudeSquared / sampleCount) -
                (features.vibrationMean * features.vibrationMean);

            if (variance < 0.0f) {
                variance = 0.0f;
            }

            features.vibrationStdDev = sqrtf(variance);


            // --------------------------------
            // 7. CALCULATE TEMPERATURE FEATURES
            // --------------------------------

            if (temperatureCount > 0) {

                features.temperatureMean =
                    sumTemperature / temperatureCount;

                features.temperatureMax =
                    maximumTemperature;

            } else {

                features.temperatureMean = NAN;
                features.temperatureMax = NAN;
            }


            // --------------------------------
            // 8. RECORD WINDOW INFORMATION
            // --------------------------------

            features.sampleCount = sampleCount;

            features.windowStartMs = windowStartMs;

            features.windowEndMs = currentTime;


            // --------------------------------
            // 9. SEND FEATURES TO INFERENCE TASK
            // --------------------------------

            healthCounters.featureVectorsGenerated++;

            if (xQueueSend(featureQueue, &features, 0) != pdPASS) {

                healthCounters.featureQueueOverflows++;
            }


            // --------------------------------
            // 10. PREPARE NEXT WINDOW
            // --------------------------------

            windowStartMs = currentTime;

            resetWindow();
        }
    }
}
