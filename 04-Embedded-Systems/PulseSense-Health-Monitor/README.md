# PulseSense Health Monitor

**Project 21 | Embedded Systems · Pulse sensor · OLED visualization**

PulseSense Health Monitor is an Arduino Uno-oriented educational biometric sensing prototype. It uses an analog pulse sensor and the PulseSensorPlayground library to estimate beats per minute (BPM), then presents the estimated value through an SH1106 OLED, LED indicators and brief buzzer tones.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

**Intended use:** Educational demonstration of sensor integration and embedded visualization only. It is not a diagnostic, clinical, emergency-alert or medically validated monitoring device. Its programmed status text and LEDs must not be used to interpret a person's health.

## Features

- Analog pulse sensor input with a configured detection threshold of 520.
- Library-based beat detection and BPM estimation.
- OLED interface with a large BPM readout, animated heartbeat icon, decorative waveform and animated signal bars.
- Three LED status outputs with heartbeat-triggered buzzer feedback.
- HEALTH SCAN startup screen, sequential LED animation and startup tones.
- Serial output of the latest BPM estimate on detected beats.
- Standalone operation without networking or cloud storage.

## Architecture

```text
Analog pulse sensor (A0)
             |
             v
Arduino Uno-oriented controller
             |
             v
PulseSensorPlayground beat detection and BPM estimate
             |
             +--> SH1106 OLED (I2C): numeric value + animations
             +--> Buzzer (D3): brief feedback tone
             +--> LEDs (D4, D5, D6): programmed status
             +--> Serial Monitor (115200 baud)
```

The source calls `sawStartOfBeat()` and, on a detected beat, obtains the estimate using `getBeatsPerMinute()`. The original library performs the estimation; the firmware does not implement a separate heart-rate calculation or calculate an ECG.

## Programmed indicators

| Latest BPM estimate on a detected beat | LED | Feedback frequency | Tone duration |
| --- | --- | ---: | ---: |
| Below 60 | Yellow | 1,200 Hz | 80 ms |
| 60–100 inclusive | Green | 1,800 Hz | 40 ms |
| Above 100 | Red | 2,500 Hz | 60 ms |

These are firmware demonstration conditions, not clinical thresholds or advice. The OLED's status logic differs from the LED logic: it displays LOW, NORMAL or HIGH only when the stored estimate is strictly above 45 and below 160. Otherwise it displays PLACE FINGER... regardless of actual finger contact. The firmware does not independently detect finger presence.

## OLED interface and startup

- Page-buffered 128×64 SH1106 graphics.
- The HEALTH SCAN startup screen is drawn twice.
- The original LED sequence is red, yellow, then green, each with a 120 ms delay.
- Startup tones are 1,200 Hz (100 ms), 1,800 Hz (100 ms) and 2,400 Hz (150 ms) with the original delays.
- The enlarged heart icon is triggered on a detected beat and returns to its smaller state after the elapsed time exceeds 120 ms.
- The function called `drawECG()` draws a procedural line graphic from a frame counter. It does not use a measured waveform from the pulse sensor and is not an actual ECG or a live plot of the sensor signal. The signal bars are also decorative.
- The main loop includes a 20 ms delay plus rendering and processing.

## Hardware and firmware

- [Original PulseSense_Health_Monitor.ino](Firmware/PulseSense_Health_Monitor/PulseSense_Health_Monitor.ino)
- [Component inventory](Components.md)
- [GPIO mapping](Pin_Connections.md)

The source describes an Arduino Uno and explicitly selects a 128×64 SH1106 driver. The exact pulse sensor breakout, OLED physical size, LED specifications, buzzer model and tested wiring details were not supplied.

## Dependencies

- Arduino IDE and a compatible Arduino Uno board package.
- Arduino core (`Arduino.h`).
- `Wire.h` for hardware I2C.
- Compatible U8g2 library providing the SH1106 page-buffered hardware I2C class and drawing tools.
- Compatible PulseSensorPlayground library for analog pulse acquisition, beat-event detection and BPM estimation.

Exact board-core and library versions and any timer configuration used during original testing were not supplied.

## Setup

1. Open the Arduino sketch in Arduino IDE and install compatible U8g2 and PulseSensorPlayground libraries.
2. Select the actual Arduino Uno or verified compatible controller and its upload port.
3. Check the pulse sensor, OLED, LED, buzzer and power-interface requirements. Connect the signals as shown in [Pin_Connections.md](Pin_Connections.md).
4. Use a safe low-voltage educational bench setup with suitable components. Follow the actual pulse sensor manufacturer's contact, electrical and operation instructions.
5. Compile and upload the original sketch.
6. Observe the startup screen, LED sequence and sound feedback. Open Serial Monitor at 115200 baud.
7. Demonstrate the sensor response according to its manufacturer instructions. Observe BPM estimates and firmware indicators only as educational output; do not rely on them for medical or emergency decisions.

## Limitations

- No independent medical accuracy validation, reference-device comparison or clinical testing is supplied. A successful electronics demonstration does not establish medical reliability.
- The displayed waveform is decorative and does not measure the heart's electrical activity, nor does it plot sampled pulse-sensor values.
- The BPM value and LEDs update only after a detected beat and can remain stale when beats stop being detected. There is no elapsed-time validity reset or independent signal-quality/finger-contact detection.
- The OLED's PLACE FINGER... message is a range-based UI branch, not a verified reading-quality indicator.
- The original code does not check the result of the sensor initialization call. Sampling and audio behavior depend on compatible library/core versions and timer resources.
- Neither measured waveforms nor BPM history are stored, and there is no wireless data transfer.
- No independent electrical inspection, calibration, firmware compilation or physical hardware retest was performed for publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static review | Original beat handling, LED thresholds, tones and UI retained |
| Credential review | No network or access credentials present |
| Medical accuracy validation | Not performed or claimed |

## Skills demonstrated

Embedded C/C++, analog sensor integration, library-based event detection, I2C OLED graphics, page-buffered rendering, digital GPIO control, tone generation and event-driven visual/audio feedback.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The supplied firmware's original pulse detection, BPM library calls, UI, animations, thresholds and sounds remain intact without intentional source changes.
