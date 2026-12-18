# GPIO mapping and suggested wiring

| Peripheral | Signal | Controller pin |
| --- | --- | --- |
| FSR voltage-divider junction | Analog voltage | A0 |
| Buzzer | Tone control | D8 |
| LED | PWM control | D9 |
| SH1106 OLED | Hardware I2C SDA | A4 (if Arduino Uno R3) |
| SH1106 OLED | Hardware I2C SCL | A5 (if Arduino Uno R3) |

A0, D8 and D9 are explicitly assigned in the sketch. The OLED uses hardware I2C; A4/A5 apply conditionally to an Uno R3. Check the actual controller.

## Proposed FSR divider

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

This proposed orientation makes the reading rise when FSR resistance falls. Select the resistor for the sensor's characteristics and verify that the divider remains within the ADC's allowed input voltage. Actual original resistor values and circuit layout were not supplied.

## LED and audio

```text
D9 -- suitable resistor -- LED anode
                           LED cathode -- GND
D8 -- suitable buzzer/interface
```

Use an appropriate LED current-limiting resistor and a compatible buzzer or driver. Confirm simultaneous tone and PWM support for the actual board and core. Connect the OLED with suitable supply and I2C logic levels, use a common ground where required, and verify the actual connector pinouts. No physical power/ground wiring was supplied.
