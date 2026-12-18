# GPIO mapping

| Peripheral | Signal | Controller pin |
| --- | --- | --- |
| Keypad | R1 | D9 |
| Keypad | R2 | D8 |
| Keypad | R3 | D7 |
| Keypad | R4 | D6 |
| Keypad | C1 | D5 |
| Keypad | C2 | D4 |
| Keypad | C3 | D3 |
| Keypad | C4 | D2 |
| Relay | Control | D10 |
| Buzzer | Tone control | D11 |
| OLED | Hardware I2C SDA | A4 (if Arduino Uno R3) |
| OLED | Hardware I2C SCL | A5 (if Arduino Uno R3) |

The relay output is initialized HIGH and commanded LOW during successful access. The OLED uses a hardware I2C SH1106 constructor without explicit I2C pins; the A4/A5 labels are conditional on an Uno R3. Confirm the chosen board pinout. The keypad connector order depends on the actual keypad, not just the printed labels.

Power and ground connections were not specified by the source. Follow the exact component documentation for supply and logic levels, isolation, input polarity, power ratings and any required driver/protection circuitry. The table describes controller signals only, not relay contact or door-lock load wiring. Test with a bench indicator or unloaded relay first; safe physical lock behavior is not established by the firmware.
