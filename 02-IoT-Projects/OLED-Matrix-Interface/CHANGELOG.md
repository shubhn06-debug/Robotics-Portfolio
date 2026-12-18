# Changelog

## Initial portfolio publication

- Published the supplied ESP8266 OLED Matrix Interface sketch in an Arduino-compatible sketch folder.
- Replaced the hardcoded access-point password with a configurable placeholder and a local-only configuration comment.
- Corrected robot mode handling: resetToStaticApp() now executes only on initial entry rather than before the mode check, allowing repeated ROBO commands to cycle all four expression states.
- Preserved original embedded HTML/CSS/JS, drawing, casting, clock, sensor display, animation and communication logic.
- Added README, component list, pin map, dependency/setup information and known limitations.
- Updated main and IoT project indexes.

Source reviewed; complete firmware compilation and physical testing have not been performed during this publication.
