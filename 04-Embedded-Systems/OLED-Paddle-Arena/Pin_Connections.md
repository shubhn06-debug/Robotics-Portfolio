# GPIO mapping

| Peripheral | Signal | Arduino Uno pin |
| --- | --- | --- |
| Joystick | Analog Y (VRy) | A1 |
| Buzzer | Tone control | D11 |
| SH1106 OLED | Hardware I2C SDA | A4 |
| SH1106 OLED | Hardware I2C SCL | A5 |

The joystick and buzzer assignments are explicitly defined in the sketch. A4/A5 follow the hardware I2C interface for the Uno named in the source. The X axis and switch are not read. A0 is used by the original code to seed its random-number generator; no separate external connection is specified for that pin.

Power and ground wiring was not supplied. Check the actual joystick module's analog output range, OLED supply and logic-level requirements, and sounder/driver requirements before wiring. Use appropriate supplies and a common ground where required. The connector order varies with hardware and should not be inferred solely from this table.
