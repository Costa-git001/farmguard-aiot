# Dashboard Plan

The dashboard will consume the telemetry format described in `docs/json-payloads.md`.

## Planned Views

- Live overview cards for all sensor values
- Trend charts for temperature, humidity, soil moisture, water level, and light
- Current pump state and latest edge state
- Active alert banner
- Device metadata panel with device ID and firmware version
- Manual command area for future pump override and threshold updates

## Suggested Stack Options

- Simple beginner route: Node-RED dashboard
- Web application route: HTML/CSS/JavaScript with REST
- IoT platform route: ThingsBoard, Blynk, or similar

The folder is intentionally lightweight for now so the data contract can stabilize before UI work begins.
