# GPIO mapping

| Peripheral | Signal | Arduino pin |
| --- | --- | --- |
| Matrix driver | DIN | D11 |
| Matrix driver | CLK | D13 |
| Matrix driver | CS / LOAD | D10 |
| Buzzer | Tone control | D3 |

The LedControl constructor specifies data, clock, chip select and a single device. The sketch uses `tone()` and `noTone()` on D3.

Supply and ground wiring are not specified in the code. Use the supply suitable for each actual module and a common ground, and verify electrical requirements before connecting. Use a suitable driver for a sounder that requires more current or a different voltage than the board output supports. Do not treat this signal table as a physical connector pin order or a power-distribution design.

The Arduino Uno R3 is a reasonable inferred board, but the exact tested board and display module have not been confirmed.
