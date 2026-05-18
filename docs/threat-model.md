# Threat Model

## Assets To Protect

- Sensor data
- Pump control
- WiFi credentials
- MQTT or REST credentials
- Device firmware
- Dashboard accounts

## Main Threats

| Threat | Risk | Planned Mitigation |
| --- | --- | --- |
| Unauthorized remote commands | Pump misuse or crop damage | Authenticated MQTT/REST access, server-side authorization |
| Credential exposure | Device takeover | Never hard-code production secrets in public code |
| Fake telemetry injection | Wrong dashboard decisions | Device authentication and validation |
| Network outage | Loss of cloud visibility | Local edge logic keeps running |
| Sensor failure | Unsafe automation | Sensor validation and actuator safe-off fallback |
| Pump dry-run | Hardware damage | Low-water rule forces pump off |
| Firmware confusion | Hard debugging | Include firmware version in every telemetry message |

## Security Principles

- Default to safe actuator state on faults.
- Separate connectivity code from sensor and control logic.
- Use encrypted transport when internet connectivity is added.
- Limit commands to authenticated users and validated payloads.
- Log important state changes for later review.
