# TiltSense LED

**Project 20 | Embedded Systems · MPU6050 · Directional motion indication**

TiltSense LED is a standalone Arduino-based motion visualization prototype that progressively illuminates two groups of five LEDs according to the sign and magnitude of the MPU6050 Y-axis acceleration. The project demonstrates sensor integration, I2C acquisition and threshold-driven digital outputs using a compact embedded program.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- MPU6050 motion sensor acquisition with the Adafruit driver and Unified Sensor interface.
- Separate banks of five LEDs for positive and negative Y-axis acceleration.
- Progressive cumulative illumination at five thresholds in each direction.
- Neutral deadzone between -1.0 and +1.0 m/s², inclusive.
- Configured ±2g accelerometer range and 21 Hz sensor filter bandwidth.
- Automatic LED refresh with a 20 ms delay per loop.
- Standalone operation without a display dashboard or wireless connection.

## Architecture

```text
MPU6050 -- hardware I2C --> Arduino-compatible controller
                                  |
                                  +--> D6, D5, D4, D3, D2 (left bank)
                                  +--> D7, D8, D9, D10, D11 (right bank)
```

The firmware requests accelerometer, gyroscope and temperature events, but uses only the accelerometer Y component (`a.acceleration.y`) for the LED decisions. Adafruit's sensor example reports acceleration in m/s²; see the [MPU6050 Arduino guide](https://learn.adafruit.com/mpu6050-6-dof-accelerometer-and-gyro/arduino).

The code clears all ten LEDs on each loop before evaluating the thresholds. Each condition is independent, allowing several LEDs on the active side to illuminate simultaneously.

## Activation thresholds

| Level | Right activation (Y > value) | Right pin | Left activation (Y < value) | Left pin |
| --- | ---: | --- | ---: | --- |
| 1 | 1.0 | D7 | -1.0 | D6 |
| 2 | 3.0 | D8 | -3.0 | D5 |
| 3 | 5.0 | D9 | -5.0 | D4 |
| 4 | 7.0 | D10 | -7.0 | D3 |
| 5 | 9.0 | D11 | -9.0 | D2 |

All comparison boundaries are strict. For example, a Y reading of +5.0 activates the first two right-bank LEDs, not the third; -5.0 activates the first two left-bank LEDs. The direction labels follow the original code and depend on the sensor's mounted orientation.

## Hardware and firmware

- [Original TiltSense_LED.ino](Firmware/TiltSense_LED/TiltSense_LED.ino)
- [Component inventory](Components.md)
- [GPIO mapping and layout](Pin_Connections.md)

An Arduino Uno-class board is inferred from the signal assignments. Exact controller, MPU6050 breakout, LED types, resistor values and hardware orientation were not supplied.

## Dependencies

- Arduino IDE with a board package supporting the actual controller.
- Adafruit MPU6050 library (`Adafruit_MPU6050.h`).
- Adafruit Unified Sensor (`Adafruit_Sensor.h`).
- Required transitive dependencies of the compatible library versions, as resolved by Arduino Library Manager (including Adafruit BusIO where required).
- `Wire.h` for hardware I2C.

The developer's exact board core and library versions were not supplied. Refer to the linked Adafruit Arduino guide for applicable library installation instructions.

## Setup

1. Open the Arduino sketch and select the actual development board and serial/upload port.
2. Install the compatible Adafruit MPU6050 library and its dependencies.
3. Verify the sensor breakout's power and I2C requirements, board pinout, LED polarity and resistor requirements.
4. Connect the MPU6050 and ten LEDs using [Pin_Connections.md](Pin_Connections.md). Arrange the left bank from D6 outward to D2 and the right bank from D7 outward to D11; ensure each LED has suitable current limiting.
5. Compile and upload the sketch.
6. Start with the sensor positioned so its Y-axis gravity component is near zero. Slowly tilt in each direction and observe the cumulative illumination.
7. Check orientation if the observed direction differs from the physical left/right labels.

The source initializes serial at 115200 baud but does not print telemetry or a sensor-init error. If initialization fails, the original firmware enters a yielding infinite loop before configuring the LED outputs.

## Limitations

- This is a Y-axis acceleration indicator, not a numerical tilt-angle calculation or fused inertial attitude estimator. Gravity and dynamic acceleration both affect the output.
- Left/right interpretation depends on mounting orientation, axis convention and the motion being measured.
- No gyroscope fusion, calibration routine, hysteresis, software averaging beyond the configured sensor filter, or fault-recovery logic is implemented.
- The LED levels are thresholds in acceleration units, not equally spaced tilt angles in degrees.
- Loop timing includes I2C reads and digital writes in addition to the 20 ms delay; exact update rate is not guaranteed.
- Sensor and GPIO electrical/power requirements, component models, and physical assembly were not independently inspected.
- No independent firmware compilation, hardware testing or accelerometer calibration was repeated for portfolio publication. The project is an educational indicator, not a safety-rated leveling system.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static source review | Symmetric directional thresholds and five-output order per side checked |
| Credential review | No network or access credentials in the source |

## Skills demonstrated

Embedded C/C++, IMU interfacing, hardware I2C, accelerometer event acquisition, threshold-based control, array-based GPIO assignment and physical motion visualization.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original MPU6050 configuration, acceleration thresholds, activation order and timing are retained without intentional modifications.
