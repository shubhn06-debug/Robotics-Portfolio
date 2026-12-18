# Smart Room Lighting System

**Project 24 | Embedded Systems · IR detection · Automated lighting control**

Smart Room Lighting System is a standalone Arduino-based demonstration of sensor-triggered lighting control. It uses an active-low digital IR input to activate a relay command, maintains the active state while detection continues, and deactivates the command after more than ten seconds without detection. A custom SH1106 OLED provides animated status feedback.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Digital IR detection with active-low input polarity.
- Active-low relay command and an inactivity timer using `millis()`.
- Automatic inactive state after ten seconds without a sampled detection.
- Animated SMART ROOM LIGHT startup screen and progress bar.
- Idle and detected OLED screens with bulb icons and welcome text.
- Animated detection waves while the relay command is active.
- Standalone operation without a network or external application.

## Architecture

```text
Digital IR sensor (D2)
           |
           v
Arduino-compatible controller
           |
           +--> D8: active-low relay command
           |
           +--> Hardware I2C: SH1106 OLED
                Initialization / detected / idle screens
```

The source initializes the relay command HIGH and starts with the detection flag false. On each LOW sensor reading, it updates the last-detection timestamp. The first LOW reading in the idle state activates the relay command LOW and draws the detected screen. When elapsed time since the latest detection exceeds 10,000 ms, the command returns to HIGH and the idle screen is drawn.

## Control behavior

| Input/state | Firmware response |
| --- | --- |
| Startup | Relay command HIGH; startup animation and idle display |
| First detected LOW input | Store timestamp, set active flag, command relay LOW, display detected screen |
| Further detected LOW readings | Refresh timestamp; retain active state |
| Inactive input, up to 10,000 ms since latest detection | Retain current active state |
| More than 10,000 ms since latest detection | Clear active flag, command relay HIGH and display idle screen |

The original input and relay polarity are preserved. The actual lighting load's behavior depends on the compatible relay module and its physical circuit; the firmware does not sense relay contact position or actual light output.

## OLED interface

The original full-buffer SH1106 128×64 interface displays SMART ROOM LIGHT during startup. The idle screen shows ROOM EMPTY and LIGHT OFF with a crossed bulb icon. The active screen shows MOTION DETECTED, WELCOME and LIGHT ON with a bulb and rays. Animated wave circles accumulate in the buffer until the detected screen is redrawn for the next wave cycle.

These labels represent the firmware's sampled sensor and commanded relay state, not verified room occupancy or confirmed lamp operation. The wave animation includes a blocking 120 ms delay, so the actual response time is affected by display rendering and loop timing.

## Hardware and firmware

- [Original Smart_Room_Lighting.ino](Firmware/Smart_Room_Lighting/Smart_Room_Lighting.ino)
- [Component inventory](Components.md)
- [GPIO mapping](Pin_Connections.md)

An Arduino Uno-class controller is inferred from the pin assignments. The source identifies a 1.3-inch SH1106 OLED, digital IR input and active-low relay command. Exact controller, IR module, relay, load, power supply and physical wiring were not supplied.

## Dependencies

- Arduino IDE with the core matching the actual controller.
- `Wire.h` for hardware I2C.
- Compatible U8g2 library supporting the SH1106 128×64 full-buffer hardware I2C constructor and graphics functions.
- Arduino core support for digital I/O, `millis()` and delays.

The exact toolchain and U8g2 versions used during original testing were not provided.

## Setup

1. Open the Arduino sketch, install a compatible U8g2 library and select the actual controller and upload port.
2. Identify the IR sensor, OLED and relay module specifications. Verify that their input/output polarity, power and logic levels are compatible with the firmware and controller.
3. Connect the controller-side signals using [Pin_Connections.md](Pin_Connections.md).
4. For demonstration, use a suitable low-voltage bench indicator or unloaded relay rather than a mains lighting circuit. Verify the module's behavior and safe power-up state before connecting any load.
5. Compile and upload. Observe the startup animation and idle screen.
6. Place a demonstration target within the IR sensor's intended detection area. Confirm that the active-low detection changes the commanded output and OLED screen.
7. Remove the target and observe that the inactive command returns after the programmed interval without new LOW readings.

## Limitations and intended use

- A single digital IR sensor does not establish actual room occupancy, identify people or detect every stationary or moving occupant. The installation and target characteristics influence detection.
- Active-low input and relay behavior are assumptions encoded in the original firmware; module polarity and actual output must be checked.
- The 10-second delay runs from the last sampled LOW input, not a measured room departure event. A continuously LOW input extends the active state indefinitely.
- Wave animation delays and OLED rendering limit sensor polling and can affect detection and switch-off timing.
- No lighting feedback, relay feedback, sensor fault detection, manual override, ambient-light sensing or persistent logging is implemented.
- No Wi-Fi, remote dashboard or energy-consumption measurement is included; potential energy savings were not quantified.
- No independent electrical inspection or physical retest was performed for publication. This is a low-voltage educational prototype, not a certified mains controller or dependable occupancy detection system. No mains wiring instructions are provided.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static source review | Detection polarity, relay writes, timeout and OLED routines retained |
| Credential review | No network or access credentials in the source |

## Skills demonstrated

Embedded C/C++, digital IR sensing, active-low GPIO control, timer-based state logic, relay interfacing, I2C full-buffer OLED graphics, interface animation and basic automation prototyping.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The original IR input logic, relay state machine, inactivity timing and visual interface have been retained without intentional source changes.
