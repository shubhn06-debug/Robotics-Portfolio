# ESP32 Tone Studio

**Project 09 | IoT · Embedded audio · Local web dashboard**

A standalone ESP32-based melody player and interactive musical-note instrument. A browser dashboard controls a passive buzzer over the ESP32's own Wi-Fi access point without an external router or internet connection.

**Developer:** Shubh Nair  
**Validation:** Firmware compilation and physical hardware testing successfully completed by the developer (reported by the developer).

## Features

- Four original supplied melody sequences: Happy Birthday, Saat Soor (ascending and descending Sargam), Jana Gana Mana (opening passage) and Super Mario Theme (intro).
- Eight-button manual Swar Pad, Sa through upper Sa.
- Playback speed from 0.5× to 2.0×, with 0.1× slider increments.
- Non-blocking melody sequencer, stop and track switching.
- Mobile-friendly embedded HTML/CSS/JavaScript interface with animated equalizer and playback status.
- Standalone Wi-Fi AP, HTTP control and no external web assets.

## System architecture

```text
Phone / laptop browser
        |
        | Wi-Fi: ESP32_Music_Hub
        | Local HTTP requests
        v
ESP32 SoftAP + WebServer (port 80)
        |
        v
Melody / tempo / manual-note controller
        |
        | tone(), noTone() on GPIO 25
        v
Passive buzzer
```

The dashboard is stored in program memory and served directly by the ESP32. The main loop calls both `server.handleClient()` and `updatePlayer()`. Frequency and duration arrays define each melody. The scheduler uses elapsed time from `millis()` rather than a blocking delay during playback. A note sounds for 85% of its tempo-scaled step duration; a rest silences the buzzer. The step duration has a 40 ms minimum.

## Hardware

See [Components](Components.md) and [GPIO mapping](Pin_Connections.md). The supplied sketch targets an ESP32 board exposing output-capable GPIO 25; a conventional ESP32 DevKit is a reasonable inferred board, but the exact tested model has not been supplied.

## Firmware and dependencies

- [ESP32_Tone_Studio.ino](Firmware/ESP32_Tone_Studio/ESP32_Tone_Studio.ino)
- Arduino IDE with a compatible Arduino-ESP32 board package.
- `WiFi.h` and `WebServer.h` from that package.
- A core supporting the sketch's `tone()`, `noTone()` and `PROGMEM` usage.
- A modern web browser on a Wi-Fi-capable phone or computer.

No additional third-party library or separate frontend build is specified in the sketch. Exact toolchain and board-package versions used by the developer were not provided.

## Setup

1. Open the enclosed Arduino sketch in Arduino IDE.
2. Select the actual compatible ESP32 board and its USB serial port.
3. Replace `YOUR_AP_PASSWORD` in `AP_PASS` with a unique private AP password (8–63 characters). Do not commit your private password.
4. Connect a suitable passive buzzer to GPIO 25 and GND, using the wiring guidance and checking the component's electrical requirements.
5. Compile and upload the sketch.
6. Open Serial Monitor at 115200 baud. Note the IP address printed after the AP starts.
7. Join the Wi-Fi network `ESP32_Music_Hub` using the password chosen in step 3. A no-internet notification is expected.
8. Open the printed HTTP address in the browser (commonly `http://192.168.4.1` when using the default AP configuration).
9. Choose a melody, adjust the tempo, use STOP or tap a manual Swar Pad button.

## Local HTTP API

All routes use the original HTTP GET-based interface.

| Route | Example / purpose | Response |
| --- | --- | --- |
| `/` | Serve the dashboard | HTML |
| `/play?song=...` | `bday`, `sargam`, `anthem`, `mario` | Playback status |
| `/tempo?val=...` | Set speed within 0.5–2.0 | Current multiplier |
| `/note?f=...` | Stop melody and play a frequency strictly between 50 and 5000 Hz for 280 ms | IDLE |
| `/stop` | Stop playback | IDLE |
| `/status` | Read current playback status | Status text |

## Limitations

- Monophonic buzzer audio; no sampled audio, polyphony, speaker-volume control or recording.
- The supplied melodies are simplified frequency sequences, not full studio recordings or a formally validated musical transcription. The Sargam is implemented using fixed note frequencies.
- Manual pad notes interrupt the active melody and play for a fixed 280 ms. They do not follow the melody tempo.
- Manual status is displayed optimistically by the browser; the next one-second status poll may reset it to IDLE. The equalizer is a decorative playback animation, not a measured spectrum.
- Tempo changes apply when the next note is scheduled, rather than rescaling the current note mid-playback. A refreshed dashboard starts with the default slider display, not a read-back of the current tempo.
- The AP uses local HTTP without separate application authentication. Devices connected to the AP share one global player state; do not expose it to an untrusted network.
- API input validation and browser network-error feedback are limited in the original implementation.
- No independent electrical inspection, separate firmware compilation or physical retest was performed for portfolio publication.

## Testing

| Check | Result |
| --- | --- |
| Firmware compilation | Successful — developer confirmed |
| Hardware testing | Successful — developer confirmed |
| Melody array lengths | Matched for all four melodies (static check) |
| Embedded JavaScript and inline handlers | Syntax check passed |
| Credential review | Original password replaced with a configurable placeholder |

## Skills demonstrated

Embedded C/C++, microcontroller tone generation, non-blocking scheduling, Wi-Fi SoftAP, local HTTP APIs, responsive HTML/CSS/JavaScript and hardware/software integration.

## Version history

See [CHANGELOG.md](CHANGELOG.md). Original firmware, interface, melody data and logic are retained; only the AP password is replaced for publication.

## Attribution

Melody sequences and firmware were supplied by the developer, who confirmed permission to publish them. Third-party melody and game names identify their respective works; no affiliation or endorsement is implied.
