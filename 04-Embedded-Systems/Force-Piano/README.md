# FORCE PIANO

**Project 19 | Embedded Systems · FSR · Interactive audio and light**

FORCE PIANO is a standalone pressure-responsive electronic instrument prototype. It uses an analog force-sensitive resistor (FSR), exponential smoothing, variable buzzer pitch, PWM LED brightness and an animated SH1106 OLED interface. Unlike a conventional piano, it produces a single variable-frequency tone rather than a keyboard of discrete musical notes.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Live analog FSR sensing with exponential moving average (EMA) filtering.
- Variable-frequency buzzer output based on filtered sensor input.
- PWM LED brightness from the same filtered reading.
- Animated OLED boot screen, wave graphic, segmented pressure bar, numeric pressure and tone panels, status text, side visualizer and center reactor effect.
- Four-stage touch/force classification.
- Serial diagnostics at 9600 baud.
- Standalone operation with no networking.

## System architecture

```text
FSR voltage divider (A0)
            |
            v
Arduino-compatible controller
            |
            v
EMA filtered sensor value
            |
            +--> PWM mapping (D9) --> LED
            +--> Frequency mapping (D8) --> Buzzer
            +--> I2C OLED --> Numeric readout and animations
            +--> Serial diagnostics
```

## Signal processing and output mapping

The original filter uses a previous-value coefficient of 0.85 and a new-sample coefficient of 0.15:

```cpp
smoothValue = (smoothValue * 0.85) + (fsrValue * 0.15);
```

The smoothed state begins at zero. The floating-point value is converted to an integer before the Arduino mapping operations. The LED command is mapped from the assumed 0–1023 ADC range to 0–255 and constrained. The tone command is mapped from 0–1023 to 120–2500 Hz. The actual buzzer is muted when the floating-point filtered value is at or below 15.

| Illustrative settled integer reading | PWM command | Calculated tone value |
| ---: | ---: | ---: |
| 0 | 0 | 120 Hz (muted) |
| 256 | 63 | 715 Hz |
| 512 | 127 | 1,311 Hz |
| 768 | 191 | 1,906 Hz |
| 1023 | 255 | 2,500 Hz |

These are calculated map outputs for given integer inputs, not measured pressure values, measured frequencies or claims that the filtered state always reaches the exact endpoints. Higher sensor readings correspond to stronger light and higher tone commands for a divider with the intended polarity. Actual sensor response, sound quality and brightness depend on hardware.

## Status classification

| Filtered value | Original OLED status |
| --- | --- |
| Below 80 | STANDBY |
| 80 to below 300 | LIGHT TOUCH |
| 300 to below 700 | MEDIUM FORCE |
| 700 and above | MAX POWER |

The classification, silence threshold and reactor animation threshold are independent. The tone is enabled above 15 and the center reactor graphic is drawn above 120.

## OLED interface

The original page is drawn using the SH1106 128×64 full-buffer U8g2 constructor. The boot screen displays a progress bar, followed by a main screen with animated sine wave, raw-scale filtered pressure, mapped tone value, segmented bar, status and signal decorations. The wave offset advances three units per loop. It is a generated animation rather than a measured acoustic waveform.

The serial output reports the truncated filtered pressure value and mapped tone value even when the buzzer is muted. The firmware ends each loop with a 15 ms delay, so the actual sample rate and animation speed also depend on display, serial and processing overhead.

## Hardware and firmware

- [Original Force_Piano.ino](Firmware/Force_Piano/Force_Piano.ino)
- [Component inventory](Components.md)
- [GPIO and suggested wiring](Pin_Connections.md)

The controller is inferred to be an Arduino Uno-class development board from the supplied ADC range and PWM pin usage. Exact board, FSR, OLED module, resistor values and buzzer model used during testing were not specified.

## Dependencies

- Arduino IDE and a board package matching the actual controller.
- Arduino core (`Arduino.h`) for analog input, PWM, GPIO, tone, mapping, serial and delay.
- U8g2 library supporting the SH1106 128×64 full-buffer hardware I2C display class.
- `Wire.h` for hardware I2C and `math.h` for the generated waveform.

Exact IDE, core and U8g2 versions used during the developer's original successful test were not supplied.

## Setup

1. Open the Arduino sketch, install a compatible U8g2 library and select the actual board and upload port.
2. Identify the FSR, divider resistor, LED, buzzer and display specifications. Use [Pin_Connections.md](Pin_Connections.md) to assemble compatible circuits.
3. Ensure the FSR divider voltage remains within the controller ADC limits, the LED uses an appropriate series resistor, and buzzer and OLED requirements are met.
4. Compile and upload the sketch.
5. Observe the FORCE PIANO startup screen. Open Serial Monitor at 9600 baud for diagnostic values.
6. Apply force within the FSR's intended operating range; observe the smoothed value, tone, LED intensity and status. On release the filter decays toward the idle reading and the buzzer mutes when the threshold is satisfied.

## Limitations

- Raw and smoothed sensor values are not calibrated force or pressure measurements in physical units. Response depends on FSR characteristics, mounting and divider selection.
- There is no discrete musical-note quantization, keyboard, polyphony, volume control, MIDI or audio recording.
- The EMA introduces response lag and is applied per sample; its effective time response depends on loop timing.
- The tone range and PWM mapping assume the original 0–1023 ADC range; compatibility and simultaneous tone/PWM behavior depend on the actual board core and timer resources.
- The display and serial output show the mapped tone value even when the buzzer is silent. Status and tone thresholds are not identical.
- The waveform, reactor and signal icons are generated graphical effects. They are not independent sensors or an acoustic spectrum.
- Some elements may clip or overlap at certain input levels. The original wave offset is an incrementing integer without explicit wraparound, and the display is not independently tested for long-running behavior.
- No fault detection, calibration wizard, persistent logging or network control is implemented.
- No independent force calibration, electrical inspection, firmware compilation or physical hardware retest was performed during publication.

## Verification

| Check | Result |
| --- | --- |
| Firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static source review | EMA coefficients and original mappings/thresholds retained |
| Credential review | No network or access credentials in the source |

## Skills demonstrated

Embedded C/C++, FSR voltage-divider interfacing, ADC acquisition, EMA smoothing, integer mapping, PWM brightness, frequency generation, I2C OLED drawing, trigonometric animation and serial diagnostics.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original sensing logic, EMA filter, display, animations, frequencies, thresholds and timing are retained without intentional source modifications.
