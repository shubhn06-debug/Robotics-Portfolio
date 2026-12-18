# Smart Home Automation System — Complete Team Setup Guide

This guide takes the project from loose components to a working three-board smart-home dashboard. Follow the sections in order. Do not connect household mains-voltage loads during initial testing.

## 1. What the Finished System Does

The project uses three controllers:

1. **ESP8266 NodeMCU — gateway and dashboard**
   - Creates the private Wi-Fi network `Blueprint_Hub`.
   - Hosts the dashboard at `http://192.168.50.1/`.
   - Reads the gas and three room flame sensors.
   - Controls the fan and three room-light driver signals.
   - Fetches the outdoor/security readings from the sensor ESP32.

2. **ESP32 Dev Module — sensors and clothing rack**
   - Reads rain, DHT11 or DHT22, MPU6050 and a digital vibration sensor.
   - Reads the front, back, left and right ultrasonic sensors.
   - Automatically retracts or extends the clothing-rack servo according to rain.
   - Activates the optional buzzer when a valid object is closer than 5 cm.
   - Joins the gateway network at `192.168.50.2`.

3. **AI-Thinker ESP32-CAM — entrance camera**
   - Provides the entrance-camera stream.
   - Joins the gateway network at `192.168.50.3`.

The system does not require internet access during normal operation. A phone or laptop only needs to connect to the ESP8266's Wi-Fi network.

## 2. Files in This Package

- `01_ESP8266_Gateway/01_ESP8266_Gateway.ino` — gateway firmware.
- `01_ESP8266_Gateway/dashboard.h` — dashboard embedded in the gateway firmware.
- `02_ESP32_Sensors/02_ESP32_Sensors.ino` — sensor-controller firmware.
- `02_ESP32_Sensors/PinConfig.h` — sensor ESP32 pin assignments.
- `03_ESP32_CAM/03_ESP32_CAM.ino` — AI-Thinker camera firmware.
- `dashboard/index.html` — editable dashboard source.
- `WIRING_AND_PINS.md` — compact wiring reference.
- `LIBRARIES_AND_BOARD_SETTINGS.md` — compact software reference.
- `preview/preview-server.cjs` — hardware-free local preview.

## 3. Hardware Checklist

### Controllers

- 1 × ESP8266 NodeMCU 1.0 / ESP-12E module.
- 1 × ESP32 Dev Module.
- 1 × AI-Thinker ESP32-CAM.
- 1 × USB-to-serial adapter capable of 3.3 V serial logic for the ESP32-CAM.

### Sensors and actuators

- 1 × DHT11 **or** DHT22 temperature/humidity sensor.
- 1 × analog rain-sensor module.
- 1 × MPU6050 accelerometer/gyroscope module.
- 1 × digital vibration-sensor module.
- 4 × HC-SR04-style ultrasonic sensors.
- 1 × servo suitable for the rack mechanism.
- 1 × analog-output gas-sensor module.
- 3 × digital-output flame-sensor modules.
- Optional active buzzer module.
- Optional status LED plus 220–330 Ω resistor.
- Driver modules, MOSFETs, transistors or relays appropriate for the fan and lights.

### Power and protection

- Stable regulated 5 V supply for the ESP32-CAM.
- Separate regulated 5 V supply with adequate current for the servo.
- Suitable power supplies for the fan and lights.
- 4 × 10 kΩ resistors and 4 × 20 kΩ resistors for ultrasonic ECHO dividers.
- A 4.7–10 kΩ DHT DATA pull-up resistor if the DHT module does not already contain one.
- Flyback diode protection for inductive loads when required by the selected driver.
- Breadboard/jumper wires or a properly soldered board.

## 4. Electrical Safety Rules

1. **Do not connect an HC-SR04 ECHO pin directly to an ESP32 GPIO.** Standard ECHO is approximately 5 V; ESP32 GPIO is 3.3 V only.
2. **Do not power the servo from the ESP32's 3.3 V pin.** Use a separate regulated 5 V supply and join its ground to ESP32 GND.
3. **Do not drive fans, motors, relays, buzzers or room lamps directly from GPIO.** Use a correctly rated driver stage.
4. All controllers, sensors and external supplies that exchange signals must share a **common ground**.
5. Confirm the specific NodeMCU board's A0 voltage range before connecting the gas sensor. Add an appropriate divider if the module can exceed the board's A0 limit.
6. First test light/fan outputs with low-power LEDs or a meter. Do not begin with household mains voltage.
7. Disconnect power while changing wiring.

## 5. Complete Pin Configuration

### 5.1 ESP8266 NodeMCU gateway

| Function | ESP8266 pin | NodeMCU label | Connection note |
|---|---:|---:|---|
| Fan driver signal | GPIO5 | D1 | Connect to driver input, not directly to fan |
| Kitchen-light driver signal | GPIO4 | D2 | Connect to driver input |
| Bedroom-light driver signal | GPIO0 | D3 | Boot pin; driver must not pull it LOW during reset |
| Hall-light driver signal | GPIO2 | D4 | Boot pin; driver must not pull it LOW during reset |
| Gas sensor analog output | A0 | A0 | Confirm board A0 range first |
| Kitchen flame sensor DO | GPIO14 | D5 | Digital sensor output |
| Hall flame sensor DO | GPIO12 | D6 | Digital sensor output |
| Bedroom flame sensor DO | GPIO13 | D7 | Digital sensor output |

Connect each sensor's GND to gateway GND. Power each sensor according to its module rating while ensuring its output does not exceed the ESP8266 input limit.

### 5.2 ESP32 sensor controller

| Module/function | Module pin | ESP32 pin | Additional connection |
|---|---|---:|---|
| Rain sensor | AO | GPIO34 | VCC 3.3 V; GND common |
| Digital vibration sensor | DO | GPIO27 | VCC 3.3 V; GND common |
| DHT11 or DHT22 | DATA | GPIO26 | VCC 3.3 V; GND; DATA pull-up if needed |
| MPU6050 | SDA | GPIO21 | VCC 3.3 V; GND; AD0 to GND |
| MPU6050 | SCL | GPIO22 | I2C clock |
| Clothing-rack servo | Signal | GPIO25 | Servo VCC from separate 5 V supply; common GND |
| Front ultrasonic | TRIG | GPIO4 | Sensor VCC 5 V; common GND |
| Front ultrasonic | ECHO | GPIO13 | Through 10 kΩ/20 kΩ divider |
| Back ultrasonic | TRIG | GPIO18 | Sensor VCC 5 V; common GND |
| Back ultrasonic | ECHO | GPIO14 | Through 10 kΩ/20 kΩ divider |
| Left ultrasonic | TRIG | GPIO19 | Sensor VCC 5 V; common GND |
| Left ultrasonic | ECHO | GPIO16 | Through 10 kΩ/20 kΩ divider |
| Right ultrasonic | TRIG | GPIO23 | Sensor VCC 5 V; common GND |
| Right ultrasonic | ECHO | GPIO17 | Through 10 kΩ/20 kΩ divider |
| Optional active buzzer | Signal | GPIO33 | Use driver if module current exceeds GPIO limit |
| Optional status LED | Anode | GPIO32 | Add 220–330 Ω in series; cathode to GND |

The MPU6050 `INT` pin is not used. Its address must be `0x68`, which is selected by connecting `AD0` to GND.

### 5.3 Ultrasonic ECHO divider — repeat four times

`TRIG` is the measurement-start signal sent from the ESP32. `ECHO` returns a timed pulse whose width represents distance.

Wire each ECHO line like this:

```text
HC-SR04 ECHO ---- 10 kΩ ----+---- ESP32 ECHO GPIO
                            |
                           20 kΩ
                            |
                           GND
```

The junction between the resistors connects to the assigned ESP32 ECHO pin. Do not reverse this into a 20 kΩ upper resistor and 10 kΩ lower resistor, because that would not reduce 5 V far enough.

### 5.4 AI-Thinker ESP32-CAM programming connections

| ESP32-CAM pin | Connect to |
|---|---|
| 5V | Stable regulated 5 V supply |
| GND | Supply ground and USB-to-serial GND |
| U0R / RX0 | USB-to-serial TX |
| U0T / TX0 | USB-to-serial RX |
| GPIO0 | GND only while entering upload mode |

The camera ribbon uses the fixed internal mapping already included in the firmware. Do not attach project sensors to the camera pins. GPIO4 is reserved by the AI-Thinker board's flash/SD wiring.

## 6. Install Arduino IDE Support

1. Install Arduino IDE 2.x.
2. Open **File → Preferences**.
3. Add the ESP8266 and ESP32 board-manager URLs if they are not already configured:
   - `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
   - `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
4. Open **Tools → Board → Boards Manager**.
5. Install `esp8266` by ESP8266 Community, 3.x series.
6. Install `esp32` by Espressif Systems, 3.x series.
7. Open **Tools → Manage Libraries** and install:
   - `DHT sensor library` by Adafruit.
   - `Adafruit Unified Sensor` by Adafruit.
   - `Adafruit MPU6050` by Adafruit.
   - `ESP32Servo`.

The remaining Wi-Fi, web-server, HTTP, camera and Wire libraries are supplied by the board packages.

## 7. Select DHT11 or DHT22

Open `02_ESP32_Sensors/02_ESP32_Sensors.ino`. Near the top, leave exactly one choice enabled.

For DHT11:

```cpp
#define USE_DHT11
// #define USE_DHT22
```

For DHT22:

```cpp
// #define USE_DHT11
#define USE_DHT22
```

Do not enable both and do not comment out both. The sketch intentionally stops compilation when the choice is invalid.

## 8. Flash the Boards in This Order

### 8.1 Board 1 — ESP8266 gateway

1. Connect the NodeMCU by USB.
2. Open `01_ESP8266_Gateway/01_ESP8266_Gateway.ino`.
3. Select **Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)**.
4. Set CPU frequency to **80 MHz**.
5. Choose a **4 MB** flash option with at least **1 MB sketch space**.
6. Set upload speed to **115200**.
7. Select the correct COM port.
8. Click **Verify**. Resolve all compilation errors before continuing.
9. Click **Upload**.
10. Reset the NodeMCU after upload.
11. Open Serial Monitor at **115200 baud**. It should report `Dashboard: http://192.168.50.1/`.
12. On a phone or laptop, check that Wi-Fi `Blueprint_Hub` appears.

Do not continue until the access point is visible.

### 8.2 Board 2 — ESP32 sensor controller

1. Confirm the DHT11/DHT22 selector from Section 7.
2. Connect the ESP32 Dev Module by USB.
3. Open `02_ESP32_Sensors/02_ESP32_Sensors.ino`.
4. Select **ESP32 Dev Module**.
5. Select the **Default** partition scheme.
6. Set upload speed to **115200**.
7. Select the correct COM port.
8. Click **Verify**, then **Upload**.
9. Reset the board after upload.
10. Leave the ESP8266 powered so the ESP32 can join `Blueprint_Hub`.
11. Open Serial Monitor at **115200 baud** to inspect startup messages.
12. Connect the computer to `Blueprint_Hub` and open `http://192.168.50.2/health`.
13. A working MPU6050 should produce JSON indicating `"mpu6050":true`.

### 8.3 Board 3 — AI-Thinker ESP32-CAM

1. Disconnect power from the camera.
2. Connect the USB-to-serial adapter as listed in Section 5.4.
3. Connect **GPIO0 to GND** to select upload mode.
4. Open `03_ESP32_CAM/03_ESP32_CAM.ino`.
5. Select **AI Thinker ESP32-CAM**.
6. Choose **Huge APP** or another partition scheme with at least approximately 1.2 MB application space.
7. Set upload speed to **115200** and select the adapter's COM port.
8. Start the upload. If the IDE displays `Connecting...`, press the ESP32-CAM reset button once.
9. Wait for the upload to finish completely.
10. Disconnect power.
11. Remove the GPIO0-to-GND connection.
12. Reconnect power and press reset once. The camera is now in normal run mode.
13. Open Serial Monitor at **115200 baud**. It should eventually report `Camera ready: http://192.168.50.3/`.

GPIO0 must not remain connected to GND during normal operation, or the camera will return to upload mode after every reset.

## 9. Network and Dashboard Workflow

The network settings are already identical in all three sketches:

| Device | Address |
|---|---|
| ESP8266 gateway/dashboard | `192.168.50.1` |
| ESP32 sensor controller | `192.168.50.2` |
| ESP32-CAM | `192.168.50.3` |

Wi-Fi credentials:

- Network name: `Blueprint_Hub`
- Password: `REPLACE_WITH_YOUR_OWN_PASSWORD`

Normal startup sequence:

1. Power the ESP8266 gateway.
2. Wait approximately 5–10 seconds for `Blueprint_Hub` to appear.
3. Power the sensor ESP32.
4. Power the ESP32-CAM.
5. Connect the viewing phone or laptop to `Blueprint_Hub`.
6. The device may say **No internet**. Stay connected; this is expected because the network is local.
7. Open a browser and enter `http://192.168.50.1/` exactly.
8. Confirm that the board-status area shows the gateway, sensor ESP32 and camera as available.

Do not use the computer preview address `localhost:8000` or `127.0.0.1:8010` for the real hardware. Those addresses are only for simulated development previews.

## 10. First-Power Checklist

Before applying power:

- [ ] All grounds are common.
- [ ] Every ultrasonic ECHO line uses a divider.
- [ ] Servo power comes from a separate regulated 5 V supply.
- [ ] ESP32-CAM receives stable 5 V power.
- [ ] No output load is connected directly to a GPIO.
- [ ] ESP8266 GPIO0 and GPIO2 are not forced LOW by drivers during reset.
- [ ] DHT type in the sketch matches the installed sensor.
- [ ] ESP32-CAM GPIO0 has been disconnected from GND after flashing.
- [ ] The servo mechanism can move without binding.
- [ ] Initial tests use low-power loads only.

After applying power:

- [ ] `Blueprint_Hub` is visible.
- [ ] `http://192.168.50.1/health` loads.
- [ ] `http://192.168.50.2/health` loads.
- [ ] `http://192.168.50.3/status` loads.
- [ ] Main dashboard opens at `http://192.168.50.1/`.
- [ ] All three status rows update.

## 11. Test One Subsystem at a Time

### Temperature and humidity

1. Leave the sensor at room temperature for at least 30 seconds.
2. Check that temperature and humidity are plausible and update on the dashboard.
3. If both are missing, recheck GPIO26, power, ground, pull-up resistor and the DHT selection in the sketch.

### Rain sensor and automated rack

1. Remove clothing and disconnect the mechanical rack from the servo horn for the first motion test.
2. With the probe dry, confirm the dashboard reports dry conditions and commands the extended angle.
3. Wet the probe gradually; do not pour water over the electronics.
4. Confirm rain is detected and the servo commands the retracted angle.
5. Dry the probe and confirm the rack extends again.
6. Reconnect the mechanism only after both endpoints are safe.

### Four ultrasonic sensors

1. Test only one side at a time.
2. Begin with the object more than 50 cm away.
3. Move it inside 50 cm; the relevant side should show activity.
4. Move it closer than 5 cm; the security alert and optional buzzer should activate.
5. Remove the object and confirm the side clears.
6. Repeat for front, back, left and right.

The dashboard counts active **sides**, not unique physical objects. Four separate sensors can report activity simultaneously, but two objects inside one sensor's beam cannot be reliably counted as two objects.

### MPU6050 and digital vibration sensor

1. Keep the assembly still and confirm the ground-activity card remains stable.
2. Gently tap or move the test assembly and confirm an unusual-motion alert appears.
3. The alert represents vibration or unusual movement. It is not an earthquake magnitude measurement and should not be treated as a certified life-safety detector.

### Gas sensor

1. Follow the gas-module manufacturer's warm-up and calibration instructions.
2. Verify that the analog level changes on the dashboard.
3. Do not expose the module to a dangerous concentration merely to test it.
4. This student project must not replace a certified gas alarm.

### Flame sensors

1. Test each module according to its manufacturer guidance and in a safe environment.
2. Confirm that kitchen, hall and bedroom events map to the correct dashboard room.
3. Keep the experiment away from clothing, wiring and the camera.
4. This student project must not replace certified fire detection equipment.

### Lights and fan

1. Use LEDs or a meter on the driver inputs first.
2. Move each dashboard slider and confirm only the expected output changes.
3. Verify kitchen light, bedroom light, hall light and fan separately.
4. Connect final loads only after the driver stages have been independently verified and correctly rated.

### Entrance camera

1. Open `http://192.168.50.3/` while connected to `Blueprint_Hub`.
2. Confirm that the camera page and stream load.
3. Then open the main dashboard and confirm the camera panel becomes available.
4. If the board repeatedly resets or shows corrupted video, improve the 5 V supply and shorten poor-quality power wiring.

## 12. Required Calibration

Calibration must be performed on the assembled hardware. Constants are near the top of `02_ESP32_Sensors/02_ESP32_Sensors.ino`.

### Rain threshold

Current defaults:

```cpp
constexpr int RAIN_WET_THRESHOLD = 1800;
constexpr bool RAIN_WET_WHEN_BELOW = true;
```

Observe dry and wet raw readings, choose a threshold safely between them, and confirm whether wet readings are lower or higher on the specific module. Change `RAIN_WET_WHEN_BELOW` if the module behaves in the opposite direction.

### Clothing-rack servo endpoints

Current defaults:

```cpp
constexpr int RACK_RETRACTED_ANGLE = 0;
constexpr int RACK_EXTENDED_ANGLE = 90;
```

Test without mechanical load. Adjust in small increments so the servo never pushes against a hard stop. A stalled servo can draw high current and reset the ESP32.

### Motion sensitivity

The current MPU6050 trigger checks acceleration deviation greater than `0.35 g` or gyro motion greater than `120 degrees/second`, together with the digital vibration input. If ordinary table movement causes alerts, increase the thresholds gradually. If a controlled test movement is missed, decrease them gradually.

### Ultrasonic placement

The firmware uses:

- Activity distance: at or below 50 cm.
- Critical security alert: below 5 cm.
- Valid measurement range: up to 400 cm.

Mount sensors rigidly, avoid pointing sensors at each other, and remove nearby walls or angled surfaces from their beams. Confirm each side's real reading with a ruler.

## 13. Troubleshooting

### `Blueprint_Hub` does not appear

- Confirm the ESP8266 sketch was uploaded to a NodeMCU 1.0 board.
- Press reset and check Serial Monitor at 115200 baud.
- Disconnect output drivers temporarily, especially from GPIO0 and GPIO2.
- Try a known-good USB cable and power source.

### Dashboard opens but sensor ESP32 is offline

- Keep the ESP8266 powered before starting the ESP32.
- Confirm both sketches use `Blueprint_Hub` and `REPLACE_WITH_YOUR_OWN_PASSWORD`.
- Open `http://192.168.50.2/health`.
- Check that no other device is using `192.168.50.2`.
- Verify the ESP32 Serial Monitor for connection attempts.

### Camera is offline

- Remove GPIO0 from GND and reset the camera.
- Confirm a stable 5 V supply; weak USB-to-serial power is a common cause.
- Open `http://192.168.50.3/status` directly.
- Confirm that the camera sketch is configured for AI-Thinker ESP32-CAM.
- Check that the ribbon cable is fully seated in the correct orientation.

### Upload fails with `Connecting...`

- Confirm the correct COM port.
- For ESP32-CAM, connect GPIO0 to GND and press reset after upload begins.
- For some ESP32 Dev Modules, hold **BOOT**, start upload, then release BOOT when writing starts.
- Lower upload speed to 115200.
- Replace charge-only USB cables.

### DHT values are missing or `NaN`

- Confirm the code selection matches DHT11 or DHT22.
- Verify DATA is on GPIO26.
- Add a 4.7–10 kΩ pull-up from DATA to 3.3 V if required.
- Do not poll or power-cycle the sensor excessively; wait several seconds.

### MPU6050 reports unavailable

- Verify SDA GPIO21 and SCL GPIO22.
- Verify 3.3 V and common ground.
- Connect AD0 to GND for address `0x68`.
- Inspect solder joints and I2C wiring length.

### Ultrasonic value is missing or unstable

- Confirm the correct TRIG/ECHO pair for that side.
- Confirm the ECHO divider junction reaches the ESP32 input.
- Verify 5 V sensor power and common ground.
- Ensure the target is within the sensor beam and approximately 2–400 cm away.
- Reposition sensors so they do not hear each other's pulses or strong reflections.

### Servo causes resets

- Do not power it from the ESP32 regulator.
- Use a separate regulated 5 V supply with adequate current.
- Join supply ground to ESP32 ground.
- Check for mechanical binding and reduce endpoint travel.
- Add suitable bulk decoupling near the servo supply if needed.

### Wrong side appears on the dashboard

- Compare the physical sensor to `PinConfig.h`.
- Verify front: 4/13, back: 18/14, left: 19/16, right: 23/17.
- Label every cable at both ends before installation.

### Phone disconnects because the network has no internet

- Disable automatic switching to mobile data or another Wi-Fi network temporarily.
- Choose **Stay connected** when the phone warns that `Blueprint_Hub` has no internet.
- Reopen `http://192.168.50.1/`.

## 14. Final Demonstration Checklist

- [ ] Dashboard loads from the ESP8266 without a laptop server.
- [ ] Gateway, sensor ESP32 and ESP32-CAM status indicators are online.
- [ ] Temperature and humidity update correctly.
- [ ] Wet rain probe retracts the rack automatically.
- [ ] Dry rain probe extends the rack automatically.
- [ ] Front, back, left and right security zones map correctly.
- [ ] Activity appears at 50 cm or less.
- [ ] Red security alert and buzzer activate below 5 cm.
- [ ] Motion test activates the ground-activity warning.
- [ ] Gas and flame events appear in the correct cards/rooms.
- [ ] Indoor temperature warning colors behave as intended.
- [ ] Kitchen, bedroom, hall and fan controls drive only their assigned outputs.
- [ ] Camera stream is visible.
- [ ] No servo, controller, driver or wire overheats during an extended test.

## 15. Quick Start Card

After the system has already been wired, calibrated and flashed:

1. Power ESP8266.
2. Power sensor ESP32 and ESP32-CAM.
3. Connect phone/laptop to `Blueprint_Hub`.
4. Enter password `REPLACE_WITH_YOUR_OWN_PASSWORD`.
5. Ignore the expected no-internet warning and stay connected.
6. Open `http://192.168.50.1/`.
7. Confirm all three board-status rows are online before relying on readings.

## 16. Important Limitations

- The security count represents the number of active sensor sides, not guaranteed individual-object identification.
- The MPU6050/vibration logic detects unusual movement; it does not calculate earthquake magnitude.
- Ultrasonic, gas, flame and rain modules require physical calibration.
- The displayed rack position is the commanded servo angle, not independent mechanical feedback.
- This is an educational automation system, not a certified fire, gas, earthquake or intrusion safety system.
- Source-level verification has passed, but Arduino compilation and physical hardware testing must still be performed by the team on the actual boards.


**Public repository setup:** The password shown is a placeholder. Before flashing, set the same unique private Wi-Fi password locally in all three sketches. Do not commit your real password. The package verifier checks the distributed placeholder; run it before local customization.
