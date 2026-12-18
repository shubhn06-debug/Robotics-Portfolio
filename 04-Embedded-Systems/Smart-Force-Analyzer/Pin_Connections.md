# GPIO mapping and suggested wiring

| Peripheral | Signal | Controller pin |
| --- | --- | --- |
| FSR voltage-divider junction | Analog input | A0 |
| Buzzer | Tone control | D8 |
| SH1106 OLED | Hardware I2C SDA | A4 (if Arduino Uno R3) |
| SH1106 OLED | Hardware I2C SCL | A5 (if Arduino Uno R3) |

A0 and D8 are explicitly defined in the sketch. The OLED uses a hardware I2C constructor; A4 and A5 are conditional on an Uno R3 rather than assignments explicitly made by the source.

## Proposed FSR voltage divider

```text
Compatible supply
        |
       FSR
        |
        +---------- A0
        |
   Fixed resistor
        |
       GND
```

This arrangement illustrates the intended rising reading as the FSR resistance decreases. The actual resistor value and circuit orientation used in the original build were not supplied. Select the divider according to the actual sensor and ADC limits; verify the voltage stays in the permitted input range.

## Peripheral connections

Use a suitable OLED supply and hardware I2C signal levels for the actual board/module. Use an appropriate buzzer and driver circuit according to its voltage/current requirements. Provide a common reference ground where required, and verify physical connector orders rather than inferring them from the signal table. The source does not specify the original supply wiring.
