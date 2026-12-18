# ForceSense LED

**Project 17 | Embedded Systems · Analog sensing · PWM control**

ForceSense LED is a compact Arduino demonstration that translates a force-sensitive resistor (FSR) analog reading into LED brightness. The prototype illustrates a direct connection between physical interaction, analog acquisition, numeric range mapping, PWM output and serial diagnostic feedback.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Read an FSR voltage-divider signal on analog input A0.
- Map a raw ADC value from 0–1023 to an integer PWM value from 0–255.
- Constrain the brightness command before writing it to D9.
- Display raw sensor and brightness values on Serial Monitor at 9600 baud.
- Update automatically with a 20 ms delay each loop.
- Standalone operation using Arduino core functions; no network or external application.

## Architecture

```text
FSR + voltage divider
        |
        | Analog voltage (A0)
        v
Arduino-compatible controller
        |
        +--> map() and constrain() --> PWM D9 --> LED
        |
        +--> Serial Monitor (9600 baud)
```

The input is an analog voltage determined by the sensor and divider circuit. With the intended divider orientation, increased sensor pressure raises the input reading and increases the PWM brightness command. Actual brightness and the relationship between applied force and voltage depend on the divider, LED, sensor and board.

## Mapping

The supplied firmware executes:

```cpp
fsrValue = analogRead(fsrPin);
brightness = map(fsrValue, 0, 1023, 0, 255);
brightness = constrain(brightness, 0, 255);
analogWrite(ledPin, brightness);
```

Example ideal integer mapping results:

| Raw analog value | PWM command |
| ---: | ---: |
| 0 | 0 |
| 256 | 63 |
| 512 | 127 |
| 768 | 191 |
| 1023 | 255 |

These are calculated examples of the code's integer mapping, not measurements from a physical sensor. Raw values labeled Force in serial output are ADC readings and have not been calibrated to Newtons. The firmware performs a linear numerical mapping, not a linear force-to-light or human-perceived-brightness calibration.

## Hardware and firmware

- [Original Arduino sketch](Firmware/ForceSense_LED/ForceSense_LED.ino)
- [Component inventory](Components.md)
- [Pin mapping and proposed wiring](Pin_Connections.md)

The code assumes an ADC range of 0–1023 and an analogWrite command range of 0–255 with PWM on D9. An Arduino Uno-class board is inferred; the actual board, FSR model and resistor values used during the original test were not supplied.

## Dependencies

- Arduino IDE and the board package appropriate to the actual compatible controller.
- Arduino core providing `analogRead()`, `analogWrite()`, `map()`, `constrain()`, `delay()` and Serial.
- Serial Monitor or a compatible serial viewer for diagnostics.

No additional third-party library is required by the provided sketch. Exact board-package and toolchain versions used in the developer's original test were not supplied.

## Setup

1. Open the Arduino sketch in Arduino IDE and select the actual controller and serial port.
2. Check the FSR, resistor, LED and controller specifications, and assemble the compatible voltage-divider and LED circuit described in [Pin_Connections.md](Pin_Connections.md).
3. Ensure the FSR divider output is within the ADC input's allowed voltage range and that the LED has a suitable current-limiting resistor.
4. Compile and upload the program.
5. Open Serial Monitor at 9600 baud. The initial message is Force Sensor LED Project.
6. Apply gentle force within the sensor's intended operating range and observe the raw sensor value, brightness command and LED response.

## Limitations

- The sensor is not calibrated for force units; the output is a raw ADC reading rather than a force in Newtons.
- ADC range and PWM support are board-dependent. The original ranges and pin assignments are retained.
- The circuit orientation determines whether more pressure produces a larger or smaller ADC reading.
- No smoothing, calibration routine, deadband, sample averaging or sensor-fault detection is included.
- Physical brightness may not be proportional to the PWM command or perceived linearly.
- The loop delay is 20 ms plus ADC, serial and execution overhead; exact sampling frequency is not guaranteed.
- No persistent data logging, graphical interface or networking.
- No independent electrical inspection, force calibration, firmware compilation or physical retest was performed for portfolio publication.

## Verification

| Check | Result |
| --- | --- |
| Firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static range mapping review | Example input/output values checked |
| Credential review | No network or access credentials present |

## Skills demonstrated

Embedded C/C++, analog sensor interfacing, voltage dividers, ADC acquisition, integer range mapping, PWM output and serial diagnostics.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The supplied sensing logic, PWM output, GPIO assignments, serial messages and delay remain intact.
