# GPIO mapping

| Component | Signal | Controller pin |
| --- | --- | --- |
| Analog water level sensor | Analog output | A0 |
| Red LED | Status output | D3 |
| Yellow LED | Status output | D4 |
| Green LED | Status output | D5 |
| Buzzer | Tone output | D6 |
| SH1106 OLED | Hardware I2C SDA | A4 (if Arduino Uno R3) |
| SH1106 OLED | Hardware I2C SCL | A5 (if Arduino Uno R3) |

The five explicit signal assignments are taken from the supplied code. The OLED constructor uses hardware I2C without explicit SDA/SCL assignments, so A4/A5 apply conditionally to an Uno R3. Check the actual controller's pinout.

The original code drives individual LEDs HIGH to illuminate them and uses `tone()` and `noTone()` for sound. Use appropriate LED series resistors and a suitable buzzer interface according to the actual module ratings.

Power and ground wiring and the water sensor's electrical specifications were not given. Follow the actual component documentation, use compatible supply/signal levels and common reference ground where required, and keep electronic and power connections dry. The code does not specify a pump, relay or other water-control actuator.
