# ESP8266 pin connections

The table records source-defined GPIO14 and the conventional ESP8266 Arduino core default I2C mapping used by `Wire.begin()`. Verify the actual board, module pinouts and labels before wiring; the exact development board is not confirmed.

| Device signal | ESP8266 GPIO | Common NodeMCU label | Source |
| --- | ---: | --- | --- |
| MPU6050 SDA | 4 | D2 | Default I2C data |
| MPU6050 SCL | 5 | D1 | Default I2C clock |
| Buzzer control | 14 | D5 | Explicit BUZZER_PIN |

The MPU6050 needs a compatible supply and common ground. Confirm the actual breakout's voltage and pull-up requirements and buzzer drive/protection needs with the hardware specifications before connection. The source uses a HIGH/LOW digital buzzer control rather than a generated tone. A full electrical schematic is not provided.

Reference: [ESP8266 Arduino core I2C documentation](https://arduino-esp8266.readthedocs.io/en/latest/libraries.html).
