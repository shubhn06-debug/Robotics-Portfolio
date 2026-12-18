# VANGUARD-01

**Project 12 | IoT · Embedded camera · Live video dashboard**

VANGUARD-01 is an AI-Thinker ESP32-CAM wireless video monitoring prototype. It serves a custom tactical-style dashboard and a live MJPEG feed over a local Wi-Fi network, with browser-side still-image capture and download.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Live JPEG frame streaming over HTTP using a multipart MJPEG response.
- Original VANGUARD tactical HUD with red-accented styling and a real-time browser clock.
- One-click capture of the displayed frame and JPEG download to the client device.
- PSRAM-dependent resolution and frame-buffer configuration.
- 10 MHz camera clock and firmware-defined image tuning.
- Responsive browser interface with embedded HTML, CSS and JavaScript.
- Wi-Fi station operation on an existing local wireless network.

## Architecture

```text
Compatible camera module
         |
         v
AI-Thinker ESP32-CAM
         |
         | ESP camera driver + JPEG frame buffers
         v
ESP HTTP server (port 80)
         |
         | GET /          -> Dashboard
         | GET /stream    -> Multipart MJPEG feed
         v
Phone / computer browser
         |
         +--> Canvas capture -> JPEG download
```

The camera driver obtains frame buffers; the HTTP stream handler sends JPEG data in multipart chunks and returns camera buffers after use. The browser displays the stream in an image element and uses Canvas to download a still frame from that element. The capture action does not make a separate ESP32 snapshot request or store a file on the ESP32.

## Camera configuration

| Parameter | Original setting |
| --- | --- |
| Board pinout | AI-Thinker ESP32-CAM |
| Pixel format | JPEG |
| XCLK | 10 MHz |
| With PSRAM | QVGA (320 × 240), 2 frame buffers, CAMERA_GRAB_LATEST |
| Without PSRAM | QQVGA (160 × 120), 1 frame buffer |
| JPEG quality parameter | 12 |
| Brightness / contrast / saturation | 1 / 1 / 2 |
| Vertical flip / horizontal mirror | 0 / 0 |
| Flash LED | GPIO 4, initialized LOW; no dashboard control |
| Wi-Fi TX power request | WIFI_POWER_19_5dBm |

These are firmware settings, not measured performance guarantees. The exact camera sensor model is not provided.

## Hardware and firmware

- [Component inventory](Components.md)
- [GPIO mapping](Pin_Connections.md)
- [Original firmware](Firmware/VANGUARD_01/VANGUARD_01.ino)

### Dependencies

- Arduino IDE with a compatible Arduino-ESP32 board package for the AI-Thinker ESP32-CAM.
- `esp_camera.h`, `WiFi.h` and `esp_http_server.h` as provided by the compatible ESP32 camera/core environment used by the sketch.
- A camera module compatible with the configured board and its camera driver.
- A Wi-Fi network and a modern browser capable of rendering multipart JPEG streams and Canvas.
- Optional access to Google Fonts for the original Black Ops One and Rajdhani typography; fallback fonts are specified in the CSS.

Exact board-package, library and IDE versions used in the developer's successful test were not supplied.

## Setup and use

1. Ensure the camera module and development board are compatible and correctly assembled, and use an appropriate programmer and power source for the board.
2. Open the Arduino sketch and select the AI-Thinker ESP32-CAM (or the verified equivalent configuration) and appropriate serial port in Arduino IDE.
3. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your own local Wi-Fi credentials. Do not publish the real credentials.
4. Compile and upload using the applicable board/programmer instructions. Return the board to normal run mode after uploading.
5. Open Serial Monitor at 115200 baud. When the camera and Wi-Fi initialize successfully, the firmware prints the stream address.
6. Connect your phone or computer to the same trusted network, with local communication allowed by the router.
7. Open the printed HTTP address. The dashboard loads the live video from `/stream`.
8. To save a frame, click CAPTURE TARGET and allow the browser to download the JPEG. Wait for a valid stream frame before capturing.

## Local HTTP API

| Route | Method | Function |
| --- | --- | --- |
| / | GET | Embedded HTML dashboard |
| /stream | GET | Streaming multipart/x-mixed-replace response with JPEG frames |

The firmware registers both routes on port 80. There is no dedicated snapshot, recording, playback, motion-detection or flash-control endpoint.

## Limitations and privacy

- **Local demonstration only:** The feed is served via unencrypted HTTP without application-level authentication. Use a trusted private network, avoid public exposure, and capture only subjects or areas you are authorized to monitor.
- The REC / link-active and FPS labels are fixed visual elements. They do not measure recording state, connection health or actual frame rate. Continuous video recording is not implemented.
- Browser capture downloads a still image locally; no SD-card storage, cloud recording or camera-side capture API is implemented. Capture success depends on the browser and availability of a decoded video frame; the original capture code has limited error handling.
- Streaming is implemented as a long-running synchronous HTTP handler. Simultaneous requests or multiple viewers may not be reliably supported; the maximum socket setting does not establish concurrent stream capacity.
- Resolution, FPS and latency depend on hardware, memory, network and camera performance. No independent benchmarks or zero-latency claims are made.
- The camera configuration is preserved as supplied, including conditional PSRAM settings and the partially initialized configuration structure. Compatibility with other camera driver versions or the no-PSRAM branch has not been independently tested.
- Wi-Fi connection startup waits indefinitely for a successful connection; there is no explicit fallback AP or recovery routine in the sketch.
- The flash LED is initialized off and does not have a UI control. Google Fonts may require internet availability; fallback fonts are used when unavailable.
- No independent firmware compilation, physical retest or electrical inspection was performed for publication.

## Verification

| Check | Result |
| --- | --- |
| Firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Embedded JavaScript and inline button handler | Passed syntax check |
| Credential review | Existing placeholders retained |
| Source preservation | Supplied firmware uploaded unchanged |

## Skills demonstrated

Embedded C/C++, camera-driver integration, GPIO mapping, JPEG frame buffering, PSRAM-aware configuration, Wi-Fi, HTTP streaming, responsive HTML/CSS/JavaScript and browser Canvas image capture.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The tactical dashboard, camera settings, streaming handler, image capture behavior and the original credential placeholders are unchanged.
