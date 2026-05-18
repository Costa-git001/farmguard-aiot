# User Manual

## What The System Does

FarmGuard-AIoT monitors greenhouse conditions, evaluates irrigation needs locally, and reports structured telemetry for later dashboard use.

## Current Mock Stage

At this stage, the firmware uses simulated sensor values. The pump is also simulated, so no physical switching occurs yet.

## How To Observe Operation

1. Open the firmware in Arduino IDE.
2. Upload it to an ESP32 when available.
3. Open Serial Monitor at `115200` baud.
4. Read the boot log.
5. Watch each JSON telemetry line.

## Meaning Of Main States

- `NORMAL`: No current problem detected
- `IRRIGATION_ACTIVE`: Soil is dry and the pump cycle is running
- `LOW_WATER`: Tank level is too low for safe pumping
- `HEAT_STRESS`: Hot and dry air conditions detected
- `SENSOR_FAULT`: One or more readings are impossible

## Safe Behavior

- The pump turns off automatically after five seconds.
- The pump will not run if water level is below 20%.
- The pump will not run if sensor readings are invalid.

## Later User Actions

Once dashboard support is added, users should be able to:

- View live readings
- Inspect alerts
- See pump status
- Send allowed remote commands
- Review device and firmware information
