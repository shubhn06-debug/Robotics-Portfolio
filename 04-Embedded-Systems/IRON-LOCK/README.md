# IRON LOCK

**Project 15 | Embedded Systems · Keypad authentication · OLED user interface**

IRON LOCK is an educational electronic access-control prototype combining a 4×4 matrix keypad, SH1106 OLED display, relay command output and buzzer feedback. It demonstrates a local password-entry workflow and animated access-status screens.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Four-character masked keypad password input.
- Keypad entry, clear and submit controls.
- Animated boot screen with a loading indicator and sound.
- Cyber-style OLED interface, lock icons, grid and border accents.
- Access-granted scan, pulse and welcome animations.
- Access-denied animation and sound.
- Wrong-attempt counter and temporary lockdown after three unsuccessful submissions.
- Ten-step lockdown countdown and audible warnings.
- Active-low relay control with automatic return to the inactive command after the successful-access sequence.
- Standalone operation without networking.

## Hardware architecture

```text
4x4 Keypad
    |
    v
Arduino-compatible controller
    |
    +--> SH1106 OLED (I2C) : Masked input / status animations
    +--> Buzzer (D11)     : Audio feedback
    +--> Relay (D10)      : Access-control command
```

See [Components.md](Components.md) and [Pin_Connections.md](Pin_Connections.md) for the source-confirmed signal assignments and hardware assumptions.

## Access workflow

| Key / condition | Action |
| --- | --- |
| 0–9 or A–D | Store a character if the input has fewer than four characters |
| * | Clear the buffered input |
| # | Submit the entered password for comparison |
| Correct password | Activate the relay command LOW, play the success animations, then return HIGH |
| Incorrect password | Increment the attempt counter and display access denied |
| Third unsuccessful submission | Run the ten-step lockdown animation before returning to ready mode |

The firmware initializes the relay command HIGH. The active-low output is assumed to correspond to an appropriate relay module; the actual physical lock state depends on the module and its wiring. The success function holds LOW throughout its animations and the final 2,500 ms welcome pause, not just during the welcome pause. The lockdown uses ten 1,000 ms delays plus OLED drawing overhead.

## Firmware and dependencies

- [IRON_LOCK.ino](Firmware/IRON_LOCK/IRON_LOCK.ino)
- Arduino IDE with the board package matching the actual controller.
- `Wire.h` for hardware I2C.
- U8g2 library for the SH1106 128×64 page-buffered graphics interface.
- Keypad library for matrix-keypad scanning.
- Core support for GPIO, `tone()`, delays, `millis()` and Arduino strings.

An Arduino Uno-class controller is inferred from the supplied pins. Exact controller, relay/lock model, module wiring and IDE/library versions used during the original tests were not supplied.

## Setup

1. Open the Arduino sketch and install compatible U8g2 and Keypad libraries.
2. Select the actual controller and upload/serial port.
3. Replace the published `SET_PIN` placeholder in the password variable with exactly four privately chosen keypad characters (digits 0–9 or letters A–D). The placeholder cannot be entered using the original four-character input, so configuring it locally is required before successful access can be demonstrated. Never commit a real access code.
4. Check the keypad connector order, OLED interface and buzzer requirements. Wire the source-defined signals with reference to [Pin_Connections.md](Pin_Connections.md).
5. Begin testing on a bench with an indicator or unloaded, compatible relay rather than a live door or occupied-space lock. Check active polarity and safe power behavior using the actual hardware documentation.
6. Compile and upload; observe the boot animation and ready screen.
7. Enter the configured password and press # to observe the intended success sequence, then verify the relay command returns to HIGH.
8. Verify clearing and denied-entry feedback, and observe the temporary lockdown using a controlled demonstration setup.

## Limitations and intended use

- An educational access-control demonstration, not a certified security, emergency egress or life-safety product. Do not rely on it to secure or control access to occupied spaces.
- The password is a plaintext firmware variable; there is no credential storage protection, enrollment interface or persistent event log.
- Attempt tracking is stored in volatile memory and the lockout policy is temporary. It is not a security assurance.
- Several animations and feedback routines use blocking delays; keypad scanning stops while these sequences are executing.
- Timing includes OLED rendering and tones, so the unlock and lockdown intervals are not exact calibrated durations.
- The firmware commands a relay output but does not sense contact position or verify that a physical lock has engaged. The safe power-loss behavior depends on the hardware design and has not been independently established.
- No electrical inspection, independent firmware compilation or repeat physical testing was performed for portfolio publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Credential review | Original PIN replaced by SET_PIN placeholder |
| Static source review | Original keypad, OLED, relay and lockdown routines retained |

## Skills demonstrated

Embedded C/C++, matrix-keypad interfacing, local authentication workflow, I2C OLED graphics, page-buffered rendering, GPIO relay control, animation, audio feedback and embedded user interaction.

## Version history

See [CHANGELOG.md](CHANGELOG.md). Only the original password value was replaced for publication; the original source logic and screen design remain intact.
