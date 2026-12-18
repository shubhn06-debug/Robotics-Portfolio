# GPIO and I2C connections

| Signal | Arduino Uno reference | Function |
|---|---|---|
| DHT22 DATA | D2 | Sensor data |
| ENA | D9 | PWM speed command |
| IN1 | D8 | HIGH during valid update |
| IN2 | D7 | LOW during valid update |
| OLED SDA | A4 / SDA | Hardware I2C |
| OLED SCL | A5 / SCL | Hardware I2C |
| GND | GND | Common signal reference |

The sketch selects the default hardware I2C bus, without a dedicated reset GPIO or an explicitly configured OLED address. Uno is a reference board; consult your board's pinout.

Connect the motor to the compatible driver's motor outputs, not directly to a GPIO. Check driver documentation for ENA jumper settings, supply ratings and logic compatibility. Supply voltage, current capacity and sensor pull-up arrangements depend on the actual modules. Wire with power disconnected.
