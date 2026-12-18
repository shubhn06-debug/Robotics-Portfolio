# Component inventory

| Component | Quantity | Purpose |
| --- | ---: | --- |
| ESP32-C3 Super Mini or compatible ESP32-C3 board | 1 | Motion processing and USB serial communication |
| MPU6050 breakout | 1 | Acceleration measurements for tilt control |
| Momentary push button | 1 | Active-low firing input |
| USB data cable | 1 | Power and telemetry connection |
| Jumper wires / breadboard | As needed | Prototype connections |
| Computer with Chromium-based browser | 1 | Run the standalone flight simulator |

The ESP32-C3 is the reference controller from the project description. Confirm the specific board and MPU6050 breakout before wiring. No external pull-up resistor is required by the button logic because the sketch uses the GPIO's internal pull-up.
