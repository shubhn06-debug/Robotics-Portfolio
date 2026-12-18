# Pin connections

The supplied firmware uses `Wire.begin(4, 5)` and `firePin = 2`.

| Component | Pin | ESP32-C3 connection |
| --- | --- | --- |
| MPU6050 | SDA | GPIO4 |
| MPU6050 | SCL | GPIO5 |
| MPU6050 | VCC | 3.3 V (verify breakout requirements) |
| MPU6050 | GND | GND |
| Momentary push button | Terminal 1 | GPIO2 |
| Momentary push button | Terminal 2 | GND |
| ESP32-C3 | USB | Computer USB data port |

Use a breakout compatible with 3.3 V I2C logic and wire with power disconnected. The MPU6050 uses the library's default I2C address. Consult the actual board pinout before powering on; GPIO2 is a strapping pin on ESP32-C3, so keep the button released during reset or boot.

The button is configured with `INPUT_PULLUP`. Released reads HIGH; pressed reads LOW. Keep the wiring identical for both sketches.
