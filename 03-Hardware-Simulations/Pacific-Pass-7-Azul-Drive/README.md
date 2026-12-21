# Pacific Pass 7 — Azul Drive

Explore Port Azul on foot, ride the R9 along the coast, drive through downtown or take off in a jet or helicopter. The game runs from a single HTML file with the 3D models, textures, sound and game code bundled inside.

## Play on a PC

1. Open [Pacific_Pass_7_Azul_Drive.html](Pacific_Pass_7_Azul_Drive.html) on GitHub and select **Download raw file**. GitHub may skip the preview because of the file size.
2. Open the downloaded file in desktop Chrome with hardware acceleration enabled.
3. Choose a starting location or vehicle. Once the city loads, click the yellow start button below the choices.
4. Select **Fullscreen** to hide the browser interface. Press **Esc** to leave fullscreen.

## Controls

| Input | Action |
| --- | --- |
| W A S D or arrow keys | Move or drive. Hold S to brake, then reverse. |
| Mouse drag / V | Look around / switch camera |
| F | Enter or exit a stationary vehicle |
| Shift / Space | Boost or sprint / drift or jump |
| Tab / M | Open the map / toggle the mission |
| T / B / G | Change time of day / toggle rain / cycle graphics quality |
| P | Pause, view controls or connect a controller |

## Optional controls

Play with a keyboard and mouse or a compatible gamepad. For a USB serial joystick, press **P**, select **Connect USB** and choose the serial port in a browser that supports Web Serial.

The game reads one `steer,throttle` pair per line at **115200 baud**. Both values range from `-100` to `100`. Send `0,0` for neutral. The game stops using the serial input after 300 ms without a valid pair.

This release contains the browser game. Custom controller firmware and physical hardware testing are pending.

Model and material credits are available in the pause menu. Bundled library and font notices are included in the HTML file.
