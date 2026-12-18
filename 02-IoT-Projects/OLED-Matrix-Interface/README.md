# OLED Matrix Interface

**ESP8266-based interactive wireless smart display**

A multifunctional 128 × 64 monochrome OLED prototype combining a browser-based drawing and content-casting interface with embedded display apps. The ESP8266 hosts the dashboard and receives commands over WebSockets without requiring internet access.

## Features

- Mouse and touch freehand drawing, rectangle and circle tools.
- Image upload, browser-side resizing and monochrome conversion for the OLED.
- Text casting with five font choices: default terminal, Sans, Serif, Mono and Bold.
- Animated robot eyes with normal, happy, angry and sad states, interpolated expressions and autonomous blinking.
- Digital clock with time synchronized from the browser and a fixed India Standard Time configuration.
- DHT11 temperature and humidity display refreshed approximately every two seconds.
- Screen clearing and inversion, WebSocket connection indicator and reconnect attempts.
- Local Wi-Fi access point, HTTP server on port 80 and WebSocket server on port 81.

## Architecture

```
Laptop / phone browser
        |
    Local Wi-Fi
        |
 HTTP :80 / WebSocket :81
        |
      ESP8266
      /     \
 I2C OLED    DHT11
```

The browser maps a 256 × 128 drawing canvas onto the 128 × 64 display. Image uploads are scaled to fit, thresholded and packed as a 1024-byte monochrome bitmap, sent as hexadecimal text. Embedded rendering uses Adafruit GFX and SH110X.

## Files

| File | Purpose |
| --- | --- |
| [Firmware](Firmware/OLED_Matrix_Interface/OLED_Matrix_Interface.ino) | Arduino sketch including original HTML/CSS/JS dashboard |
| [Components.md](Components.md) | Code-derived hardware inventory |
| [Pin_Connections.md](Pin_Connections.md) | GPIO and I2C configuration |
| [CHANGELOG.md](CHANGELOG.md) | Publication history and approved bug fix |

## Setup

1. Install Arduino IDE with the ESP8266 Arduino boards package and select the board matching your actual hardware.
2. Install the WebSockets library (arduinoWebSockets by Markus Sattler/Links2004), Adafruit GFX Library, Adafruit SH110X, DHT sensor library and their dependencies (including Adafruit BusIO and Unified Sensor as required). The ESP8266 core supplies ESP8266WiFi, ESP8266WebServer, Wire and time support. Library versions were not pinned in the original source.
3. Review the [GPIO map](Pin_Connections.md) and check the actual module power, signal levels and input requirements.
4. Open the sketch in Arduino IDE. Replace the AP password placeholder with a unique private password locally before flashing; never commit the private value.
5. Select the board and port, compile and upload. Serial diagnostics use 115200 baud.
6. Connect a phone or laptop to the `ESP8266_Matrix` access point with your chosen password. Open the IP address shown on the OLED's startup screen.
7. Use Pen, Box, Orb, IMG or text controls to draw or cast content; select ROBO, Clock or DHT11 to switch display apps. Repeated ROBO presses are intended to cycle the four expression states after the approved fix.

## Command protocol

| Message | Function |
| --- | --- |
| `TIME:<epoch>` | Synchronize device time from browser |
| `L:x1,y1,x2,y2` | Draw line |
| `R:x,y,w,h` | Draw rectangle |
| `C:x,y,r` | Draw circle |
| `IMG:<hex>` | Render 128 × 64 packed bitmap |
| `TXT:<font>:<text>` | Render text using chosen font |
| `APP:CLOCK` | Clock mode |
| `APP:TEMP` | Temperature/humidity mode |
| `APP:EMOTION` | Enter robot mode or cycle expressions |
| `I` | Toggle inversion |
| `C` | Clear and return to static mode |

## Known limitations and validation

- Local HTTP/WebSocket controls do not implement separate application authentication or encryption. Use a private demonstration network with a unique AP password.
- Browser time synchronization is required after a restart; the timezone is hardcoded to IST. No RTC or internet time synchronization is implemented.
- Browser preview is not a live framebuffer mirror; OLED text, app modes, inversion and animation are not rendered back into the canvas.
- Images are monochrome and use a fixed brightness threshold; text length and clipping depend on the selected font and display bounds.
- WebSocket input and bitmap length are not fully validated; this is a local prototype, not a hardened service.
- OLED initialization failure halts startup. Failed DHT11 readings produce a local error message.
- Rendering is throttled to about 30 ms per frame when updates are pending; actual throughput depends on hardware and communication overhead.
- The original dashboard and other device behavior were retained. Only the password placeholder and robot-mode entry logic were changed. Firmware compilation, end-to-end browser/hardware operation and physical validation have not been performed as part of this publication.

## Approved robot emotion fix

The previous handler reset the application to static mode before checking whether robot mode was already active. The reset now occurs only when entering robot mode from another application; subsequent ROBO commands advance the expression index modulo four.
