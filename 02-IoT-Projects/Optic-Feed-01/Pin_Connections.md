# Custom ESP32-S3 camera GPIO mapping

These GPIO assignments are taken directly from the supplied firmware. Use this custom configuration only with compatible hardware; do not substitute the AI-Thinker pin map from another ESP32-CAM project.

| Camera signal | ESP32-S3 GPIO |
| --- | ---: |
| PWDN | -1 (not assigned) |
| RESET | -1 (not assigned) |
| XCLK | 15 |
| SCCB data (SIOD) | 4 |
| SCCB clock (SIOC) | 5 |
| D7 (Y9) | 16 |
| D6 (Y8) | 17 |
| D5 (Y7) | 18 |
| D4 (Y6) | 12 |
| D3 (Y5) | 10 |
| D2 (Y4) | 8 |
| D1 (Y3) | 9 |
| D0 (Y2) | 11 |
| VSYNC | 6 |
| HREF | 7 |
| PCLK | 13 |

XCLK uses the original LEDC channel 0 and timer 0 with a 10 MHz setting. PWDN and RESET are not assigned to GPIOs in the sketch; external hardware may still require correct handling of those signals according to the actual camera documentation.

The source specifies signal assignments, not physical connector order, power or ground wiring. Verify the actual ESP32-S3 board pinout, camera connector and electrical requirements before connecting or powering the camera. No flash LED, SD card, or additional peripheral pin is configured in this firmware.
