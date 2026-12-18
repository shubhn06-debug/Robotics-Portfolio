# AQUA AI

**Project 16 | Embedded Systems · Water level sensing · Animated OLED dashboard**

AQUA AI is a standalone Arduino-based water level monitoring prototype. It maps an analog water sensor reading to a displayed percentage and uses an animated SH1106 OLED HUD, three LEDs and a buzzer to communicate level status.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Analog water sensor acquisition and a mapped 0–100% level display.
- Animated OLED tank with two trigonometric wave effects.
- Rotating radar-style graphic, decorative HUD and status text.
- Rolling 32-sample miniature trend graph.
- Three threshold-dependent LED states and low/high buzzer feedback.
- Startup loading animation and flashing low-level warnings.
- Standalone embedded operation without a network or external dashboard.

## Architecture

```text
Analog water level sensor (A0)
                 |
                 v
Arduino-compatible controller
                 |
                 +--> I2C SH1106 OLED: level, tank, graph and status
                 +--> Red / yellow / green LEDs: level classification
                 +--> Passive buzzer: low and high level alert
```

The loop reads the analog input, maps it to a percentage, constrains the result, updates the alert outputs and redraws the OLED. The displayed percentage is a relative sensor estimate, not a calibrated tank volume.

## Sensor mapping and alert behavior

The original firmware reads `analogRead(A0)`, maps raw readings from 0–700 to integer values from 0–100, then clamps the result to that range. This fixed mapping reflects the supplied code; it is not a verified calibration for all sensors or tanks.

| Displayed reading | OLED status | LED | Buzzer behavior |
| --- | --- | --- | --- |
| 0–24% | WARNING LOW (flashing) | Red | 1,400 Hz when millis() % 500 < 80 |
| 25–69% | STABLE | Yellow | Silent |
| 70–100% | FULL | Green | 2,200 Hz when millis() % 1000 < 50 |

The code clears all LED outputs and stops the current tone before evaluating each new reading. Buzzer cadence is determined by the current millisecond value and actual loop timing; sound duration and cadence are not separately timed or guaranteed. The FULL label at 70% and above is the original threshold classification, not proof that a vessel is physically full.

## OLED interface

- Start screen: AQUA AI and an animated loading bar.
- Main HUD: water percentage, tank fill and wave motion, rotating radar graphic, status panel and live graph.
- The radar angle advances by eight degrees per rendered frame; it is a decorative animation, not a real radar or distance measurement.
- The wave animation offset advances when more than 50 ms has passed since the previous update.
- The graph shifts a 32-element array each frame and stores a quantized level mapped to 0–10 pixels. It starts with zeros and has no timestamps or persistent recording.
- Low-level warning text and corner blocks flash according to the original timing logic.

The loop ends with a 30 ms delay in addition to display rendering and sensor/alert processing. The actual update interval is therefore not exactly 30 ms.

## Hardware

See [Components.md](Components.md) and [Pin_Connections.md](Pin_Connections.md) for the component inventory and source-defined signal map. The exact board, water sensor breakout, display size and buzzer model used in the original build were not supplied; an Arduino Uno-class controller is inferred.

## Firmware and dependencies

- [AQUA_AI.ino](Firmware/AQUA_AI/AQUA_AI.ino)
- Arduino IDE and the compatible board package for the actual controller.
- Arduino core (`Arduino.h`).
- U8g2 (`U8g2lib.h`) with the SH1106 128×64 full-buffer hardware I2C display constructor.
- `Wire.h` for hardware I2C and `math.h` for sine and cosine animations.
- Core analog I/O, mapping, timing and tone functions.

Exact toolchain and library versions used during the original tests were not provided.

## Setup

1. Open the Arduino sketch in Arduino IDE.
2. Install a compatible U8g2 library and select the actual board and upload port.
3. Check the sensor and OLED module requirements and connect the signal pins using [Pin_Connections.md](Pin_Connections.md). Use current-limiting resistors with individual LEDs.
4. Use a suitable, safely isolated low-voltage bench setup. Keep electronic modules and power connections dry, and follow the actual water sensor's intended immersion limitations.
5. Compile and upload the sketch.
6. Observe the boot screen and live HUD, then check the analog sensor response at different demonstration water levels.
7. Observe the matching LED, buzzer and OLED status. Treat the displayed values as relative readings unless independently calibrated for the installed sensor and vessel.

## Limitations

- The fixed 0–700 input mapping is not a calibrated measure of depth or volume. Different sensors, supplies, water conditions and mounting can affect readings.
- No smoothing, hysteresis, independent sensor-fault detection or persistent data logging is implemented.
- The FULL label activates at a displayed percentage of 70 or above; no overflow protection or pump control is provided.
- Despite the AQUA AI branding, the source implements deterministic sensing, mapping, threshold logic and graphical animation rather than AI/ML inference.
- The live graph stores a short history in RAM at frame-dependent intervals; it resets when restarted.
- The original startup fill rectangle uses i - 12 for its width, so early frames pass a negative width and may render unexpectedly depending on library behavior. The source is intentionally preserved.
- The alert timing windows depend on how often the loop executes; short audible pulses may vary.
- No independent sensor calibration, electrical inspection, compilation or physical hardware retest was performed for publication. This is a demonstration, not a dependable flood or safety alarm.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Source review | Original sensor mapping, thresholds, graph and UI retained |
| Credential review | No network credentials present |

## Skills demonstrated

Embedded C/C++, analog sensor acquisition, range mapping, threshold-based control, I2C display interfacing, full-buffer graphics, trigonometric animation, rolling history visualization, GPIO LEDs and audible feedback.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original source, sensing behavior, thresholds, graphical interface, animations and alerts are retained without intentional modifications.
