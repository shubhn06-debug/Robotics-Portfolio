# Component inventory

| Component | Quantity | Purpose |
| --- | ---: | --- |
| Arduino-compatible development board (Uno-class assumed) | 1 | Keypad scanning, display and output control |
| SH1106 128×64 I2C OLED display | 1 | Local access-control interface |
| 4×4 matrix keypad | 1 | Password entry, clear and submit input |
| Compatible active-low relay module or bench indicator | 1 | Demonstration access-control output |
| Passive buzzer or compatible audio driver | 1 | Keypress and status sound effects |
| Electronic lock / solenoid | Optional; if used in original prototype | Demonstration load; exact model not supplied |
| Suitable USB and component power source(s) | As required | Programming and correctly rated power |
| Jumper wires | As required | Signal, power and common ground connections |

The source identifies the OLED driver, keypad dimensions and GPIO functions. Exact controller, module models, physical lock, display size, power requirements and wiring were not confirmed. A suitable bench indicator or unloaded relay is recommended for demonstrations. Refer to the actual component documentation and use properly rated interfaces for loads; do not power a bare coil directly from a GPIO.
