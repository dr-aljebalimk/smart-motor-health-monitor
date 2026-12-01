# Smart Motor Health Monitor
### ESP32 • FreeRTOS • Embedded Sensing • Predictive Maintenance

An embedded motor condition-monitoring prototype built around the ESP32, using FreeRTOS multitasking, vibration analysis and temperature monitoring to identify abnormal operating conditions.

**Current milestone: 1.0 — Embedded Monitoring Foundation**

---

## Project Overview

Industrial motors can develop abnormal operating conditions such as excessive vibration and overheating. This project explores an embedded monitoring architecture capable of acquiring sensor data, extracting vibration features and classifying motor operating conditions.

The prototype is developed and tested using the Wokwi ESP32 simulator.

## System Architecture

The firmware is organized into five concurrent FreeRTOS tasks:

| Task | Responsibility |
|---|---|
| SensorTask | Acquires MPU6050 and DS18B20 readings |
| FeatureTask | Calculates vibration and temperature features |
| InferenceTask | Performs rule-based motor condition classification |
| MqttTask | Prepares and reports telemetry through Serial |
| HealthTask | Monitors task counters and queue overflows |

Three FreeRTOS queues transfer data between processing stages:

- `rawSampleQueue`
- `featureQueue`
- `telemetryQueue`


```mermaid
flowchart TD
    A["ESP32 + MPU6050 + DS18B20"]

    subgraph RTOS["FreeRTOS Tasks"]
        B["SensorTask"]
        C["FeatureTask"]
        D["InferenceTask"]
        E["MqttTask"]
        F["HealthTask"]
    end

    A --> B
    B -->|"rawSampleQueue"| C
    C -->|"featureQueue"| D
    D -->|"telemetryQueue"| E

    F -.->|"Monitors system counters"| B
    F -.-> C
    F -.-> D
    F -.-> E

    E --> G["Serial Monitor"]
```

## Hardware and Technologies

### Hardware / Simulation
- ESP32 DevKit V1
- MPU6050 accelerometer and gyroscope
- DS18B20 temperature sensor
- Wokwi simulation environment
### Wokwi Hardware Simulation

![ESP32 motor monitoring circuit](docs/images/wokwi-circuit.png)
### Software
- C++
- Arduino framework
- FreeRTOS
- Adafruit MPU6050 library
- OneWire
- DallasTemperature

## Signal Processing

The firmware extracts the following features over approximately one-second measurement windows:

- Vibration RMS
- Peak-to-peak vibration
- Mean vibration magnitude
- Vibration standard deviation
- Mean temperature
- Maximum temperature

The acceleration processing removes the per-window mean of each axis to reduce the contribution of stationary gravity and DC offset.

## Motor Condition Classification

The current implementation uses a rule-based classifier.

| Condition | Detection principle |
|---|---|
| NORMAL | Measurements below configured thresholds |
| WARNING | Vibration exceeds warning threshold |
| IMBALANCE | Vibration exceeds fault threshold |
| OVERHEAT | Temperature reaches the thermal fault threshold |

Consecutive detection and recovery counters help avoid reacting to isolated abnormal measurements.

**Note:** IMBALANCE is currently a rule-based label for excessive vibration. The prototype does not yet distinguish imbalance from bearing defects, misalignment or other vibration sources.

## Simulation Validation — Milestone 1

The following controlled scenarios were tested in Wokwi:

| Test scenario | Observed result |
|---|---|
| Stationary sensor | NORMAL |
| Moderate injected vibration | WARNING |
| Stronger injected vibration | IMBALANCE |
| Elevated temperature (80°C) | OVERHEAT |
| Return to normal conditions | NORMAL |

The vibration tests used a temporary software-generated sinusoidal signal. This validates the processing and classification pipeline, not physical motor vibration performance.

## Current Development Status

**Implemented**
- Five-task FreeRTOS architecture
- MPU6050 acquisition
- DS18B20 acquisition
- Window-based vibration feature extraction
- Gravity/DC-offset reduction
- Rule-based fault classification
- Consecutive detection and recovery
- System health counters
- Wokwi simulation tests

**Planned**
- MQTT communication with a broker
- Remote telemetry and live dashboard
- Collection of vibration datasets
- TinyML model training and evaluation
- Edge deployment and performance benchmarking
- Physical hardware validation

## Repository Structure

The current firmware modules are organized by task:

- `main.cpp` — application entry point
- `config.h` — system configuration
- `system_resources.h` — shared FreeRTOS resources
- `sensor_task.*` — sensor acquisition
- `feature_task.*` — signal feature extraction
- `inference_task.*` — condition classification
- `mqtt_task.*` — telemetry reporting
- `health_task.*` — system health monitoring
- `diagram.json` — Wokwi circuit configuration
- `libraries.txt` — simulation dependencies

## Running the Simulation

1. Open the project in Wokwi.
2. Use the ESP32 DevKit V1 simulation.
3. Install the dependencies listed in `libraries.txt`.
4. Start the simulation.
5. Open the Serial Monitor to inspect sensor readings, motor condition and system health reports.

## Engineering Scope and Limitations

This is an educational engineering prototype developed in simulation.

- The current classifier is rule-based, not a trained AI model.
- MQTT networking is not yet implemented; telemetry is currently reported through Serial.
- Simulated vibration signals do not establish real-world diagnostic accuracy.
- The current sampling and filtering configuration is intended for architectural demonstration, not comprehensive bearing-fault frequency analysis.
- Industrial deployment requires physical testing, calibrated thresholds and validated datasets.

## Development Roadmap

- [x] Milestone 1 — FreeRTOS monitoring foundation
- [ ] Milestone 2 — Wi-Fi and MQTT telemetry
- [ ] Milestone 3 — Real-time monitoring dashboard
- [ ] Milestone 4 — TinyML model development
- [ ] Milestone 5 — Edge deployment and optimization
- [ ] Milestone 6 — Physical validation and final documentation

---

**Author:** Malek Al Jebali

**License:** MIT
