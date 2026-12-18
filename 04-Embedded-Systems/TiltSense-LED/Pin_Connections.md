# GPIO mapping

## Directional LED layout

```text
LEFT (outer to inner)         RIGHT (inner to outer)
 D2   D3   D4   D5   D6   |   D7   D8   D9   D10   D11
```

| Activation stage | Left pin | Right pin |
| --- | --- | --- |
| 1 (nearest center) | D6 | D7 |
| 2 | D5 | D8 |
| 3 | D4 | D9 |
| 4 | D3 | D10 |
| 5 (outermost) | D2 | D11 |

The source drives active LED pins HIGH, with all outputs on pins 2–11 reset LOW each cycle. For compatible individual LEDs, use each output with an appropriate current-limiting resistor in series. Check LED polarity, per-pin and total current limits for the actual controller.

## MPU6050

| Signal | Controller pin |
| --- | --- |
| SDA | A4 (if Arduino Uno R3) |
| SCL | A5 (if Arduino Uno R3) |
| VCC | Appropriate supply for the actual breakout |
| GND | Common reference ground |

The source does not define explicit SDA/SCL pins, so the A4/A5 mapping assumes an Uno R3 using its normal hardware I2C interface. Do not assume that all MPU6050 breakouts tolerate the same supply or I2C levels. Check the actual module specifications and board pinout before wiring. The sketch does not use MPU6050 interrupt, auxiliary I2C or external address-control pins.

This table describes confirmed code-level LED signals and conditional, suggested sensor connections, not a physically inspected assembly.
