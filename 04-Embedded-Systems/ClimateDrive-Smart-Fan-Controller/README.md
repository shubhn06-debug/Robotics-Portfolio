# ClimateDrive Smart Fan Controller

**Project 28 | Embedded Systems | Environmental sensing and PWM motor control**

ClimateDrive is a temperature-responsive fan controller using a DHT22 sensor, a PWM-compatible motor driver and an SSD1306 OLED dashboard. It demonstrates open-loop motor control and local visualization of environmental readings.

## Features

- DHT22 temperature and relative humidity measurements.
- Automatic fan activation above 25°C and temperature-dependent PWM.
- Fixed motor direction through two driver inputs.
- 128 × 64 OLED with inverted icon sidebar, animated fan glyph and PWM progress bar.
- Invalid sensor reading detection and U8g2 page-buffered rendering.

## Architecture

```text
DHT22 --> Microcontroller --> SSD1306 OLED
                  |
           ENA / IN1 / IN2
                  |
             Motor driver --> DC fan
```

## Firmware operation

1. Initialize the motor control pins, DHT22 and OLED.
2. Read humidity and temperature. Return immediately when either is NaN, leaving previous outputs unchanged.
3. Set the PWM command to zero at or below 25°C. Above 25°C, map temperature from 25–40°C to PWM 80–255, then constrain to 0–255.
4. Set IN1 HIGH, IN2 LOW, and write PWM to ENA.
5. Advance the fan animation frame when the command is nonzero. Draw temperature to one decimal place, integer humidity, a fan glyph and a progress bar mapped from PWM 0–255 to 0–78 pixels.
6. Repeat without an explicit loop delay.

### Temperature-to-PWM mapping

| Temperature | PWM command | Approximate duty cycle (8-bit) |
|---|---:|---:|
| At or below 25°C | 0 | 0% |
| Above 25°C but below 26°C | 80 | 31.4% |
| 26°C | 91 | 35.7% |
| 30°C | 138 | 54.1% |
| 35°C | 196 | 76.9% |
| 40°C or higher | 255 | 100% |

The original Arduino map function converts temperature to an integer. The initial threshold comparison uses the floating-point temperature. PWM is a motor command, not a measurement of RPM or airflow. The animation alternates glyphs once per successful loop when active; it does not track RPM.

## Hardware and dependencies

See [component inventory](Components.md) and [GPIO mapping](Pin_Connections.md). Arduino Uno and an ENA/IN1/IN2-compatible L298N module are suggested reference hardware inferred from the source, rather than confirmed tested models.

- Arduino IDE and compatible board core.
- U8g2 for the SSD1306 dashboard.
- DHT sensor library providing DHT.h; Adafruit Unified Sensor if required by the chosen implementation.
- Arduino core and Wire hardware I2C library.

Exact tested library and board-core versions were not specified.

## Setup

1. With power disconnected, wire the DHT22, OLED and motor driver according to the pin mapping. Select a supply and driver appropriate for the actual motor and board.
2. Install the required libraries and select the correct board and port in Arduino IDE.
3. Open [ClimateDrive.ino](Firmware/ClimateDrive/ClimateDrive.ino), compile and upload.
4. Check that temperature and humidity appear on the CLIMATE dashboard.
5. Observe the command at or below 25°C and above the threshold using normal ambient changes or simulated sensor inputs on a controlled bench. Verify the progress bar responds to the PWM command.
6. If measurements are absent, check sensor configuration, signal wiring and module power.

## Validation

| Check | Status |
|---|---|
| Firmware compilation | Successfully completed by the developer (reported) |
| Physical hardware testing | Successfully completed by the developer (reported) |
| Independent validation / temperature accuracy and RPM measurements | Not documented |

## Limitations

- Humidity is displayed but does not affect the motor command.
- No hysteresis around 25°C; readings near the threshold may cause switching.
- Invalid readings leave the previous fan command and dashboard unchanged. No sensor-failure timeout or fallback exists.
- Integer mapping limits PWM resolution and introduces a jump to at least PWM 80 when the temperature rises above 25°C.
- No explicit sampling delay is present; actual updates depend on the library, sensor and display overhead.
- Fan glyph animation is loop-based, not proportional to measured fan speed.
- No tachometer, PID feedback, motor fault detection or independent temperature protection is implemented.
- Intended as an educational open-loop control prototype; no protective-system validation is documented.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The supplied firmware and dashboard are preserved without functional changes.
