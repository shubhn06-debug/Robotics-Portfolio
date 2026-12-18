# GPIO mapping

| Peripheral | Signal | Controller pin |
| --- | --- | --- |
| IR sensor | Digital OUT (active LOW) | D2 |
| Relay module | Control (active LOW) | D8 |
| SH1106 OLED | Hardware I2C SDA | A4 (if Arduino Uno R3) |
| SH1106 OLED | Hardware I2C SCL | A5 (if Arduino Uno R3) |

D2 and D8 are explicitly assigned in the supplied firmware. The OLED uses hardware I2C without explicit pins; A4/A5 are conditional on the Uno R3 assumption. Verify the actual board pinout and component connector orders.

The source initializes the relay command HIGH and changes it to LOW only during the detected state. Confirm that the actual module uses compatible active-low logic and suitable electrical levels. A GPIO signal is not a supply for a bare relay coil. Power and ground wiring were not provided; follow the actual low-voltage module requirements, use appropriate driver/interface circuitry and keep the setup within safe controller limits.

This table covers controller-side signals only. It does not describe relay contact wiring or mains electrical connections. Demonstrate with an unloaded compatible relay or safe low-voltage load; mains installations require a separately appropriate design and qualified installation.
