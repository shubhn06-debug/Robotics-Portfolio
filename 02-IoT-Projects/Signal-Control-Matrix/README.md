# Signal Control Matrix

**ESP32-based IoT traffic signal demonstration prototype**

A three-light model controller with an embedded browser dashboard, manual color selection, automated sequencing and adjustable LED intensity. It combines local Wi-Fi, WebSocket messaging, PWM outputs and non-blocking timing for an interactive educational prototype.

## Features

- Manual selection of red, yellow and green signals; selecting the active signal again switches it off.
- Automatic repeating green → yellow → red sequence.
- Non-blocking sequence timing using millis().
- PWM intensity control from 0 to 255.
- WebSocket command processing and state broadcasts to connected browsers.
- Glassmorphism interface, animated signal glow, CSS screen shake and synthesized mechanical sound using Web Audio API.
- WebSocket reconnect attempts after disconnection.
- ESP32-hosted HTTP interface on port 80 and WebSocket server on port 81.

## Architecture

```
Phone / laptop browser
       |
 Local Wi-Fi network
       |
 HTTP :80 / WebSocket :81
       |
     ESP32
       |
 PWM GPIO4 / GPIO5 / GPIO6
       |
 Red / Yellow / Green model LEDs
```

The firmware uses C++/Arduino with HTML/CSS/JavaScript embedded in the sketch. It joins an existing Wi-Fi network rather than creating its own access point.

## Sequence timing

| Phase | Configured duration |
| --- | ---: |
| Green | 5000 ms |
| Yellow | 2000 ms |
| Red | 5000 ms |
| Nominal total | 12000 ms |

Enabling auto mode starts at green; disabling it switches all outputs off. A manual color command disables auto mode and toggles the selected output. Brightness commands apply the same intensity value to the currently active output. Timing is configured for a classroom model, not a road signal.

## Files

| File | Description |
| --- | --- |
| [Firmware](Firmware/Signal_Control_Matrix/Signal_Control_Matrix.ino) | Original supplied sketch including embedded dashboard |
| [Components.md](Components.md) | Code-derived component inventory |
| [Pin_Connections.md](Pin_Connections.md) | GPIO mapping |
| [CHANGELOG.md](CHANGELOG.md) | Publication history |

## Dependencies and setup

1. Install Arduino IDE and the Espressif Arduino-ESP32 board package. Select the development board used for the project. The established project context identifies an ESP32-C3; the sketch itself does not specify a board model.
2. Install the WebSockets library (arduinoWebSockets / Links2004). The ESP32 board package supplies WiFi and WebServer.
3. Review [Pin_Connections.md](Pin_Connections.md) and configure compatible low-voltage indicator LEDs with appropriate current limiting for the actual board.
4. Open the sketch in its matching Arduino folder. Replace the supplied YOUR_WIFI_SSID and YOUR_WIFI_PASSWORD placeholders locally with your private network credentials before flashing. Never commit them.
5. Compile and upload using the selected board. Open Serial Monitor at 115200 baud and wait for the local IP address.
6. Connect the browser device to the same network and open the printed IP address in the browser.
7. Test each color, brightness slider and auto sequence on the model. The sound effects depend on browser audio support and user-gesture policies.

Exact board core and external-library versions were not provided.

## WebSocket protocol

| Text message | Function |
| --- | --- |
| `1` | Toggle red |
| `2` | Toggle yellow |
| `3` | Toggle green |
| `A:1` | Enable auto sequence |
| `A:0` | Disable auto and switch off outputs |
| `B:<value>` | Set PWM brightness (UI range 0–255) |

The firmware broadcasts light state (0–3), brightness messages and automatic mode messages after applicable changes. Initial client state is not sent explicitly upon connection.

## Verification and limitations

- **Developer-tested:** Shubh Nair confirms successful firmware compilation and physical hardware testing.
- **Publication checks:** embedded dashboard JavaScript syntax was checked successfully with Node.js. All uploaded files will be checked against the prepared content. Firmware compilation and physical hardware testing were not independently repeated for this upload.
- Educational low-voltage traffic-light model only. Not a certified traffic signal controller and not suitable for any public-road, railway or other real traffic use.
- No application authentication or encrypted WebSocket transport; use only a private demonstration network, and never expose the interface publicly.
- Server does not strictly validate received brightness ranges or color commands. The browser controls are not a security boundary.
- Initial state is not automatically synchronized to newly connected clients; state broadcasts follow subsequent commands or sequencing changes.
- Wi-Fi startup waits indefinitely for a connection and has no explicit timeout; browser WebSocket reconnection is implemented, but firmware Wi-Fi recovery is not explicitly managed by this sketch.
- The CSS shake is visual feedback, not physical haptics. Sound effects require compatible browser audio behavior.
- No countdown display, physical emergency control or intersection traffic coordination is implemented in this supplied version.

All original firmware behavior, UI styling, animations, audio synthesis, GPIO assignments and credential placeholders are preserved.
