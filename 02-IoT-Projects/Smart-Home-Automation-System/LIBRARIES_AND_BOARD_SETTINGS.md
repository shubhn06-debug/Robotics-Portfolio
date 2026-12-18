# Libraries and Arduino Board Settings

## Arduino Board Packages

Install through Arduino IDE → Boards Manager:

- `esp8266` by ESP8266 Community, 3.x series
- `esp32` by Espressif Systems, 3.x series

The source is designed for the current 3.x APIs. Exact compilation was not verified unless `VERIFICATION.txt` records a successful Arduino CLI build.

## External Libraries

Install through Arduino IDE → Library Manager:

- `DHT sensor library` by Adafruit
- `Adafruit Unified Sensor` by Adafruit
- `Adafruit MPU6050` by Adafruit
- `ESP32Servo`

The ESP8266 Wi-Fi/web/HTTP libraries and ESP32 Wi-Fi/web/camera/Wire libraries come from their board packages.

## ESP8266 Settings

Board  
`NodeMCU 1.0 (ESP-12E Module)`

CPU Frequency  
80 MHz

Flash Size  
Choose a 4 MB option with at least 1 MB sketch space. The embedded dashboard is approximately 90 KB before compilation.

Upload Speed  
115200 is the conservative choice.

## Sensor ESP32 Settings

Board  
`ESP32 Dev Module`

Partition Scheme  
Default

Upload Speed  
115200 is the conservative choice.

DHT selection  
Edit the top of `02_ESP32_Sensors.ino` and leave exactly one enabled:

```cpp
#define USE_DHT11
// #define USE_DHT22
```

## Camera Settings

Board  
`AI Thinker ESP32-CAM`

Partition Scheme  
Use a scheme with at least approximately 1.2 MB application space, such as Huge APP when available.

Upload Speed  
115200

Upload mode  
Connect GPIO0 to GND, reset, upload, disconnect GPIO0 from GND, then reset to run.

## Shared Network

SSID  
`Blueprint_Hub`

Password  
`REPLACE_WITH_YOUR_OWN_PASSWORD`

Gateway  
`192.168.50.1`

Sensor ESP32  
`192.168.50.2`

ESP32-CAM  
`192.168.50.3`



**Public repository setup:** The password shown is a placeholder. Before flashing, set the same unique private Wi-Fi password locally in all three sketches. Do not commit your real password. The package verifier checks the distributed placeholder; run it before local customization.
