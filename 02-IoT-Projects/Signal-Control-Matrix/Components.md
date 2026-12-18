# Components

Inventory derived from the supplied firmware and prior project context. Exact board and LED module variants were not independently inspected.

| Item | Quantity | Purpose |
| --- | ---: | --- |
| ESP32 development board (ESP32-C3 intended) | 1 | Wi-Fi, web server, WebSocket and PWM control |
| Red model LED | 1 | Stop indicator |
| Yellow model LED | 1 | Transition indicator |
| Green model LED | 1 | Go indicator |
| Suitable current-limiting resistors or LED driver stages | As required | Match actual low-voltage indicators and GPIO limits |
| Wiring and suitable power supply | As required | Bench prototype connections |

No external audio speaker or haptic actuator is specified: the browser plays synthesized sound and animates the UI.
