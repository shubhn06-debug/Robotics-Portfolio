# GPIO mapping and connections

| Signal | Arduino Uno reference | Direction | Firmware behavior |
|---|---|---|---|
| MQ-2 AO | A0 | Input | analogRead |
| Flame DO | D2 | Input | LOW indicates detection |
| Green LED | D8 | Output | HIGH = on |
| Yellow LED | D9 | Output | HIGH = on |
| Red LED | D10 | Output | HIGH = on |
| Buzzer signal | D11 | Output | tone at 2000 Hz for alarms |
| OLED SDA | A4 / SDA | I2C | Default hardware bus |
| OLED SCL | A5 / SCL | I2C | Default hardware bus |
| Ground | GND | Reference | Shared circuit reference |

The OLED constructor selects SH1106 128 × 64 I2C with U8G_I2C_OPT_NONE; the sketch does not explicitly set an address or reset pin. The Uno I2C connections are a reference; match the actual board's hardware I2C pins.

Connect each LED through a suitable current-limiting resistor. Check the ratings of the buzzer and GPIO, and use a suitable driver when necessary. Connect module supplies as specified by their manufacturers rather than assuming all modules use the same voltage. Account for the MQ-2 module's heater power requirements, and keep all signal voltages within the board's input limits. Wire with power disconnected.
