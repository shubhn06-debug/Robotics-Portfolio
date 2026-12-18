# EnviroGuard Gas & Flame Monitor

**Project 27 | Embedded Systems | Analog sensing, local alerts and OLED visualization**

EnviroGuard is an educational microcontroller prototype that combines an MQ-2 analog gas sensor and digital flame sensor with a three-level LED indicator, audible alarm and custom SH1106 OLED dashboard. The original firmware displays the title ENV MONITOR v1.0.

## Features

- MQ-2 analog readings and bounded gas level progress bar.
- Active-low digital flame input with priority over gas status on the dashboard.
- Green, yellow and red LED status outputs.
- 2000 Hz alarm tone for a flame indication or gas reading above the upper threshold.
- 128 × 64 OLED interface using the original U8glib page-rendering flow.

## System architecture

```text
MQ-2 analog output ---------+
                            |
Flame sensor digital -------+--> Microcontroller --> SH1106 OLED
                                     |   |
                                    LEDs Buzzer
```

## Firmware operation

1. Read the MQ-2 analog input at A0 and flame input at D2.
2. Treat a LOW flame signal as detection.
3. Clear all LEDs, select the appropriate status LED, and control the buzzer.
4. Map the gas reading from 100–800 to a fill width of 0–124 pixels, constrained to those display limits.
5. Render the sampled values using U8glib's firstPage/nextPage picture loop.

### Original alert logic

| Flame detection | Raw gas reading | OLED status | LED | Buzzer |
|---|---:|---|---|---|
| No | 350 or below | SYSTEM OK | Green | Off |
| No | 351–600 | WARNING | Yellow | Off |
| No | Above 600 | EXTREME LEAK | Red | 2000 Hz, 100 ms |
| Yes | Any | !!! FIRE !!! | Red | 2000 Hz, 100 ms |

The lower and upper graph endpoints are 100 and 800. The thresholds use strict greater-than comparisons: 350 remains green, 600 remains yellow in the absence of a flame signal. Alarm iterations include a blocking 100 ms delay, followed by noTone and the OLED refresh. No separate fixed silent interval is programmed.

The dashboard labels describe firmware states, not verified gas concentrations or confirmation of a real fire.

## Hardware

See [Components.md](Components.md) and [Pin_Connections.md](Pin_Connections.md). Arduino Uno is a reference board inferred from the pin notation, not a confirmed tested board model.

## Dependencies

- Arduino IDE and appropriate board core.
- U8glib (original library, not U8g2), providing U8GLIB_SH1106_128X64 and the fonts used in the sketch.
- Standard Arduino GPIO, ADC, map, constrain and tone functions.

Exact tested board core and library versions were not supplied.

## Setup

1. With power disconnected, connect the modules and output indicators as described in the pin mapping. Check the supply, current and logic requirements of your actual modules.
2. Install U8glib using Arduino Library Manager or the original compatible library package.
3. Open [EnviroGuard.ino](Firmware/EnviroGuard/EnviroGuard.ino), select the actual board and port, compile and upload.
4. Observe the startup dashboard and idle outputs. Use simulated input readings or a controlled low-voltage bench fixture to verify the state transitions without releasing combustible gas or introducing an open flame.
5. Confirm that both threshold boundaries and the active-low flame input produce the expected display, LED and buzzer states.

## Validation

| Test | Status |
|---|---|
| Firmware compilation | Successfully completed by the developer (reported) |
| Physical hardware testing | Successfully completed by the developer (reported) |
| Independent tests, quantitative calibration or safety certification | Not documented |

## Limitations

- The original ADC readings are not calibrated gas concentrations in ppm. The graph is a relative display, despite the GAS CONCENTRATION label.
- The example baseline, graph endpoints and warning thresholds are fixed constants, not validated alarm limits.
- Sensor response depends on the module and ambient conditions; no warm-up routine, compensation, averaging, hysteresis or gas identification is implemented.
- Flame detection assumes an active-low module. No input fault detection or automatic polarity selection is provided.
- There is no fault diagnosis, latching alarm, backup power supervision, data logging or networking.
- The alarm delay and page rendering limit responsiveness. The firmware does not explicitly schedule a sampling interval or guarantee a beep cadence.
- This is a learning and demonstration project; it has no documented safety certification and is not intended for life-safety or commercial alarm use.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The supplied firmware, dashboard text, thresholds and alarm behavior are preserved without modifications.
