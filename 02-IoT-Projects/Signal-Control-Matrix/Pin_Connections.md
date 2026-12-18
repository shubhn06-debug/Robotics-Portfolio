# GPIO connections

Exact signal assignments from the supplied firmware:

| Indicator | GPIO |
| --- | ---: |
| Red | 4 |
| Yellow | 5 |
| Green | 6 |

The firmware uses analogWrite to adjust the active indicator's duty setting. The supplied source does not specify a physical LED wiring schematic, polarity, resistor values or load ratings. Confirm the exact board variant, available GPIOs and compatible LED interface before wiring. This map is for a low-voltage educational model, not full-size traffic lights.
