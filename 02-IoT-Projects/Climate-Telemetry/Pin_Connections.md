# GPIO mapping

The firmware defines `DHTPIN 4` and `DHTTYPE DHT11`.

| DHT11 signal | ESP8266 connection | Note |
| --- | --- | --- |
| DATA | GPIO 4 | Commonly marked D2 on NodeMCU-style boards; check actual pinout |
| VCC | Suitable 3.3 V supply | Verify actual sensor/module requirements |
| GND | GND | Common ground |

Only the data GPIO is confirmed by the source. Power and ground connections are proposed standard wiring rather than independently inspected connections. If the sensor has no built-in data pull-up, use a suitable pull-up to the compatible logic supply as required by its documentation. Ensure the data signal is compatible with ESP8266 3.3 V logic.

The board is programmed and powered through a suitable USB connection. Do not infer physical connector order from this table; bare and breakout DHT11 packages can have different layouts.
