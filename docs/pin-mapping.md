# Pin Mapping

The project currently runs without physical hardware. This pin map is a planned starting point and can be adjusted after the exact sensors are purchased.

| Function | Planned ESP32 Pin | Notes |
| --- | --- | --- |
| DHT22 data | GPIO 4 | Digital temperature and humidity sensor |
| Soil moisture analog input | GPIO 34 | ADC input only |
| Water level analog input | GPIO 35 | ADC input only |
| Light sensor analog input | GPIO 36 | ADC input only |
| Pump relay control | GPIO 26 | Output through relay or MOSFET driver |
| Status LED | GPIO 2 | Optional onboard LED |

## Wiring Notes

- Use a separate power path for the pump; do not power it directly from the ESP32 pin.
- Share ground between the ESP32 and external pump driver circuit.
- Confirm each sensor's voltage requirements before wiring.
- Prefer capacitive soil sensors for better durability than exposed resistive probes.
