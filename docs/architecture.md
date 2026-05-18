# Architecture

## High-Level Flow

```text
Sensors or mock functions
        |
        v
ESP32 firmware
        |
        +--> Local validation
        +--> Local control logic
        +--> Simulated pump control
        |
        v
JSON telemetry
        |
        +--> Serial Monitor now
        +--> MQTT later
        `--> REST later
        |
        v
Dashboard, alerts, and remote commands
```

## Current Stage

The current firmware runs entirely in mock mode. Sensor functions generate sample values, the ESP32 applies edge rules, and telemetry is printed as JSON. This keeps the software architecture stable before hardware arrives.

## Main Modules

- Sensor input layer: mock now, physical sensors later
- Validation layer: rejects impossible readings
- Control layer: decides irrigation and alert states
- Actuator layer: simulated pump now, relay-driven pump later
- Telemetry layer: creates one stable JSON payload
- Connectivity layer: WiFi, MQTT, and REST placeholders for later implementation

## Design Decisions

- Edge control remains local so the greenhouse can still react if the network fails.
- `millis()` is used instead of `delay()` so timing remains non-blocking.
- Telemetry schema is defined early so dashboard work can proceed in parallel.
- Safety conditions outrank comfort conditions. Sensor faults and low water stop the pump before any irrigation decision is made.
