# Synth Flight — Zenith Edition

**Hardware Simulations | Phase 8 | ESP8266 · MPU6050 · Web Serial · Three.js**

Synth Flight is an interactive browser-based flight simulator with a physical motion-sensing controller. Tilt the controller to steer the aircraft and use an active-low push button to fire. Zenith Edition builds on the Alpine Strike environment with enhanced visual rendering and layered audio while retaining the existing flight, hardware input, radar and combat logic.

## Features

- Motion-based pitch and roll control, startup neutral calibration, smoothing and in-game axis inversion.
- USB serial telemetry at 115200 baud, mouse control and Spacebar firing when disconnected.
- Real-time flight graphics with a detailed fighter, twin exhausts, mountain scenery, animated water reflections, city skyline and bridge.
- Cinematic lighting and bloom, edge smoothing, improved aircraft surfaces, water and terrain, animated harbour traffic, and enhanced combat visual effects.
- Layered stereo turbine, wind, gunfire, explosions, spatial enemy audio and cockpit alerts, with independent audio mix controls.
- Target acquisition and lock display, aircraft-relative tactical radar, hostile aircraft, weapon heat and mission progression.
- Chase, combat and cinematic camera modes, HUD visibility control and four graphics quality presets.
- Self-contained HTML with embedded graphics, fonts and Three.js. The game can be opened locally without fetching assets.

## Files

| File | Purpose |
| --- | --- |
| [Zenith Edition HTML](Software/Synth_Flight_Zenith_Edition.html) | Latest standalone graphics and audio upgrade (5.29 MB) |
| [OriginalController.ino](Firmware/OriginalController/OriginalController.ino) | Original developer-supplied Arduino sketch, unchanged |
| [HoldToFireController.ino](Firmware/HoldToFireController/HoldToFireController.ino) | Optional firmware variant compatible with the published game's firing protocol |
| [Components.md](Components.md) | Hardware inventory |
| [Pin_Connections.md](Pin_Connections.md) | Wiring and GPIO map |
| [CHANGELOG.md](CHANGELOG.md) | Release history |

## System architecture

```mermaid
flowchart LR
    MPU["MPU6050"] -->|I2C| ESP["ESP8266"]
    BTN["Push button"] -->|GPIO2| ESP
    ESP -->|USB serial 115200| WEB["Browser / Web Serial"]
    WEB --> SIM["Flight simulation"]
    SIM --> HUD["3D scene, radar and HUD"]
```

## Firmware and serial protocol

The original firmware measures pitch and roll from accelerometer readings using trigonometric calculations, averages 100 startup samples for offsets, and applies exponential smoothing with a coefficient of 0.15. It configures the MPU6050 for ±8 g acceleration, ±500 °/s gyroscope range and a 21 Hz filter. The main loop includes a 20 ms delay. The browser separately calibrates its neutral position from 30 valid telemetry samples and applies its existing dead zone and filtering.

| Message | Browser behavior |
| --- | --- |
| `pitch,roll` (degrees, e.g. `12.50,-8.75`) | Update the existing motion-control pipeline |
| `FIRE_ON` | Start or continue firing |
| `FIRE_OFF` | Stop firing |
| `FIRE` | Legacy message emitted by the supplied original sketch; ignored by this HTML |

**Use the HoldToFireController sketch for full compatibility with Zenith Edition.** It sends the button state each sample. This changes only the firing message format; GPIO, calibration, sensor settings, angle calculations, smoothing, baud rate and timing are unchanged. The original sketch is included for source preservation.

## Dependencies

- Arduino IDE with Arduino ESP8266 board support and the appropriate ESP8266 board selected.
- Adafruit MPU6050, Adafruit Unified Sensor and Adafruit BusIO (install via Arduino Library Manager).
- Standard Wire library included with the ESP8266 Arduino core.
- Chrome or Edge on a computer with Web Serial and WebGL support.
- USB data cable and, if required by the board, an appropriate USB serial driver.

Exact tested Arduino core and library versions were not supplied. GPIO4 and GPIO5 are explicit I2C pins in the ESP8266 sketch. The sketch uses ESP8266 GPIO numbering.

## Setup and operation

1. Connect the MPU6050 and push button as described in [Pin_Connections.md](Pin_Connections.md).
2. Open the compatible sketch in Arduino IDE, select the ESP8266 board and connected serial port, compile, and upload. Use the USB-to-serial interface on your ESP8266 development board.
3. Download the complete HTML file from GitHub and open it directly in Chrome or Edge. Do not use the GitHub source preview for gameplay.
4. Close Arduino Serial Monitor or any other program occupying the serial port. Keep the controller stationary in its neutral position during startup and browser calibration.
5. Select **CONNECT ESP8266**, choose the board's serial port, and wait for the connected status.
6. Tilt the controller. Use the settings panel to invert either axis if needed. Press and hold the physical push button to fire and release it to stop when using the compatible sketch.
7. Use **C** to change cameras, **H** to hide/restore the HUD, **M** to enable or mute sound, **Space** to fire while disconnected, and the settings button for graphics quality, cinematic effects, audio mixing and telemetry.

## Validation

| Check | Status |
| --- | --- |
| HTML graphics, camera switching, quality presets and mouse fallback | Exercised in Chromium; Zenith rendering and quality preset switching checked |
| Serial parsing, neutral calibration, inversion and hold-to-fire commands | Passed Zenith simulated serial tests at 115200 baud |
| Audio initialization and synthesized sound output | Verified in Chromium |
| Original control, flight dynamics, lock and radar sections | Compared against the Phase 8 baseline |
| Original sketch source | Preserved as supplied |
| Compatible sketch | Reviewed for protocol matching; compilation and physical testing pending |
| Physical hardware testing of this exact combined release | Not independently verified |

## Limitations

- The original sketch uses accelerometer-derived angles; it does not implement gyroscope fusion. Fast motion can influence tilt estimates.
- The firmware has no dedicated button debounce. The compatible variant reports the current state each loop; physical testing is needed to assess switch behavior.
- The game requires a browser and graphics hardware capable of WebGL. Frame rate varies with the device, resolution and quality selected.
- The simulator is an educational prototype with simplified flight and combat physics. It is not qualified for real-world flight training.
- The unchanged game does not implement a serial disconnect timeout that forces firing off; stop gameplay and reconnect or reload if communication is interrupted.

## Third-party assets

The standalone HTML retains the notices for Three.js (MIT), the embedded fonts (SIL Open Font License), and the CC0 Table Mountain 1 (Pure Sky) sky image from Poly Haven by Greg Zaal and Jarod Guest. No new license is granted for the portfolio's original project code.

For release history, see [CHANGELOG.md](CHANGELOG.md).
