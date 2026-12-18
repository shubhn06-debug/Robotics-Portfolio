# Smart Home Automation System — Start Here

This folder contains the complete three-board project. The ESP8266 creates its own Wi-Fi network and serves the dashboard, so normal operation does not require internet access, a laptop server or a separate website upload.

## Teammate Setup Guide

For the complete beginner-friendly procedure—from parts and safe wiring through flashing, calibration, testing and troubleshooting—follow `TEAM_SETUP_GUIDE.md` from top to bottom.

## Final Address

Wi-Fi name: `Blueprint_Hub`  
Wi-Fi password: `REPLACE_WITH_YOUR_OWN_PASSWORD`  
Dashboard: `http://192.168.50.1/`

## Before Flashing

1. Read `WIRING_AND_PINS.md`, especially the 5 V ECHO dividers, output-driver warning and servo power warning.
2. Install the board packages and libraries listed in `LIBRARIES_AND_BOARD_SETTINGS.md`.
3. Open `02_ESP32_Sensors/02_ESP32_Sensors.ino` and enable exactly one temperature sensor:

```cpp
#define USE_DHT11
// #define USE_DHT22
```

For a DHT22, comment `USE_DHT11` and uncomment `USE_DHT22`. The sketch deliberately refuses to compile if both or neither are enabled.

## Flash Order

### 1. ESP8266 gateway

Open `01_ESP8266_Gateway/01_ESP8266_Gateway.ino`.

- Board: `NodeMCU 1.0 (ESP-12E Module)`
- Upload the sketch.
- Reset the board.
- It creates `Blueprint_Hub` at `192.168.50.1` and serves the dashboard immediately.

### 2. Sensor ESP32

Open `02_ESP32_Sensors/02_ESP32_Sensors.ino`.

- Board: `ESP32 Dev Module`
- Confirm the DHT selector.
- Upload and reset.
- It joins the gateway with static address `192.168.50.2`.

### 3. AI-Thinker camera

Open `03_ESP32_CAM/03_ESP32_CAM.ino`.

- Board: `AI Thinker ESP32-CAM`
- Connect a stable 5 V supply and USB-to-serial adapter.
- Connect GPIO0 to GND only while entering upload mode.
- Start the upload, then reset the camera if the IDE waits for connection.
- After upload, disconnect GPIO0 from GND and reset again.
- It joins the gateway with static address `192.168.50.3`.

## First Start

1. Power the ESP8266 gateway.
2. Power the sensor ESP32 and camera.
3. Connect a phone or laptop to `Blueprint_Hub` with password `REPLACE_WITH_YOUR_OWN_PASSWORD`.
4. Open `http://192.168.50.1/`.
5. Confirm all three board indicators become online.
6. Confirm room outputs respond before connecting full-power loads.
7. Test each ultrasonic sensor one at a time using a safe object.
8. Wet and dry the rain probe while watching the rack command.
9. Test motion alerts gently; this is unusual-motion detection, not earthquake magnitude measurement.

## Calibration Required

Open the sensor ESP32 sketch and calibrate these named constants on the assembled hardware:

- `RAIN_WET_THRESHOLD`
- `RAIN_WET_WHEN_BELOW`
- `RACK_RETRACTED_ANGLE`
- `RACK_EXTENDED_ANGLE`
- MPU6050 acceleration and gyro thresholds if normal vibration causes false alerts

Do not attach clothing until the servo endpoints have been tested without mechanical load.

## Local Dashboard Preview

Node.js is needed only for previewing on a computer, not for normal hardware use.

```powershell
cd preview
node preview-server.cjs
```

Open `http://localhost:8000/?mode=demo`. The production dashboard defaults to hardware mode; `?mode=demo` provides sample readings without exposing testing controls.

## If a Board Is Offline

- Confirm it is connected to `Blueprint_Hub`, not another Wi-Fi network.
- Confirm every supply shares common ground.
- Sensor ESP32 health: `http://192.168.50.2/health`
- Camera health: `http://192.168.50.3/status`
- Gateway health: `http://192.168.50.1/health`
- Use Serial Monitor at 115200 baud.

The source and browser contracts are automatically checked by `tools/verify_package.cjs`. Physical flashing, sensor calibration and load-driver verification must still be performed on the real hardware.


**Public repository setup:** The password shown is a placeholder. Before flashing, set the same unique private Wi-Fi password locally in all three sketches. Do not commit your real password. The package verifier checks the distributed placeholder; run it before local customization.
