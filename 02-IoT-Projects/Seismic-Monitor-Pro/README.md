# Seismic Monitor Pro

**ESP8266-based IoT vibration monitoring and alert prototype**

A low-cost experimental motion-sensing project combining an MPU6050 accelerometer, a buzzer and a locally served responsive dashboard. It demonstrates real-time three-axis acceleration visualization and threshold-based alerts, not earthquake prediction or certified structural monitoring.

## Features

- Three-axis acceleration readings in m/s² and a scrolling waveform rendered using HTML Canvas.
- Threshold detection based on acceleration magnitude relative to nominal gravity.
- Buzzer and animated visual warning during a detected event.
- ESP8266 Wi-Fi access point, wildcard DNS and fallback web route for captive-portal-style access on compatible clients.
- Embedded HTML, CSS and JavaScript; no internet connection required for the local page.
- MPU6050 initialization status and firmware retry attempts every five seconds while initialization has failed.
- Display history of 80 samples per axis, nominally updated 150 ms after each successful request.

## Architecture

```
MPU6050 (I2C) ---> ESP8266 ---> Buzzer (GPIO14)
                     |
              Local Wi-Fi AP
                     |
            HTTP /data JSON API
                     |
         Browser dashboard and chart
```

## Project files

| File | Description |
| --- | --- |
| [Firmware](Firmware/Seismic_Monitor_Pro/Seismic_Monitor_Pro.ino) | Arduino sketch with public-safe AP password placeholder and corrected acceleration labels |
| [Components.md](Components.md) | Code-derived component inventory |
| [Pin_Connections.md](Pin_Connections.md) | Signal mapping |
| [CHANGELOG.md](CHANGELOG.md) | Publication history |

## Setup

1. Install Arduino IDE and the ESP8266 Arduino boards package. Select the development board matching the actual hardware.
2. Install Adafruit MPU6050 and its dependencies (Adafruit Unified Sensor and Adafruit BusIO). The ESP8266 core supplies ESP8266WiFi, ESP8266WebServer, DNSServer and Wire.
3. Follow the [pin map](Pin_Connections.md) and confirm actual board pin labels, module supply and signal compatibility, and the buzzer drive circuit.
4. Open the sketch in Arduino IDE. Replace the AP password placeholder locally with a unique password before flashing; never commit the private password.
5. Select the board and port, compile and upload. The serial interface runs at 115200 baud.
6. Connect to the `Seismic_Monitor` Wi-Fi network. Open the local access-point page; if the captive portal does not appear, use the network's gateway address in the browser.
7. On a bench, observe the three axes at rest and during controlled movement, and verify warning behavior with the dashboard open.

## Detection and data flow

- The MPU6050 is configured for ±8 g acceleration range and 21 Hz filter bandwidth.
- The firmware calls `mpu.getEvent()` inside the HTTP `/data` handler.
- Acceleration magnitude = sqrt(x² + y² + z²), in m/s².
- An event is flagged if the absolute difference between magnitude and 9.81 m/s² exceeds 2.0 m/s².
- Each threshold crossing refreshes the event timer; the flag clears when more than 3000 ms have passed since the last crossing, evaluated on a subsequent data request.
- The browser requests `/data`, animates displayed readings and shows the event state. The graph subtracts 9.81 from the Z-axis only, assuming a particular resting orientation.
- The JSON payload uses x, y, z, eq and err fields; initialization failure returns err = 1.

## Known limitations

- This is a demonstration of acceleration-threshold detection, not an earthquake early-warning instrument, magnitude estimator or life-safety system. Normal handling, vibration and other motion may trigger it, and some movement may not exceed the threshold.
- Sensor sampling and buzzer updates occur only when clients request `/data`; with no polling client, sensing and alarm reset are not guaranteed to run. Continuous firmware-based sampling is a future improvement.
- The three-second alarm hold is request-dependent, not an independent hardware timer.
- When the browser receives err = 1 it returns before scheduling the next poll, so the dashboard may need reloading after sensor recovery. Firmware retry logic is preserved.
- A network failure changes the connection status to OFFLINE; the supplied code does not restore the text to LIVE on recovery. The initial safe indicator is a UI default, not a verified safety conclusion.
- No calibration, full gravity compensation, persistent logs, formal seismic validation or independent application authentication is implemented. Captive portal behavior depends on the client device.
- This publication involved source review only; compilation and physical testing have not been performed.

## References

- [ESP8266 Arduino core libraries](https://arduino-esp8266.readthedocs.io/en/latest/libraries.html)
- [Adafruit MPU6050 Arduino guide](https://learn.adafruit.com/mpu6050-6-dof-accelerometer-and-gyro/arduino)
