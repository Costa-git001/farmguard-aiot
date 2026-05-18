# FarmGuard-AIoT

FarmGuard-AIoT is a smart agriculture and greenhouse monitoring project built around the ESP32. The first development stage uses mock sensor data so the software, control logic, dashboard design, documentation, and testing workflow can be completed before the physical apparatus arrives.

## Problem Statement

Small farms and greenhouses often rely on manual observation for irrigation and environmental monitoring. This can cause delayed watering, unnoticed heat stress, and avoidable crop damage. FarmGuard-AIoT aims to provide low-cost local automation, remote visibility, and safer decision-making using edge logic on an ESP32.

## Repository Structure

```text
farmguard-aiot/
|-- firmware/
|   `-- farmguard_aiot/
|       `-- farmguard_aiot.ino
|-- dashboard/
|   `-- README.md
|-- docs/
|   |-- architecture.md
|   |-- bill-of-materials.md
|   |-- json-payloads.md
|   |-- pin-mapping.md
|   |-- test-plan.md
|   |-- threat-model.md
|   `-- user-manual.md
|-- evidence/
|   `-- README.md
`-- README.md
```

## Features

- Mock-mode sensor simulation for temperature, humidity, soil moisture, water level, and light level
- Non-blocking firmware loop using `millis()`
- Edge control logic for irrigation and safety alerts
- Simulated pump actuator with five-second watering cycles
- Device identity generation from the ESP32 chip ID
- Firmware version tracking
- Structured JSON telemetry output over Serial
- Placeholder functions for future real sensor, WiFi, MQTT, and REST integration
- Safe fallback behavior when readings are impossible
- Documentation for architecture, payloads, security, testing, hardware, and use

## Hardware Required Later

- ESP32 development board
- DHT22 or equivalent temperature/humidity sensor
- Capacitive soil moisture sensor
- Water level sensor or ultrasonic tank-level sensor
- LDR module or light sensor module
- Relay module or MOSFET driver
- Small DC water pump
- External pump power supply
- Breadboard, jumper wires, tubing, and enclosure materials

See [docs/bill-of-materials.md](docs/bill-of-materials.md) for a fuller starter list.

## How Mock Sensor Mode Works

The firmware currently generates changing but realistic sample values in software. Each simulated sensor has its own placeholder function, such as `readTemperatureC()` and `readSoilMoisturePercent()`. Later, those functions can be replaced with real sensor reads while the control logic, telemetry schema, and dashboard contract remain unchanged.

Mock mode is useful because it lets you:

- Build and test the whole software flow before hardware delivery
- Confirm alert behavior and pump timing
- Develop the dashboard against stable JSON messages
- Collect screenshots and serial logs for project evidence

## How To Run And Test The Firmware

1. Install Arduino IDE 2.x.
2. Install ESP32 board support from Espressif in the Arduino Boards Manager.
3. Open `firmware/farmguard_aiot/farmguard_aiot.ino`.
4. Select an ESP32 board when hardware is available. Until then, read and review the code or use an online simulator if preferred.
5. Upload the sketch to the ESP32 once available.
6. Open Serial Monitor at `115200` baud.
7. Confirm the boot log appears, followed by JSON telemetry every two seconds.
8. Watch for:
   - `IRRIGATION_ACTIVE` when soil moisture is below 35% and water is available
   - `LOW_WATER` when water level is below 20%
   - `HEAT_STRESS` when temperature is above 35 C and humidity is below 40%
   - `SENSOR_FAULT` if any impossible reading is detected

See [docs/test-plan.md](docs/test-plan.md) for structured test cases.

## Future Hardware Integration Plan

1. Connect the sensors using the planned pin map.
2. Replace each mock sensor function with real sensor reads.
3. Calibrate raw values into percentages and physical units.
4. Add WiFi credentials through a secure configuration method.
5. Implement MQTT publish/subscribe or REST requests.
6. Verify alerts, pump control, and fallback behavior with real-world tests.
7. Record screenshots, serial logs, wiring photos, and test results in `evidence/`.

## Expected Dashboard Features

- Live sensor cards and historical charts
- Pump status display
- Alert timeline
- Device online/offline state
- Manual pump override command
- Threshold configuration view
- Firmware version and device ID display
- Exportable telemetry logs

The dashboard folder currently contains planning notes so frontend work can begin independently of hardware.

## Security And Reliability Features

- Local edge decisions continue even if the network is unavailable
- Pump is forced off during low-water and sensor-fault conditions
- Device ID and firmware version are included in every telemetry frame
- Planned MQTT/REST authentication placeholders are separated from sensor logic
- Threat modeling is documented before internet exposure
- Non-blocking timing avoids freezing the device during actuator cycles

## Main Firmware File

- [firmware/farmguard_aiot/farmguard_aiot.ino](firmware/farmguard_aiot/farmguard_aiot.ino)

## Documentation

- [Architecture](docs/architecture.md)
- [Pin Mapping](docs/pin-mapping.md)
- [JSON Payloads](docs/json-payloads.md)
- [Threat Model](docs/threat-model.md)
- [Test Plan](docs/test-plan.md)
- [Bill of Materials](docs/bill-of-materials.md)
- [User Manual](docs/user-manual.md)
