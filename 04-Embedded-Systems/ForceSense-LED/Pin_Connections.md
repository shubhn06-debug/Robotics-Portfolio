# Pin mapping and proposed wiring

| Component | Signal | Arduino pin |
| --- | --- | --- |
| FSR voltage-divider junction | Analog voltage | A0 |
| LED circuit | PWM control | D9 |

These signal assignments are explicitly confirmed by the source. The original circuit's resistor values and power wiring are not supplied.

## Suggested voltage divider

For the intended direction (a larger reading as the FSR resistance falls), a conventional proposed arrangement is:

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

The fixed resistor is selected to suit the actual FSR range and desired sensitivity. Verify the ADC input is within the board's allowable voltage range across the sensor's entire operating range. Reversing divider positions can invert the response; the firmware itself does not invert the numerical mapping.

## Suggested LED connection

```text
D9 ---- suitable series resistor ---- LED anode
                                     LED cathode ---- GND
```

Use an appropriate resistor for the LED, board voltage and output limits; the actual resistance was not provided. Confirm the board has PWM support on D9 and use a common reference ground. This is a proposed circuit arrangement consistent with the supplied sketch rather than confirmation of independently inspected wiring.
