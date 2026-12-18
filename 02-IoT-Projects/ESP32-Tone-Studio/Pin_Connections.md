# GPIO mapping

| ESP32 connection | Buzzer connection | Function |
| --- | --- | --- |
| GPIO 25 | Signal / positive on a compatible two-terminal passive buzzer | Frequency-controlled audio output |
| GND | Negative / ground | Common ground |

The sketch sets GPIO 25 as OUTPUT and uses `tone()` and `noTone()` for audio generation.

Check the buzzer's datasheet and board pinout before connecting it. A compatible low-current passive sounder is assumed; use an appropriate driver for higher-current or separately powered devices. A three-pin module may have different power and signal requirements. Do not connect a bare low-impedance speaker directly to a GPIO. The exact tested wiring and component model were not supplied.

USB supplies power and serial programming access; no dedicated sensor or motor connections are defined in this firmware.
