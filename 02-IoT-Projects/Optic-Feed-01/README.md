# Optic Feed_01

**Project 13 | IoT · ESP32-S3 · Embedded camera streaming**

Optic Feed_01 is an ESP32-S3 WROOM camera prototype that serves a live JPEG video stream and a cyan glassmorphism dashboard over a local Wi-Fi network. It uses a custom camera pin configuration and conditional OV3660 sensor tuning. This is a separate firmware and interface from the AI-Thinker ESP32-CAM-based VANGUARD-01 project.

**Developer:** Shubh Nair  
**Validation:** Firmware compilation and physical hardware testing successfully completed by the developer (developer-reported).

## Features

- Browser-based MJPEG video stream.
- Responsive cyan glassmorphism dashboard using embedded HTML and CSS.
- Decorative crosshair overlay and animated live transmission label.
- Custom ESP32-S3 camera GPIO configuration.
- Conditional resolution, JPEG quality and buffering based on PSRAM detection.
- Camera XCLK configured at 10 MHz.
- Conditional image adjustments when an OV3660 camera sensor is identified.
- Wi-Fi station connection and local HTTP server.

## System architecture

```text
Compatible camera module
           |
           | Parallel camera data + SCCB
           v
ESP32-S3 WROOM
           |
           | JPEG frame buffers + ESP HTTP server
           v
Local Wi-Fi network (HTTP port 80)
           |
           +--> /        : Embedded HTML/CSS dashboard
           +--> /stream  : Multipart MJPEG stream
           |
           v
Phone / computer browser
```

The firmware acquires camera frame buffers and sends JPEG data to the requesting client in multipart HTTP chunks. The buffers are returned to the camera driver after sending. The embedded browser interface displays the stream in an image element, without JavaScript, external fonts or a separate frontend build.

## Camera configuration

| Parameter | With PSRAM | Without PSRAM |
| --- | --- | --- |
| Resolution | QVGA (320 × 240) | QQVGA (160 × 120) |
| JPEG quality setting | 12 | 20 |
| Frame buffers | 2 | 1 |
| Grab mode | CAMERA_GRAB_LATEST | Not explicitly set in branch |
| Pixel format | JPEG | JPEG |
| XCLK | 10 MHz | 10 MHz |

The original firmware applies vertical flip = 1, brightness = 2 and saturation = -2 only if the detected sensor PID matches OV3660. No tuning is explicitly applied to non-OV3660 sensors. The firmware requests `WIFI_POWER_19_5dBm`; actual radio power and video performance are not independently measured.

The exact tested ESP32-S3 memory variant and camera sensor model were not specified.

## Hardware and firmware

- [Original Optic_Feed_01.ino](Firmware/Optic_Feed_01/Optic_Feed_01.ino)
- [Component inventory](Components.md)
- [Custom camera GPIO mapping](Pin_Connections.md)

### Dependencies

- Arduino IDE and a compatible Arduino-ESP32 board package supporting the actual ESP32-S3 hardware.
- Camera support compatible with `esp_camera.h`, `camera_config_t` and the supplied SCCB field names.
- `WiFi.h` and `esp_http_server.h` from the compatible ESP32 environment.
- Compatible camera module and suitable power/programming hardware.
- A local Wi-Fi network and a browser supporting the MJPEG image stream and the CSS features.

No external JavaScript dependency is used. Exact package and toolchain versions used in the developer's successful test were not provided.

## Setup

1. Identify the actual ESP32-S3 board and camera module. Check their electrical compatibility, physical camera connector, and the source-defined pin mapping before assembly.
2. Open the sketch in Arduino IDE and select the actual ESP32-S3 board, serial connection and appropriate memory/PSRAM settings.
3. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with private local network credentials. Do not commit real credentials.
4. Compile and upload to the correct board using its own programming instructions.
5. Open Serial Monitor at 115200 baud. If the camera fails to initialize, the firmware prints an error code. On successful Wi-Fi connection it prints the camera server's address.
6. Connect the viewing device to the same trusted network, with local client communication permitted.
7. Open the printed HTTP URL in a browser to view the Optic Feed_01 interface. The live image is loaded from `/stream`.

## HTTP endpoints

| Route | Method | Description |
| --- | --- | --- |
| / | GET | Embedded HTML/CSS dashboard |
| /stream | GET | Multipart MJPEG video response |

Both endpoints use port 80. The original firmware does not implement a separate capture endpoint, recording, flash control, motor control, object tracking or remote access service.

## Limitations and privacy

- The network stream uses local, unauthenticated HTTP and should not be exposed to untrusted networks. Only monitor people or spaces where you have appropriate permission.
- The LIVE TRANSMISSION badge and crosshair are CSS-based visual elements, not verified stream status, object detection or target tracking.
- There is no image capture button, server-side storage, video recording or audio stream.
- Although the original comments describe asynchronous streaming, the handler is a long-running request loop. Concurrent viewers or other HTTP requests while streaming have not been independently verified.
- FPS, latency, synchronization stability and effective wireless range are not benchmarked. Firmware settings do not establish a performance guarantee.
- The original camera configuration structure is not fully initialized; some fields such as the grab mode in the no-PSRAM branch are not explicitly assigned. Driver-version compatibility and the fallback branch were not independently tested.
- Wi-Fi initialization waits for a connection indefinitely; no separate timeout, fallback access point or explicit reconnection logic is provided.
- The camera pinout is custom and not interchangeable with the AI-Thinker ESP32-CAM pinout. Check the actual hardware before reproducing the build.
- The original firmware does not include independent electrical inspection, camera calibration or physical test results beyond the developer's confirmation.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Credential review | Existing placeholders retained |
| Dashboard review | Embedded HTML/CSS, no JavaScript |
| Source review | Original pin mapping, camera configuration and streaming logic retained |

Compilation and physical tests were not independently repeated for publication.

## Skills demonstrated

Embedded C/C++, ESP32-S3 camera interface, custom GPIO mapping, PSRAM-aware frame buffering, conditional camera sensor tuning, Wi-Fi integration, HTTP/MJPEG streaming and responsive HTML/CSS design.

## Version history

See [CHANGELOG.md](CHANGELOG.md). Original firmware and dashboard are retained without intentional source or functional changes.
