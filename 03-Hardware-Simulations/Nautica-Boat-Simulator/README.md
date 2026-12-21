# NAUTICA — Crystal Coast: Final Edition

An original browser-based, open-world boat simulator by Shubh Nair. Explore river channels, tropical lagoons, harbors and open ocean using a keyboard or an ESP32-C3 dual-joystick hardware controller.

## Project files

| File | Purpose |
| --- | --- |
| [Nautica_Crystal_Coast_Final.html](Nautica_Crystal_Coast_Final.html) | Complete standalone 3D game, including graphics engine, world, textures, controls and sound assets |
| [boat_controller.ino](boat_controller/boat_controller.ino) | Original Arduino firmware (unchanged hardware logic) |

## Final edition

- 33 locations to discover, with river-to-ocean exploration, detailed coastlines, navigational chart and routes.
- Crystal-clear water effects, reflections, wave animation, wakes, day/night and weather options.
- Chase and helm views, detailed boat cockpit, responsive instrumentation, lights and horn.
- Engine, water, wind and environmental sound effects.
- Fixed 60 Hz simulation step, smoothed rendering and Adaptive FPS option; High, Ultra and Balanced quality presets.
- Keyboard controls and USB Web Serial input; controller axis inversion is available in the game.

## Play on a PC

1. Download the actual HTML file (use GitHub's download/raw-file control, or download the repository ZIP and extract it).
2. Open the HTML file in Chrome or Microsoft Edge on a desktop/laptop with hardware-accelerated WebGL.
3. Enable audio with the in-game audio button. No Unreal Engine, Visual Studio, separate server or CDN download is required for keyboard play.
4. Start at High with Adaptive FPS enabled. If performance is limited, select Balanced. Ultra is intended for faster hardware; actual frame rates depend on the machine, browser, drivers and resolution.

| Key | Action |
| --- | --- |
| W / S | Forward / reverse throttle |
| A / D | Left / right steering |
| C | Camera |
| M | Audio |
| L | Lights |
| N | Cycle time of day |
| R | Cycle weather |
| G | Navigation chart |
| H | Horn |
| F2 | Show / hide instruments |
| Fullscreen button / Esc | Enter / exit browser fullscreen |

## Hardware controller

### Components

- ESP32-C3 Super Mini
- Two analog joystick modules
- USB data cable
- Jumper wires
- Optional joystick SW push button

### Wiring

Power the joystick modules at **3.3 V**, not 5 V, and connect all grounds together. Ensure the joystick signal voltages stay within the ESP32-C3 input range.

| Joystick connection | ESP32-C3 |
| --- | --- |
| Joystick 1 VRy (throttle) | GPIO 0 |
| Joystick 2 VRx (steering) | GPIO 1 |
| Optional SW (active LOW) | GPIO 2 |
| Both VCC | 3.3 V |
| Both GND | GND |

GPIO 2 is a boot-strapping pin on the ESP32-C3; leave the camera button released during reset/boot.

### Arduino IDE

1. Install the Espressif ESP32 Arduino board package.
2. Open `boat_controller/boat_controller.ino`.
3. Select the matching ESP32-C3 board (e.g. ESP32C3 Dev Module for a compatible Super Mini), its USB port, and **USB CDC On Boot: Enabled**.
4. Upload the sketch. Leave both sticks centered during boot for the initial center calibration.
5. Close Arduino Serial Monitor and any other program using the USB serial port.
6. Open the simulator in Chrome or Edge, click **Connect Controller**, and select the ESP32-C3 serial port. If serial is unavailable, continue with keyboard controls.

### Serial protocol

- Baud rate: 115200
- Target packet frequency: 50 Hz
- 12-bit ADC, 150-count deadzone, center calibration, smoothing factor 0.22
- Throttle and steering range: -1.00 to +1.00; button state: 0 or 1
- Newline-delimited tagged packets, for example:

```text
T:0.50,S:-0.25,B:0
```

The browser reads these packets for proportional throttle/steering and optional camera switching. Firmware is the original user-provided sketch.

## Validation and limitations

The final HTML was checked in a browser for rendering, navigation routes, keyboard control, audio asset decoding and serial packet parsing. Physical ESP32-C3 operation, firmware compilation for every board-package version and FPS on the target laptop have not been independently verified. Audio requires a browser user gesture; Web Serial availability depends on browser/platform support and port permissions. This is an interactive simulation, not a certified maritime training system.

## Asset credits

- Embedded Three.js library: Three.js Authors, MIT license (included in the HTML).
- Photographic skies: Poly Haven CC0 HDRIs — *Kloofendal 48d Partly Cloudy* and *Table Mountain 1* (Greg Zaal); *Belfast Sunset* (Greg Zaal / Dimitrios Savva). See [Poly Haven's license](https://polyhaven.com/license).
- Other game visual and sound assets are embedded in the HTML. Third-party asset terms remain applicable.

