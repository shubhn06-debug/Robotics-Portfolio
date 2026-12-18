# IoT Smart Building Management System

**Multi-Zone Enterprise Audit Console (ESP32)**

An ESP32-based low-voltage building automation prototype. It integrates environmental sensing, three-zone occupancy detection, output automation, estimated energy usage and safety indicators into a locally hosted web dashboard.

## Features

- Hall, kitchen and bedroom occupancy indicators from active-low IR inputs.
- DHT22 temperature and humidity monitoring.
- Automatic occupancy-based switching of three model lights and a hall fan.
- Manual browser controls for each output and an automatic/manual mode selector.
- Two flame inputs, one smoke/fire-labelled input, and a water leak ADC indicator.
- Automatic-mode shutdown of all four outputs if any of the three fire-related inputs triggers.
- Estimated energy usage and savings for each output, based on on-time and assumed wattage.
- Browser-based event log, including mode changes, occupancy transitions, a water threshold and smoke/fire input transitions.
- Local ESP32 Wi-Fi access point and HTTP server; no internet connection necessary for the dashboard.

## Architecture

```
DHT22 + IR sensors + water ADC + fire-related inputs
                         |
                         v
                   ESP32 firmware
                 /              \
     L298N drivers (x2)        Local Wi-Fi AP
         |                         |
  Three lights + fan       Browser dashboard
```

The firmware combines C++/Arduino, ESP32 Wi-Fi and WebServer libraries, and HTML/CSS/JavaScript embedded in flash. The dashboard polls the JSON endpoint every two seconds; the main loop reads sensors and applies automatic control when enabled.

## Files

| File | Description |
| --- | --- |
| [Firmware](Firmware/Smart_Building_Management/Smart_Building_Management.ino) | Original sketch with a public-safe password placeholder |
| [Components.md](Components.md) | Code-derived component inventory |
| [Pin_Connections.md](Pin_Connections.md) | GPIO and driver signal map |
| [CHANGELOG.md](CHANGELOG.md) | Publication history and scope |

## Setup (bench prototype)

1. Install Arduino IDE and the Espressif Arduino-ESP32 boards package. Choose the board that matches your actual ESP32 hardware.
2. Install the DHT sensor library (and its required dependencies, if applicable). WiFi.h and WebServer.h are supplied by the ESP32 Arduino core.
3. Review the [pin map](Pin_Connections.md) and verify component voltage levels, power requirements and input bias against the actual module specifications before connecting low-voltage hardware. Do not connect mains-powered lights, fans or building circuits.
4. Open the sketch in Arduino IDE. Set a unique private AP password in the apPassword variable locally before flashing. Never commit this private value.
5. Select the board and port, compile and upload. Open Serial Monitor at 115200 baud.
6. Connect a laptop or mobile device to the ESP32's `Smart_Building_Audit` Wi-Fi network using your configured password. Open the IP address printed in Serial Monitor.
7. On the isolated bench, test each sensor, individual output control and automatic mode before relying on any reported state.

## Control behavior

| Mode | Behavior |
| --- | --- |
| Automatic | Hall occupancy switches its light and fan; kitchen and bedroom occupancy each switch their light. Any asserted flame or fire input turns all four outputs off. |
| Manual | Each on/off HTTP command disables automatic mode and changes the selected output. The sensor indicators remain available. Automatic mode can be restored through the dashboard. |

The interface uses `/` for the page, `/data` for JSON telemetry, `/auto` and `/manual` for mode selection, and output commands at `/hall_l/on`, `/hall_l/off`, `/hall_f/on`, `/hall_f/off`, `/kit/on`, `/kit/off`, `/bed/on` and `/bed/off`.

## Energy and water calculations

- Each light is assumed to draw 20 W and the fan 70 W; the total all-on baseline is 130 W.
- Estimated energy (Wh) = assumed watts × accumulated on-time (hours).
- Estimated savings = all-on baseline energy minus estimated actual energy. The displayed efficiency percentage represents avoided estimated consumption relative to this baseline.
- Water level shown in the dashboard = (4095 − ADC reading) / 4095 × 100, clamped to 0–100%. The display turns red above 15%; the log triggers on crossing ADC 2000 (approximately 51%). This is an uncalibrated indicator, not a volumetric leak measurement.

## Known limitations and testing status

- **Not a certified fire, smoke, leak or building safety system.** The fire shutdown is implemented only inside automatic control; manual commands can leave or turn outputs on even when an alarm input is asserted. The existing code was intentionally not redesigned.
- Browser control routes have no independent authentication or HTTPS; use only an isolated demonstration network. Replace the placeholder before use.
- No hardware power meter is present; all energy values are estimates. Counters are volatile and reset on reboot.
- IR input status is a proxy for occupancy, not a verified count of occupants.
- Live event history is browser-local and is not persistent audit logging.
- DHT invalid readings retain the last valid value; the display does not explicitly flag them. Water and fire input calibration, sensor module types, voltage compatibility and boot behavior require hardware validation.
- GPIO35 cannot provide an internal pull-up on classic ESP32; its input circuit needs appropriate bias where required. Some driver pins may have board-specific boot constraints; review the actual board.
- Source was reviewed for this publication; no compilation or physical testing was performed as part of the upload.

## Future improvements

Independent safety interlocks, calibrated sensing, measured energy metering, authenticated control, persistent logs and hardware-in-the-loop testing are potential future work, not claimed implemented features.

## References

- [Arduino sketch specification](https://docs.arduino.cc/arduino-cli/sketch-specification/)
- [Espressif ESP32 hardware design guidelines](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html)
