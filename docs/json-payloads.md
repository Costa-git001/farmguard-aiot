# JSON Payloads

## Telemetry Schema

```json
{
  "device_id": "farmguard-ABCD12345678",
  "timestamp": 12000,
  "firmware_version": "0.1.0-mock",
  "temperature_c": 29.45,
  "humidity_percent": 63.10,
  "soil_moisture_percent": 31.25,
  "water_level_percent": 52.40,
  "light_percent": 71.80,
  "pump_status": "ON",
  "edge_state": "IRRIGATION_ACTIVE",
  "error_code": "NONE"
}
```

## Field Meaning

| Field | Meaning |
| --- | --- |
| `device_id` | Unique ESP32-derived identifier |
| `timestamp` | `millis()` value in mock stage; later replace with synchronized time |
| `firmware_version` | Version string for support and debugging |
| `temperature_c` | Air temperature in Celsius |
| `humidity_percent` | Relative humidity |
| `soil_moisture_percent` | Soil moisture estimate from 0 to 100 |
| `water_level_percent` | Tank level estimate from 0 to 100 |
| `light_percent` | Light intensity estimate from 0 to 100 |
| `pump_status` | `ON` or `OFF` |
| `edge_state` | Main local operating state |
| `error_code` | Current alert code: `NONE`, `LOW_WATER`, `HEAT_STRESS`, or `SENSOR_FAULT` |

## Edge States

- `NORMAL`
- `IRRIGATION_ACTIVE`
- `LOW_WATER`
- `HEAT_STRESS`
- `SENSOR_FAULT`

`edge_state` and `error_code` are separate on purpose. For example, the pump can be in `IRRIGATION_ACTIVE` while `error_code` is still `HEAT_STRESS`.

## Future Command Example

```json
{
  "command": "SET_PUMP",
  "value": "ON",
  "requested_by": "dashboard-user"
}
```

Remote commands are not active yet; the firmware currently contains a placeholder handler only.
