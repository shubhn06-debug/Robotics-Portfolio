# Component inventory

| Component | Quantity | Function |
| --- | ---: | --- |
| Arduino-compatible development board (Uno-class assumed) | 1 | Display and audio control |
| MAX7219-type 8×8 LED matrix module | 1 | Digit bitmap rendering and full-matrix flashing |
| Compatible passive buzzer | 1 | Frequency-controlled audio feedback |
| Jumper wires | As required | Signal and common-ground connections |
| Compatible USB programming/power cable | 1 | Firmware upload and suitable board power |
| Suitable driver or separate supply | If required | Match the sounder and display's electrical requirements |

Part models and the exact tested assembly are not independently confirmed. A passive buzzer is inferred from the use of two different `tone()` frequencies, and a MAX7219-type display is inferred from the LedControl interface. Verify actual component pinouts, logic levels, current requirements and power source before connecting.
