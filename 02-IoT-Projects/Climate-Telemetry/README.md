# Climate Telemetry

**Project 10 | IoT · Environmental sensing · ESP8266**

A standalone environmental monitoring prototype that measures temperature and relative humidity with a DHT11 sensor and presents readings through an ESP8266-hosted, mobile-friendly web dashboard. No cloud service or external Wi-Fi router is needed.

**Developer:** Shubh Nair  
**Validation:** Developer-confirmed successful firmware compilation and physical hardware testing.

## Features

- Live temperature and relative humidity gauges with animated SVG arcs.
- Celsius/Fahrenheit switching for displayed temperature, temperature extrema and feels-like temperature.
- Calculated heat index and simple environmental comfort classifications.
- Session minimum and maximum values for temperature and humidity.
- Canvas-based history chart holding up to 30 successful readings.
- Browser polling every 2 seconds, with sensor-error and reconnection status.
- Local Wi-Fi access point and embedded HTML, CSS and JavaScript; no external frontend assets.

## Architecture

```text
DHT11 -- GPIO 4 --> ESP8266
                       |
                       | SoftAP + HTTP server (port 80)
                       |
                  Phone / laptop browser
                  Gauges, stats, chart
```

The firmware uses the DHT library to read temperature in Celsius and relative humidity. When both readings are valid it calculates heat index in Celsius and returns the values as JSON. The browser independently manages the unit conversion, session history, gauge drawing, comfort classification and display status. Sensor reads are requested through the HTTP API; there is no independent background data logger.

## Hardware and firmware

- [Component inventory](Components.md)
- [GPIO mapping](Pin_Connections.md)
- [Arduino sketch](Firmware/Climate_Telemetry/Climate_Telemetry.ino)

The exact ESP8266 board model and sensor breakout type are not specified in the supplied source.

### Dependencies

- Arduino IDE with a compatible ESP8266 Arduino board package.
- `ESP8266WiFi.h` and `ESP8266WebServer.h` supplied by the ESP8266 board package.
- A DHT sensor library compatible with `DHT.h`, `DHT11`, `readTemperature()`, `readHumidity()` and `computeHeatIndex()` (e.g. Adafruit DHT sensor library, plus its required dependencies).
- A Wi-Fi-capable device with a modern browser supporting Fetch, SVG and Canvas.

The developer's exact library and board-package versions were not supplied.

## Setup

1. Open the Arduino sketch in Arduino IDE and install the compatible board package and DHT library.
2. Select the actual ESP8266 board and USB serial port.
3. Replace `YOUR_AP_PASSWORD` in `ap_password` with a unique private AP password (8–63 characters). Never commit your private password.
4. Wire the sensor using [Pin_Connections.md](Pin_Connections.md), checking the actual module pinout.
5. Compile and upload the firmware.
6. Open Serial Monitor at 115200 baud; the ESP8266 prints its dashboard address.
7. Connect your phone or laptop to Wi-Fi network `DHT11_ESP` with your chosen password.
8. Open the printed HTTP address (normally `http://192.168.4.1` with the default AP configuration).
9. Observe the live values and toggle the temperature unit if desired. Allow valid samples to accumulate for the history chart.

## HTTP API

| Method / route | Purpose | Response |
| --- | --- | --- |
| GET / | Serve embedded dashboard | HTML |
| GET /data | Request measurement and calculated heat index | JSON |

Successful response fields: `valid` (true), `celsius` (°C), `humidity` (% RH), and `heatIndex` (°C). A failed read returns `{"valid":false}`, also with HTTP status 200. Temperature, humidity and heat index are serialized to one decimal place. That formatting does not imply measurement accuracy.

## Dashboard logic

Comfort status is a simple heuristic applied in the following order: Hot (temperature above 32°C), Humid (relative humidity above 70%), Dry Air (relative humidity below 30%), Cool (temperature below 18°C), and Comfortable otherwise. These are the original developer-defined thresholds, not a calibrated environmental or health assessment.

The temperature arc uses a fixed 0–50°C scale and humidity uses 0–100% RH; both arcs are clamped. The chart uses separate fixed scales for the two series (0–50°C and 0–100% RH). With uninterrupted two-second polling, the 30-sample history represents approximately one minute, not a timestamped long-term record.

## Limitations

- DHT11-based prototype; sensor accuracy, placement, calibration and operating range affect measurements. No independent calibration data were provided.
- History, minimum/maximum values and unit preference exist only in the browser session and reset when the page reloads.
- Chart and gauge scales remain based on Celsius even when numeric temperature displays are switched to Fahrenheit. The chart does not provide calibrated axes or timestamps.
- Heat index is calculated rather than measured directly, and comfort labels are heuristic. Not intended for safety-critical climate decisions.
- Invalid sensor reads show an error indicator and retain the last displayed valid measurements.
- Local HTTP only; there is no separate application authentication, cloud logging or persistent storage.
- No independent firmware compilation, electrical inspection or physical hardware retest was performed for publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Embedded JavaScript syntax | Passed static syntax check |
| Credential review | Original AP password replaced with a configurable placeholder |

## Skills demonstrated

Embedded C/C++, ESP8266 networking, DHT sensor integration, local HTTP and JSON APIs, real-time browser polling, responsive CSS, SVG gauges, Canvas charts, and hardware/software integration.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original firmware logic, SSID and dashboard remain intact; only the AP password value was changed in the source for publication.
