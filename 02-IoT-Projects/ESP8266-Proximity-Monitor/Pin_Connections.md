# GPIO mapping

| Peripheral | Signal | ESP8266 GPIO | Common NodeMCU label |
| --- | --- | ---: | --- |
| Ultrasonic sensor | TRIG | 5 | D1 |
| Ultrasonic sensor | ECHO | 4 | D2 |
| IR obstacle sensor | Digital OUT | 0 | D3 |
| Buzzer | Control input | 2 | D4 |

GPIO numbers are confirmed in the supplied sketch. D-labels are comments in the sketch and depend on the actual development board. Supply and ground wiring were not supplied; use the correct supply for each module, a common ground and logic levels compatible with the ESP8266. If an ultrasonic echo or IR output operates at 5 V, use appropriate level conversion before connecting it to a 3.3 V GPIO. Use a suitable buzzer driver if the current or voltage required exceeds the GPIO's capabilities.

## Startup constraints

GPIO 0 and GPIO 2 are boot-sensitive pins on the ESP8266. Ensure the connected IR output and buzzer circuit allow normal startup and firmware upload. In particular, GPIO 0 must not be held low during reset for normal flash execution, and GPIO 2 must not be held low at startup. Do not tie GPIO 2 directly to the supply; it can be driven by the ROM during flashing. Consult [Espressif's ESP8266 boot-mode guide](https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html) and the actual development board's wiring documentation.

The original startup pin assignments are intentionally preserved. These notes are wiring considerations, not confirmation of an independently inspected assembly.
