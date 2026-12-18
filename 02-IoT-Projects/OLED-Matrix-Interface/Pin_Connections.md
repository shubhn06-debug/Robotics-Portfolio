# Pin connections

Source-defined GPIO assignments. The development board model and actual module power connections were not supplied. D labels are common NodeMCU-style labels, not a confirmed board pinout.

| Device | Signal | ESP8266 GPIO | Common NodeMCU label |
| --- | --- | ---: | --- |
| SH1106 OLED | SDA | 4 | D2 |
| SH1106 OLED | SCL | 5 | D1 |
| DHT11 | DATA | 14 | D5 |

## Display configuration

- I2C address: 0x3C
- Resolution: 128 × 64 pixels
- Driver: Adafruit_SH1106G
- Reset pin: -1 (no dedicated reset GPIO assigned)
- I2C configured explicitly using Wire.begin(4, 5)

Verify actual module supply and logic-level requirements, ground reference, I2C pull-ups and DHT data-line configuration before connecting the hardware. No full electrical schematic was supplied.
