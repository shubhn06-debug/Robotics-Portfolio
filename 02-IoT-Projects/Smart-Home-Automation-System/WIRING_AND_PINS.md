# Wiring and Pin Configuration

All grounds must use a common ground. Do not power motors, fans, lamps, servos or buzzers directly from a microcontroller GPIO.

## ESP8266 Gateway — NodeMCU 1.0

Fan driver signal  
GPIO5 / D1

Kitchen light driver signal  
GPIO4 / D2

Bedroom light driver signal  
GPIO0 / D3

Hall light driver signal  
GPIO2 / D4

Gas sensor analog output  
A0

Kitchen flame sensor digital output  
GPIO14 / D5

Hall flame sensor digital output  
GPIO12 / D6

Bedroom flame sensor digital output  
GPIO13 / D7

Important: GPIO0 and GPIO2 select ESP8266 boot modes. Use suitable transistor/MOSFET or driver-module inputs that do not pull these pins low during reset. Never connect room loads directly to these pins.

The NodeMCU A0 input range depends on the specific board. Confirm the board's A0 rating before connecting the gas module, and use a voltage divider when required.

## ESP32 Sensor Controller — ESP32 Dev Module

Rain sensor  
AO → GPIO34  
VCC → 3.3V  
GND → GND

Digital vibration sensor  
DO → GPIO27  
VCC → 3.3V  
GND → GND

DHT11 or DHT22  
DATA → GPIO26  
VCC → 3.3V  
GND → GND  
Use a 4.7–10 kΩ DATA pull-up when the module does not include one.

MPU6050  
SDA → GPIO21  
SCL → GPIO22  
VCC → 3.3V  
GND → GND  
AD0 → GND for address `0x68`  
INT → Not required

Clothing-rack servo  
Signal → GPIO25  
VCC → separate regulated 5V supply  
GND → common ground with the ESP32

Front ultrasonic sensor  
TRIG → GPIO4  
ECHO → GPIO13 through a voltage divider  
VCC → regulated 5V  
GND → common ground

Back ultrasonic sensor  
TRIG → GPIO18  
ECHO → GPIO14 through a voltage divider  
VCC → regulated 5V  
GND → common ground

Left ultrasonic sensor  
TRIG → GPIO19  
ECHO → GPIO16 through a voltage divider  
VCC → regulated 5V  
GND → common ground

Right ultrasonic sensor  
TRIG → GPIO23  
ECHO → GPIO17 through a voltage divider  
VCC → regulated 5V  
GND → common ground

Optional active buzzer module  
Signal → GPIO33  
VCC → According to module rating  
GND → common ground  
Use a transistor driver if its current exceeds GPIO limits.

Status LED  
Anode → GPIO32 through 220–330 Ω resistor  
Cathode → GND

### TRIG and ECHO

TRIG receives a short measurement-start pulse from the ESP32. ECHO sends a timed pulse back. Standard HC-SR04 ECHO is approximately 5 V and must not connect directly to a 3.3 V ESP32 input.

For each ECHO line, use this divider:

```text
HC-SR04 ECHO ── 10 kΩ ──+── ESP32 ECHO GPIO
                         |
                        20 kΩ
                         |
                        GND
```

The firmware triggers only one ultrasonic sensor at a time. Keep sensors aimed away from each other where possible and calibrate mounting positions before relying on the 5 cm alert.

## AI-Thinker ESP32-CAM

The camera ribbon uses the board's fixed internal mapping already declared in the sketch. External programming connections are:

5V → Stable regulated 5V  
GND → GND  
U0R / RX0 → USB-to-serial TX  
U0T / TX0 → USB-to-serial RX  
GPIO0 → GND only during upload mode

Remove GPIO0 from GND and reset after uploading. GPIO4 is reserved for the onboard flash LED and camera SD wiring; do not connect another project module to it.

## Electrical Safety

- Use a separate regulated 5V supply for the servo and suitable supplies for room loads.
- Join supply grounds to the controller common ground.
- Use driver stages and flyback protection for inductive fans, relays and motors.
- Keep every ESP32 input at or below 3.3 V.
- Test with low-power indicators before connecting real lamps or fans.
- Physically calibrate rain, servo, ultrasonic, vibration and MPU6050 thresholds.

