# GPIO mapping

| Component | Signal | Arduino pin |
| --- | --- | --- |
| Analog pulse sensor | Analog signal | A0 |
| Buzzer | Tone command | D3 |
| Green LED | Indicator output | D4 |
| Yellow LED | Indicator output | D5 |
| Red LED | Indicator output | D6 |
| SH1106 OLED | Hardware I2C SDA | A4 (Arduino Uno) |
| SH1106 OLED | Hardware I2C SCL | A5 (Arduino Uno) |

A0 and D3–D6 are explicitly defined in the source. The OLED uses hardware I2C with no explicit SDA/SCL assignment, so A4/A5 follow the Uno configuration indicated by the developer's code comments.

For individual LEDs, use suitable series resistors and ensure the controller's output-current limits are respected. Use an appropriate passive sounder or driver for the frequency commands. Confirm the actual sensor and OLED supply voltages, analog-signal limits and I2C compatibility before connecting. Follow the actual pulse sensor manufacturer's guidance for safe contact and operation. Power/ground wiring and actual module connector order were not provided in the source.

This is a low-voltage educational electronics prototype, not a certified patient-connected device.
