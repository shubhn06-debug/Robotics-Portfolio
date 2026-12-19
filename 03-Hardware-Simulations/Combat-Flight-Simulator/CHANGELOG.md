# Changelog

## Zenith Edition — graphics and audio upgrade (2026-12-20)

- Replaced the previous standalone Alpine Strike HTML with Zenith Edition.
- Added cinematic lighting and bloom, edge smoothing, terrain and water refinements, animated harbour traffic, and enhanced exhaust and combat effects.
- Added layered stereo engine, wind, weapons and explosion audio, directional combat sounds, and adjustable audio mix controls.
- Added Spacebar firing when the hardware is disconnected.
- Retained the ESP8266 connection label, Arduino sketches, MPU6050 input, 115200 baud telemetry, and existing hold-to-fire protocol.
- Verified Chromium rendering, audio output, quality presets and simulated serial input; physical controller performance and device FPS have not been independently tested.

## Alpine Strike — initial portfolio publication (2026-12-19)

- Published the Phase 8 Alpine Strike HTML without modifying the game.
- Published the original controller firmware as supplied.
- Added an optional hold-to-fire sketch that reports FIRE_ON and FIRE_OFF to match the existing browser protocol. All other firmware logic is preserved.
- Documented dependencies, pin connections, components, setup, serial protocol, validation and limitations.
- Updated the main portfolio and Hardware Simulations indexes.
- Recorded prior browser and simulated serial validation; physical integration and compilation of the optional firmware remain pending verification.

## ESP8266 hardware identification correction (2026-12-19)

- Corrected the confirmed controller model family to ESP8266 in the project documentation and game connection button.
- Preserved both Arduino sketches, GPIO mapping, serial protocol and flight logic.
