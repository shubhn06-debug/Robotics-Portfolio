# SMART FORCE ANALYZER

**Project 18 | Embedded Systems · Force-sensitive resistor · OLED visualization**

SMART FORCE ANALYZER is a standalone Arduino-based demonstration that converts a force-sensitive resistor (FSR) analog signal into a relative percentage, displays it through an animated SH1106 OLED interface and provides threshold-dependent buzzer feedback. It is a separate project from ForceSense LED, which instead maps a similar sensor input to PWM LED brightness.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- FSR acquisition through analog input A0 and a displayed relative level from 0–100%.
- Custom OLED boot animation with loading bar and a three-note startup sound.
- Large percentage readout, four-level status box and horizontal fill bar.
- Animated concentric pulse graphic and five signal-level bars.
- High-pressure warning label and frequency-based audible feedback.
- Standalone operation without network connectivity or an external application.

## Architecture

```text
FSR + appropriate voltage divider
                |
                | Analog voltage (A0)
                v
Arduino-compatible controller
       |
       +--> Map and constrain --> SH1106 OLED (hardware I2C)
       |
       +--> Threshold-based tone output (D8) --> Buzzer
```

The sketch reads the sensor with `analogRead()`, maps the original 0–1023 raw range to an integer 0–100 percentage and constrains it to that range. It updates the buzzer, advances the animation state, redraws the OLED and waits 30 ms before repeating. Total frame time includes rendering and other processing.

## Display classifications

| Relative sensor percentage | Status |
| --- | --- |
| 0–24 | LIGHT |
| 25–54 | MEDIUM |
| 55–79 | HARD |
| 80–100 | EXTREME |

The source displays HIGH PRESSURE ALERT when the percentage is strictly greater than 85 (86–100%). Otherwise the lower text reads SYSTEM MONITORING.

## Audible feedback

The buzzer thresholds are independent of the four OLED classification thresholds.

| Relative sensor percentage | Runtime buzzer output |
| --- | --- |
| 0–40 | Silent |
| 41–70 | 900 Hz |
| 71–90 | 1,600 Hz |
| 91–100 | 2,200 Hz |

These are continuous tone commands while a level is selected, rather than periodic beeps. The original startup sequence plays 900 Hz for 80 ms, 1,300 Hz for 80 ms and 1,800 Hz for 120 ms with the supplied intervening delays, before silencing the buzzer and running the boot animation.

## OLED rendering

The original UI uses the U8g2 full-frame buffering constructor for SH1106 128×64 hardware I2C. The main screen comprises an inverse header, size-aware numeric value, status box, a bar mapped to 0–104 pixels, a pulse graphic with a size derived from the percentage, five equal-height signal bars and bottom warning text. These bars represent a current reading, not five independent measurements or a historical graph. The pulse animation begins at zero and then oscillates between two and eight units after its first upward sweep.

## Hardware and firmware

- [Original Smart_Force_Analyzer.ino](Firmware/Smart_Force_Analyzer/Smart_Force_Analyzer.ino)
- [Component inventory](Components.md)
- [GPIO mapping and proposed sensor wiring](Pin_Connections.md)

An Arduino Uno-class board is inferred from the source's analog range and pin labels. The exact controller, FSR part, display size, resistor values and buzzer used in the developer's build were not supplied.

## Dependencies

- Arduino IDE and board package matching the actual controller.
- Arduino core (`Arduino.h`) for analog sensing, mapping, GPIO, delay and tone functions.
- `Wire.h` for hardware I2C.
- A compatible U8g2 library providing the SH1106 128×64 full-buffer hardware I2C class, fonts and drawing functions used in the sketch.

Exact IDE, board core and library versions used in original hardware testing were not supplied.

## Setup

1. Open the Arduino sketch and install a compatible U8g2 library.
2. Select the actual development board and upload port.
3. Verify the FSR, fixed resistor, OLED and buzzer specifications. Assemble the voltage divider and signal connections using the guidance in [Pin_Connections.md](Pin_Connections.md).
4. Ensure the analog divider output stays within the ADC input's permitted range and that all peripherals have suitable supply and driver arrangements.
5. Compile and upload the sketch.
6. Observe the startup sound and loading screen, then apply gentle force within the sensor's intended operating range.
7. Compare the displayed relative level, classification, pulse graphic and threshold tone. These represent a normalized sensor signal, not calibrated physical force or pressure.

## Limitations

- FSR response depends on the sensor, fixed resistor, loading area and mechanical arrangement. The percentage is not calibrated to Newtons, Pascals or another physical quantity.
- The mapping assumes the raw ADC range 0–1023. Other board configurations may require a different range.
- No filtering, hysteresis, deadband or user calibration interface is implemented; readings near thresholds may cause changes in class and sound.
- The OLED status, high-warning message and tone thresholds are different by design in the original source.
- The rotating or pulsing visual elements and signal bars are decorative representations of the current reading, not additional sensor channels. The supplied UI may clip or overlap elements at some values because graphics are drawn close to the display edges.
- Startup uses blocking delays; runtime update and animation timing depend on processing and OLED refresh overhead.
- No data logging, remote monitoring, independent fault detection or safety-rated warning mechanism is implemented.
- No independent force calibration, electrical inspection, firmware compilation or physical hardware retest was performed for publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static threshold review | OLED, buzzer and warning boundaries documented |
| Credential review | No network or access credentials in the source |

## Skills demonstrated

Embedded C/C++, FSR sensor interfacing, ADC mapping, I2C OLED visualization, animation state management, U8g2 font and graphics rendering, threshold-based control and audible feedback.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original sensor mapping, OLED design, animations, startup sound, status thresholds and buzzer frequencies are retained without intentional modifications.
