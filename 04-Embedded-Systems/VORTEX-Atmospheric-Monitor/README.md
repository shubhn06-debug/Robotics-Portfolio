# VORTEX Atmospheric Monitor

**Project 26 | Embedded Systems | Environmental sensing and OLED visualization**

VORTEX is a compact microcontroller-based atmospheric telemetry prototype. It reads a BMP085 barometric sensor and renders pressure, estimated altitude, temperature and a rolling pressure trend on a 128 × 64 SSD1306 I2C OLED.

## Features

- Live atmospheric pressure displayed as integer hectopascals (hPa).
- Estimated barometric altitude displayed as integer metres.
- Temperature displayed in degrees Celsius to one decimal place.
- Rolling 64-sample pressure graph with a fixed 950–1050 hPa scale.
- Inverted VORTEX SYSTEMS v2 header, compact numeric panel and pulsing status dot.
- 100 ms delay between dashboard updates (actual interval includes sensor and display work).

## Architecture

```text
BMP085 -- I2C --> Microcontroller -- I2C --> SSD1306 OLED
                      |
                64-sample buffer
                      |
             Pressure trend display
```

## Firmware operation

1. Initialize the OLED at I2C address `0x3C` and initialize the pressure sensor.
2. Initialize the 64 graph positions to zero.
3. Read temperature, pressure and estimated altitude. Convert pressure from Pa to whole hPa by integer division by 100.
4. Shift the graph buffer left and map the new pressure reading from 950–1050 hPa to row offsets 30–0, so greater pressure moves the trace upward.
5. Draw the header, graph, pressure value, altitude and temperature. Toggle the status dot every 500 ms using `millis()`.
6. Send the display buffer and wait 100 ms before repeating.

## Hardware and dependencies

See [component inventory](Components.md) and [pin connections](Pin_Connections.md). The Arduino Uno is a suggested reference board, not a confirmed model of the developer's tested hardware.

Use Arduino IDE with the appropriate board core and these libraries:

| Library | Purpose |
|---|---|
| Wire | Hardware I2C |
| Adafruit GFX Library | Graphics and text primitives |
| Adafruit SSD1306 | OLED drive and framebuffer |
| Adafruit BMP085 Library | Barometric sensing |

Install dependencies offered by Arduino Library Manager. Exact tested core and library versions were not supplied.

## Setup

1. With the board unpowered, connect the sensor and OLED to the hardware I2C bus using module-compatible supply and logic levels (see pin connections).
2. Open [the original sketch](Firmware/VORTEX_Atmospheric_Monitor/VORTEX_Atmospheric_Monitor.ino) in Arduino IDE.
3. Install the libraries listed above, select the actual board and serial port, then compile and upload.
4. Confirm the screen renders the VORTEX SYSTEMS header, pressure trend, altitude, temperature and blinking dot. If the screen stays blank, check wiring and the expected OLED address.
5. Observe the graph over repeated samples and compare readings against a suitable reference if accuracy matters.

## Validation

| Check | Status |
|---|---|
| Arduino firmware compilation | Successfully completed by the developer (reported) |
| Physical hardware testing | Successfully completed by the developer (reported) |
| Independent calibration / accuracy validation | Not documented |

## Limitations

- Altitude is the library's barometric estimate using its default reference; changes in weather and reference pressure affect it. No custom calibration is implemented.
- Pressure uses whole hPa and altitude is truncated to integer metres on screen.
- The fixed pressure mapping is not constrained to the graph bounds; values outside the expected range can draw outside its box.
- Initial graph entries are zero pixel offsets rather than recorded pressure measurements; the trace fills with real samples over time.
- Sensor and display initialization return values are not checked; there is no explicit recovery routine.
- Screen refresh rate varies with I2C and sensor acquisition overhead; the 100 ms delay is not a fixed sampling period.
- The pulsing dot indicates elapsed time, not a health check. No persistent logging or network connectivity is implemented.
- Prototype intended for educational environmental monitoring, not certified altitude or weather measurement.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original firmware and VORTEX SYSTEMS v2 dashboard are preserved without functional changes.
