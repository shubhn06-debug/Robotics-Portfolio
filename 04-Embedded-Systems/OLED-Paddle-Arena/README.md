# OLED Paddle Arena

**Project 22 | Embedded Systems · Arduino · Joystick arcade game**

OLED Paddle Arena is the developer's standalone Arduino Uno paddle-and-ball game. It uses a physical analog joystick, a monochrome SH1106 OLED and a buzzer to create a single-player arcade experience against a rule-based computer opponent. The supplied sketch and its original in-game title, graphics and sounds are retained.

**Developer:** Shubh Nair  
**Validation:** Successful firmware compilation and physical hardware testing confirmed by the developer.

## Features

- Single-player paddle control using the joystick Y axis.
- Computer-controlled opponent which follows the ball's vertical position.
- Paddle and wall collisions, position-dependent ball reflection and progressive horizontal acceleration.
- First-to-five scoring and randomized serves after each point.
- Animated start screen, score HUD, ball trail and win/lose screens.
- Movement-based start and restart without using the joystick switch.
- Generated buzzer sounds for startup, collision, scoring and game outcome.
- Standalone operation without Wi-Fi or a browser.

## System architecture

```text
Analog joystick Y (A1)
        |
        v
Arduino Uno game state
        |
        +--> Player and opponent paddle updates
        +--> Ball movement, collision and scoring
        +--> SH1106 OLED (I2C) --> Menu / game / outcome display
        +--> D11 buzzer --> Game sound effects
```

The supplied firmware uses the U8g2 page-buffered drawing interface. It maintains menu, active-game and game-over state, then updates paddle/ball positions according to elapsed-time checks and draws the current frame.

## Original game settings

| Parameter | Setting |
| --- | --- |
| Display | 128 × 64 pixels |
| Paddle size | 4 × 16 pixels |
| Player / opponent X positions | 5 / 119 |
| Player movement step | 2.5 pixels per paddle update |
| Opponent movement step | 1.8 pixels per paddle update |
| Initial ball position | (64, 32) |
| Initial ball velocity | (2.0, 1.5) per update |
| Ball update check | Elapsed time greater than 10 ms |
| Paddle update check | Elapsed time greater than 12 ms |
| Menu animation check | Elapsed time greater than 25 ms |
| Winning score | 5 |

Collision with a paddle reverses and multiplies the horizontal velocity by 1.05 and sets vertical velocity from the hit position on the paddle. A missed ball increments the opposing side's score. After a point, the original firmware resets the ball to the horizontal center with a randomized vertical position and movement direction.

The computer-controlled paddle moves toward the ball's vertical coordinate using a fixed movement step; no machine-learning model is used.

## Gameplay guide

| Action | Joystick input |
| --- | --- |
| Start game | Move Y outside the 450–570 neutral range |
| Move player paddle up | Analog reading below 450 |
| Move player paddle down | Analog reading above 570 |
| Keep player paddle still | Reading between 450 and 570 inclusive |
| Restart after result screen | Move joystick outside the neutral range |

- The player controls the left paddle; the computer controls the right paddle.
- Keep the ball in play by deflecting it with the paddle.
- A point is awarded when the ball crosses the opposite side.
- The first to five points wins.
- Move the joystick on the result screen to return to the start menu; joystick movement starts the next game. The switch is not read.

## Hardware and firmware

- [Original OLED_Paddle_Arena.ino](Firmware/OLED_Paddle_Arena/OLED_Paddle_Arena.ino)
- [Component inventory](Components.md)
- [GPIO mapping](Pin_Connections.md)

The supplied source names Arduino Uno, a 1.3-inch OLED, a joystick module and buzzer. The precise tested joystick and buzzer models were not supplied.

## Dependencies

- Arduino IDE with the appropriate Arduino Uno board package.
- Arduino core (`Arduino.h`).
- `Wire.h` for hardware I2C.
- A compatible U8g2 library with the SH1106 128×64 page-buffered hardware I2C constructor and drawing/font support.

Exact board-core and U8g2 versions used during original testing were not provided. The source includes a comment identifying an SSD1306 constructor as an alternative if appropriate for the actual display, but the active configuration remains SH1106.

## Setup

1. Open the Arduino sketch in Arduino IDE and install a compatible U8g2 library.
2. Select Arduino Uno (or the actual verified compatible board) and upload port.
3. Verify the actual OLED controller, joystick voltage/connector and buzzer specifications. Wire the required signals using [Pin_Connections.md](Pin_Connections.md).
4. Leave the joystick's Y axis near its neutral position, compile and upload the sketch.
5. Observe the animated menu and move the joystick to start.
6. Use the joystick's Y axis to control the left paddle. Observe the scoreboard and sound effects.
7. After winning or losing, move the joystick to reset to the menu.

## Limitations

- Opponent behavior is simple rule-based tracking; difficulty is fixed and no machine learning is included.
- The collision checks are position-based, with no explicit direction guard or swept-collision detection. Horizontal speed increases without a cap, so high-speed play may encounter collision or game-balance issues.
- Actual rendering and update intervals depend on the OLED refresh, board performance and blocking sound/menu delays. The update timers do not establish a measured frame rate.
- Joystick thresholds are fixed; joystick centering, orientation and ADC range may vary by hardware.
- The original sketch uses analog input A0 as a random seed; the randomness quality has not been independently evaluated.
- Some screen elements may overlap or clip at certain positions; tests on other display models are not confirmed.
- No two-player mode, persistent high-score storage, networking or independent performance benchmark is supplied.
- No independent firmware compilation or physical hardware retest was performed for portfolio publication.

## Verification

| Check | Result |
| --- | --- |
| Arduino firmware compilation | Successful — developer confirmed |
| Physical hardware testing | Successful — developer confirmed |
| Static source review | Original controls, game states, score limit, collisions, opponent and sounds retained |
| Credential review | No network or access credentials in source |

## Skills demonstrated

Embedded C/C++, joystick ADC acquisition, real-time game state management, collision handling, rule-based opponent control, page-buffered OLED graphics, elapsed-time scheduling, generated sound effects and hardware/software interaction.

## Version history

See [CHANGELOG.md](CHANGELOG.md). The supplied firmware and its original visual interface, gameplay, scoring and audio remain unchanged.
