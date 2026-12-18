# ESP8266 Proximity Monitor

**Project 11 | IoT · Proximity sensing · Embedded web dashboard**

A compact ESP8266 prototype combining ultrasonic distance measurement, digital infrared obstacle sensing and a buzzer output. A local dashboard displays sensor and alarm state through the ESP8266's own Wi-Fi access point.

**Developer:** Shubh Nair  
**Validation:** Successful Arduino firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Ultrasonic distance measurement with a circular SVG gauge and numeric distance in centimeters.
- Configurable IR detection polarity.
- Buzzer activation when ultrasonic distance is greater than zero and less than 5 cm, or the IR input is triggered.
- Animated red proximity, IR and buzzer indicators.
- Dashboard polling every 200 ms, responsive glass-style interface and embedded HTML/CSS/JavaScript.
- Standalone Wi-Fi hotspot without an external router or internet service.

## Architecture

```text
Ultrasonic TRIG/ECHO + digital IR input
                     |
                     v
ESP8266 -- request-driven detection -- buzzer control
   |
   | Local Wi-Fi AP / HTTP
   v
Browser dashboard -- GET /data every 200 ms
```

The browser periodically requests the local JSON endpoint. On each request the firmware triggers the ultrasonic sensor, reads its echo pulse with a 30,000-microsecond timeout, converts pulse duration to whole centimeters using the original formula, reads the IR input, and updates the buzzer. No echo returns a sentinel value of 999, displayed as MAX. The dashboard gauge fills up to a visual scale of 50 cm; this scale is not a specified sensor range.

### Detection and alarm

The active IR level defaults to HIGH and can be changed in `IR_TRIGGER_STATE` if the actual sensor polarity differs.

| Ultrasonic trigger (0 < distance < 5 cm) | IR trigger | Buzzer output |
| --- | --- | --- |
| No | No | LOW |
| Yes | No | HIGH |
| No | Yes | HIGH |
| Yes | Yes | HIGH |

The original firmware excludes zero readings from the ultrasonic trigger. A timeout does not cause an ultrasonic alert by itself. The IR input can still activate the buzzer.

**Important:** The sensor and buzzer update code executes inside the `/data` request handler, not independently in the main loop. If requests cease, the output can retain its previous state. This is a demonstration prototype, not a continuously operating or safety-certified alarm.

## Hardware

See [Components.md](Components.md) and [Pin_Connections.md](Pin_Connections.md). The exact ESP8266 board, ultrasonic module, IR sensor and buzzer models are not specified; the inventory is inferred from the provided GPIO definitions and behavior.

## Firmware and dependencies

- [ESP8266_Proximity_Monitor.ino](Firmware/ESP8266_Proximity_Monitor/ESP8266_Proximity_Monitor.ino)
- Arduino IDE with a compatible ESP8266 Arduino board package.
- `ESP8266WiFi.h` and `ESP8266WebServer.h`, provided by that board package.
- A modern browser with Fetch and SVG support.

No additional third-party library or frontend build is specified. The exact board-package and IDE versions used during original testing were not supplied.

## Setup

1. Open the Arduino sketch and select the actual ESP8266 board and serial port in Arduino IDE.
2. Check the sensor/buzzer electrical requirements and the boot-sensitive GPIO guidance in [Pin_Connections.md](Pin_Connections.md) before wiring.
3. Replace `YOUR_AP_PASSWORD` with a unique private AP password of 8–63 characters. Do not commit your private credentials.
4. Compile and upload the sketch.
5. Connect a Wi-Fi-capable phone or computer to `ESP_Dashboard` using the chosen password.
6. Open the ESP8266's local AP address in the browser (typically `http://192.168.4.1` for the default configuration). The original sketch initializes serial at 115200 baud but does not print the AP address.
7. Keep the dashboard open to request sensor readings and alarm updates. Check the ultrasonic gauge and independently test IR and buzzer states using a suitable demonstration setup.

## Local HTTP API

| Method and route | Purpose | Response |
| --- | --- | --- |
| GET / | Serve embedded dashboard | HTML |
| GET /data | Read both sensors, evaluate trigger conditions, update buzzer | JSON with distance, ir, buzzer |

The `distance` value is an integer in centimeters (999 on timeout); `ir` indicates whether the configured active input level is present, and `buzzer` reports the commanded output state (0 or 1), not independently measured sound.

## Limitations

- Alarm evaluation depends on incoming data requests; without a polling client there is no autonomous detection or fail-safe buzzer reset.
- `pulseIn()` can block while awaiting an ultrasonic echo, and browser polling timing is not guaranteed under network delays.
- No echo is represented by 999 rather than a separate validity field. The gauge saturates at 50 cm while the numerical display can show larger readings.
- Ultrasonic readings are integer estimates using a fixed conversion factor, not calibrated distances; sensor mounting, environment and module limitations affect results.
- IR is a digital threshold input, not a distance measurement. A triggered IR input does not automatically change the ultrasonic gauge's warning color.
- Connection failures are logged in the browser console; the last displayed state may remain stale.
- GPIO 0 and GPIO 2 participate in ESP8266 startup behavior. Verify the attached hardware does not interfere with boot mode.
- The AP uses local HTTP with no separate application authentication, history logging or remote notifications.
- No independent hardware inspection, calibration, firmware compilation or physical retest was performed during publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Embedded JavaScript syntax | Passed static syntax check |
| Credential review | Original AP password replaced by a configurable placeholder |

## Skills demonstrated

Embedded C/C++, ultrasonic timing, digital sensor integration, GPIO control, local Wi-Fi networking, HTTP and JSON APIs, SVG animation, CSS and JavaScript.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original dashboard, Wi-Fi SSID, detection thresholds and alarm behavior were retained.
