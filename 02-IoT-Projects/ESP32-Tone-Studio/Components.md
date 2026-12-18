# Component inventory

| Component | Quantity | Function |
| --- | ---: | --- |
| ESP32 development board (GPIO 25 exposed) | 1 | Local access point, HTTP server, tone scheduling |
| Passive buzzer or suitable piezo transducer | 1 | Variable-frequency sound output |
| Jumper wires | As required | Signal and ground connections |
| Compatible USB data/power cable | 1 | Programming and power |

A phone or computer with Wi-Fi and a browser is also needed for the dashboard.

The exact ESP32 board and buzzer model are not confirmed in the supplied source. An ESP32 DevKit-class board and passive sounder are inferred from GPIO 25 and the frequency-controlled `tone()` implementation. An active buzzer is not equivalent to a variable-frequency passive buzzer. Use a suitable driver circuit if the buzzer's electrical requirements exceed the board's GPIO capabilities.
