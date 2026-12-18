# GPIO mapping

The supplied firmware defines the following AI-Thinker ESP32-CAM camera interface. These are camera interface signals normally routed on the matching board, not additional external jumper connections.

| Camera signal | GPIO |
| --- | ---: |
| PWDN | 32 |
| RESET | -1 (not assigned) |
| XCLK | 0 |
| SCCB SDA (SIOD) | 26 |
| SCCB SCL (SIOC) | 27 |
| D7 (Y9) | 35 |
| D6 (Y8) | 34 |
| D5 (Y7) | 39 |
| D4 (Y6) | 36 |
| D3 (Y5) | 21 |
| D2 (Y4) | 19 |
| D1 (Y3) | 18 |
| D0 (Y2) | 5 |
| VSYNC | 25 |
| HREF | 23 |
| PCLK | 22 |
| Flash LED | 4 |

GPIO 4 is initialized as an output at LOW. No external LED or flash-control endpoint is specified. The camera clock uses the original LEDC channel 0/timer 0 and 10 MHz XCLK configuration.

For programming and power connections, follow the actual board and programmer documentation. The supplied sketch does not identify the programmer or its wiring. Check board pinouts, logic levels, and power requirements, and do not use these internally assigned camera signals as spare peripheral pins. No SD-card functionality is included in this firmware.
