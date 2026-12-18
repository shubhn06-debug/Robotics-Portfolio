# Component inventory

| Component | Quantity | Purpose |
| --- | ---: | --- |
| ESP8266 development board (exact model not specified) | 1 | Motion processing and USB serial communication |
| MPU6050 breakout | 1 | Acceleration measurements for tilt control |
| Momentary push button | 1 | Active-low firing input |
| USB data cable | 1 | Power and telemetry connection |
| Jumper wires / breadboard | As needed | Prototype connections |
| Computer with Chromium-based browser | 1 | Run the standalone flight simulator |

The developer confirmed that the actual controller is an ESP8266. The exact development board model and MPU6050 breakout are not specified. No external pull-up resistor is required by the button logic because the sketch uses the GPIO's internal pull-up.
