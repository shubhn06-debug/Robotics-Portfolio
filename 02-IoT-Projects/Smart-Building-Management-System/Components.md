# Components

The inventory below is derived from the supplied firmware. Exact sensor part numbers, physical load ratings and supply specifications were not provided.

| Item | Quantity | Evidence / purpose |
| --- | ---: | --- |
| ESP32 development board | 1 | Controller; exact board variant unconfirmed |
| DHT22 sensor | 1 | Temperature and humidity |
| Analog water/rain sensor | 1 | Water ADC input |
| Flame sensors | 2 | Two active-low fire-related inputs |
| Smoke/fire-labelled sensor | 1 | Active-low input; exact module unconfirmed |
| IR sensors | 3 | Hall, kitchen and bedroom occupancy inputs |
| L298N dual-channel drivers | 2 | Four output channels |
| Low-voltage model lights | 3 | Hall, kitchen, bedroom outputs |
| Low-voltage model fan | 1 | Hall fan output |
| Wiring, appropriate supply, input bias and protection components | As required | Select and verify for the actual bench hardware |

The 20 W light and 70 W fan constants are virtual energy-model assumptions, not physical load specifications. Do not use them to select power supply or motor-driver ratings. This project is intended only for low-voltage demonstration hardware.
