# Component inventory

| Component | Qty | Role / notes |
|---|---:|---|
| Arduino-compatible microcontroller | 1 | Hardware I2C; Uno is a suggested reference board |
| BMP085 barometric sensor module | 1 | Pressure and temperature; library-derived altitude |
| SSD1306 128 × 64 I2C OLED module | 1 | Dashboard; sketch expects address 0x3C, no dedicated reset GPIO |
| Jumper wires | As needed | Common I2C bus and supply connections |
| Suitable power source | 1 | Compatible with board and module ratings |

A breadboard can be used for prototyping. Use a suitable I2C level shifter if required by the selected board and modules. Verify each breakout's supply and logic specifications; exact module variants, board model and power arrangement were not provided.
