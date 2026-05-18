# Test Plan

## Mock-Mode Firmware Tests

| Test ID | Scenario | Expected Result |
| --- | --- | --- |
| T01 | Boot firmware | Clear boot log appears with version and device ID |
| T02 | Regular loop | JSON telemetry appears every two seconds |
| T03 | Soil moisture below 35% and water above 20% | Pump turns `ON` and `edge_state` becomes `IRRIGATION_ACTIVE` |
| T04 | Pump active for five seconds | Pump returns `OFF` automatically |
| T05 | Water level below 20% | Pump is forced `OFF`, `LOW_WATER` alert raised |
| T06 | Temperature above 35 C and humidity below 40% | `HEAT_STRESS` alert raised |
| T07 | Impossible value such as humidity 150% | Pump stays `OFF`, `SENSOR_FAULT` raised |
| T08 | Network placeholder inactive | Local control still operates |

## Hardware Integration Tests Later

- Verify each real sensor reads within expected range.
- Calibrate dry and wet soil values.
- Confirm water level readings match actual tank levels.
- Confirm relay switching works without resetting the ESP32.
- Confirm pump does not run when tank is low.
- Confirm alerts arrive through chosen network channel.

## Evidence To Capture

- Serial Monitor screenshots
- Example JSON payloads
- Photos of wiring
- Calibration notes
- Pass/fail table for each test
