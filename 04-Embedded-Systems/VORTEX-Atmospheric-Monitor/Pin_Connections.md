# GPIO and I2C connections

The sketch uses the default hardware I2C bus via `Wire`, rather than explicit GPIO numbers. Arduino Uno is used below as a reference wiring example; choose the actual board's SDA and SCL pins.

| Signal | Arduino Uno reference | BMP085 module | SSD1306 OLED |
|---|---|---|---|
| SDA | A4 / SDA | SDA | SDA |
| SCL | A5 / SCL | SCL | SCL |
| Ground | GND | GND | GND |
| Supply | Module-compatible supply | VCC/VIN as rated | VCC/VIN as rated |

- OLED: I2C address configured as `0x3C`; display reset argument is `-1`, so no dedicated reset pin is assigned.
- The BMP085 is initialized using the library default configuration.
- Both peripherals share SDA, SCL and ground. Check for appropriate I2C pull-ups and compatible logic levels.
- Wire with power disconnected. Do not assume every BMP085 or SSD1306 breakout tolerates 5 V logic or supply. Refer to the actual module markings and specifications and use level conversion where needed.

There are no additional digital output pins, buttons or serial telemetry configured in the supplied firmware.
