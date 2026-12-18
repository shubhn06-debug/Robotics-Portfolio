# Smart Home Automation System

**Three-board distributed IoT smart-home prototype**

An integrated local-network system combining an ESP8266 gateway, ESP32 sensor controller and AI-Thinker ESP32-CAM. The gateway serves a single dashboard for model room controls, environmental and proximity monitoring, automatic clothes-rack operation, movement alerts and live camera viewing. The firmware and dashboard operate locally without requiring an internet connection.

## Highlights

- Three microcontrollers communicating over a dedicated Wi-Fi access point.
- Four PWM outputs for a model hall, bedroom and kitchen light and hall fan.
- Gas ADC indication and three flame sensor inputs.
- Four-direction ultrasonic monitoring and a proximity buzzer.
- DHT11/DHT22, rain sensor, digital vibration sensor and MPU6050 inputs.
- Rain-triggered automatic clothes-rack servo actuation.
- Local MJPEG camera stream, dedicated camera page and frame capture.
- Browser-based interactive home visualization, activity reporting and board health indicators.
- Hardware-default dashboard and optional local simulation preview.

## Architecture and addressing

| Controller | Address | Responsibility |
| --- | --- | --- |
| ESP8266 gateway | 192.168.50.1 | Access point, HTTP dashboard, PWM outputs, gas/flame inputs, sensor proxy |
| ESP32 sensor node | 192.168.50.2 | DHT, rain, motion, ultrasonic sensors, servo, buzzer and status LED |
| AI-Thinker ESP32-CAM | 192.168.50.3 | Local camera page, MJPEG stream and status endpoint |

```
Phone / laptop
       |
 Blueprint_Hub (local AP)
       |
 ESP8266 Gateway ---- HTTP ---- ESP32 Sensor Node
       |
 Dashboard browser ---- MJPEG ---- ESP32-CAM
```

## Start here

- [README_FIRST.md](README_FIRST.md) — quick start and flash order.
- [TEAM_SETUP_GUIDE.md](TEAM_SETUP_GUIDE.md) — full original team guide.
- [WIRING_AND_PINS.md](WIRING_AND_PINS.md) — original connections and bench hardware precautions.
- [LIBRARIES_AND_BOARD_SETTINGS.md](LIBRARIES_AND_BOARD_SETTINGS.md) — dependencies and board selections.
- [Components.md](Components.md) — code-derived component inventory.
- [VERIFICATION.txt](VERIFICATION.txt) — original verification record plus publication addendum.
- [CHANGELOG.md](CHANGELOG.md) — changes made for the public portfolio.

## Repository layout

| Directory | Contents |
| --- | --- |
| [01_ESP8266_Gateway/](01_ESP8266_Gateway/) | Gateway sketch and embedded dashboard header |
| [02_ESP32_Sensors/](02_ESP32_Sensors/) | Sensor sketch and pin configuration |
| [03_ESP32_CAM/](03_ESP32_CAM/) | AI-Thinker camera firmware |
| [dashboard/](dashboard/) | Editable HTML/CSS/JavaScript dashboard |
| [preview/](preview/) | Node.js local demo server |
| [tools/](tools/) | Dashboard embedding and package verification scripts |

The supplied 14-file package structure is preserved so relative paths and the Arduino sketch folders remain valid.

## Installation and operation

1. Read the wiring, board settings and team guides; verify actual hardware and driver requirements before power is applied. Keep testing to a low-voltage model.
2. Install the ESP8266 and ESP32 Arduino board packages and listed external libraries.
3. Configure exactly one DHT sensor type in the sensor-node sketch.
4. The published Wi-Fi password is a placeholder. Before flashing, set the same unique private password in the gateway, sensor and camera sketches locally. Do not commit that private password.
5. Upload and start the gateway, sensor node and camera in the documented order.
6. Join the `Blueprint_Hub` network with your locally configured password and open `http://192.168.50.1/`.
7. Validate output states and sensor calibration on the assembled model. Camera and sensor status are available at their documented local endpoints.

For a software-only demo, from the project root run `node preview/preview-server.cjs` and open `http://localhost:8000/?mode=demo`. Demo readings are synthetic, not hardware measurements.

## Verification status

- **Passed during portfolio publication:** the bundled Node.js verification script, including dashboard JavaScript syntax, package files, source/route contracts, pin assignments and offline asset checks, after replacement of the shared password.
- **Developer-reported:** Shubh Nair confirms that Arduino firmware compilation and physical hardware testing were performed on the project. Exact build logs, detailed test outcomes and configuration were not supplied for independent verification.
- **Not independently repeated during publication:** full Arduino compilation, hardware flashing, live sensor calibration and physical load testing.
- The original verification record is retained; its NOT RUN entries refer to the original packaging environment rather than the developer's separate physical testing.

The bundled verifier checks the distributed placeholder. Run it on the public package before customizing credentials locally.

## Limitations

- This is an educational smart-home prototype, not a certified fire, gas, seismic or security system. Gas ADC percentages are not calibrated concentration measurements; motion thresholds detect unusual movement, not earthquake magnitude.
- The source does not implement an independent safety interlock for room loads. Use appropriate low-voltage drivers, input protection and safe mechanical limits; review the wiring guide and calibrate sensors and rack travel before operation.
- The HTTP endpoints and camera stream do not implement per-user authentication or transport encryption. Keep the system on a private demonstration network, do not expose it to the public internet, and use the camera only where authorized with appropriate privacy safeguards.
- Original static addresses, dashboard design and firmware behavior are preserved; physical calibration and board/library compatibility may vary.

## Credits

Project portfolio entry by Shubh Nair. The supplied team project files are shared with the developer's stated permission.
