# LED Matrix Countdown System

**Project 14 | Embedded Systems · Arduino · Visual and audio output**

A standalone Arduino demonstration of bitmap rendering, LED matrix control and synchronized buzzer feedback. The display counts down from 9 to 0 with increasingly short pauses between beeps, then plays a flashing visual/audio finale and repeats.

**Developer:** Shubh Nair  
**Validation:** Firmware compilation and physical hardware testing successfully completed by the developer (developer-reported).

## Features

- Single 8×8 LED matrix driven using the LedControl library.
- Ten custom digit bitmaps, each consisting of eight 8-bit rows.
- Automatic 9-to-0 countdown with progressively shorter display intervals.
- Fixed 1,200 Hz countdown tone and 2,500 Hz finale tone.
- Ten full-matrix flashes synchronized with the finale tone.
- Matrix intensity initialized to 10; brightness can be adjusted in the source.
- Automatic repetition after a one-second pause; no network required.

## Architecture

```text
Arduino-compatible board
        |                    |
        | DIN / CLK / CS     | Tone output
        v                    v
MAX7219-type 8x8 matrix     Passive buzzer
        |
        v
Digit bitmaps + visual finale
```

The sketch uses `LedControl(11, 13, 10, 1)` to control one display device. The digit table is indexed from 0 to 9; `displayNumber()` writes all eight rows to device 0. During setup the display is enabled, initialized at intensity 10, and cleared.

## Timing and behavior

| Stage | Original behavior |
| --- | --- |
| Countdown | Digits 9 through 0 |
| Countdown sound | 1,200 Hz for 80 ms on each digit |
| Inter-digit pause | Mapped from 900 ms at digit 9 to 120 ms at digit 0 |
| Finale | 10 iterations of full-matrix illumination followed by clearing |
| Finale sound | 2,500 Hz during each 120 ms illuminated phase |
| Finale off period | 120 ms per iteration |
| Repeat pause | 1,000 ms |

The source's finale comment is retained verbatim; it refers solely to an LED flashing and buzzer animation. No other actuator or output is implemented.

The countdown uses accelerated timing, not ten precise one-second ticks. Each digit's duration includes the 80 ms tone interval plus the mapped pause, and the full cycle includes animation and display-command overhead.

## Hardware

See [Components.md](Components.md) and [Pin_Connections.md](Pin_Connections.md). An Arduino Uno-class board, MAX7219-style module and passive buzzer are inferred from the pin mapping and libraries. The exact board and module models used during the original test were not supplied.

## Firmware and dependencies

- [LED_Matrix_Countdown.ino](Firmware/LED_Matrix_Countdown/LED_Matrix_Countdown.ino)
- Arduino IDE with the board package appropriate to the actual development board.
- A compatible LedControl library providing the constructor and display methods used in the sketch.
- Arduino core functions supporting binary bitmap constants, `tone()`, `noTone()`, `map()` and `delay()`.

The exact library and board-core versions used by the developer were not provided.

## Setup

1. Open the Arduino sketch in Arduino IDE.
2. Install the compatible LedControl library through the Arduino library manager or the library's applicable installation method.
3. Select the actual development board and serial/upload port.
4. Check the component pinouts and electrical requirements. Connect the matrix signal pins and buzzer control as described in [Pin_Connections.md](Pin_Connections.md).
5. Compile and upload the sketch.
6. Observe the countdown and synchronized beeps. The full-screen flash sequence follows zero, after which the cycle restarts.
7. If experimenting with the display, use the appropriate brightness for the actual module and viewing conditions.

## Limitations

- Blocking `delay()` calls make the sketch unsuitable for concurrent interactive tasks without a future redesign.
- The countdown is an accelerating animation rather than a clock or calibrated timer.
- Fixed 9-to-0 sequence; no external start, pause, reset or duration controls are implemented.
- Designed for one 8×8 matrix device. Bitmap orientation may depend on actual module orientation and wiring.
- Buzzer output is monophonic, and the actual loudness depends on the sounder and driver.
- The finale uses rapid LED flashing; avoid exposing photosensitive viewers to it.
- Exact board and component models, toolchain versions, electrical inspection and timing measurements have not been independently verified.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Digit bitmap validation | All ten digits have eight 8-bit rows |
| Credential review | No network credentials present |
| Source preservation | Supplied code retained without intentional modifications |

Compilation and physical testing were not independently repeated during publication.

## Skills demonstrated

Embedded C/C++, array-based bitmap rendering, binary encoding, LED matrix row addressing, peripheral control, frequency generation, timing sequences and hardware/software integration.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original digit bitmaps, frequencies, timing intervals, visual finale and repeat behavior are retained.
