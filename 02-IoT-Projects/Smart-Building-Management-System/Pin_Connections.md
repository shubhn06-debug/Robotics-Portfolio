# ESP32 GPIO connections

This table records the exact signal assignments in the provided firmware, not a validated electrical schematic. Confirm the actual board variant and module pinouts before connecting anything. All digital detection inputs are interpreted as active low.

## Sensor signals

| Module or signal | ESP32 GPIO | Firmware behavior |
| --- | ---: | --- |
| DHT22 data | 4 | Temperature and humidity |
| Water/rain analog output | 34 | ADC input |
| Flame sensor 1 | 32 | LOW = detected |
| Flame sensor 2 | 33 | LOW = detected |
| Smoke/fire-labelled input | 35 | LOW = detected |
| Hall IR | 27 | LOW = occupied |
| Kitchen IR | 13 | LOW = occupied |
| Bedroom IR | 14 | LOW = occupied |

## L298N driver signals

| Driver | Channel / output | Enable (PWM) | Direction A | Direction B |
| --- | --- | ---: | ---: | ---: |
| L298N #1 | A — hall light | 25 (ENA) | 16 (IN1) | 17 (IN2) |
| L298N #1 | B — hall fan | 26 (ENB) | 18 (IN3) | 19 (IN4) |
| L298N #2 | A — kitchen light | 21 (ENA) | 22 (IN1) | 23 (IN2) |
| L298N #2 | B — bedroom light | 5 (ENB) | 12 (IN3) | 15 (IN4) |

The original code commands full duty when on and zero when off. No motor or light power wiring is inferred from the signal pinout.

## Integration checks

- Verify GPIO voltage compatibility, ground reference, power requirements and the driver's enable configuration with the actual hardware datasheets.
- Classic ESP32 GPIO34 and GPIO35 are input-only and lack internal pull resistors. The firmware requests INPUT_PULLUP on GPIO35, but this needs external input bias where applicable.
- Verify board-specific boot/strapping behavior and reserved pins before powering the system.
- Keep this a low-voltage bench model; do not connect the drivers directly to mains-powered appliances.

[ESP32 hardware design guidelines](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html)
