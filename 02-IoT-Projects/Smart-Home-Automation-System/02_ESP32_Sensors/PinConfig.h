#pragma once
#include <Arduino.h>

namespace SmartHomePins {
constexpr uint8_t RAIN_ANALOG = 34;
constexpr uint8_t EARTHQUAKE_DIGITAL = 27;
constexpr uint8_t DHT_DATA = 26;
constexpr uint8_t MPU6050_SDA = 21;
constexpr uint8_t MPU6050_SCL = 22;
constexpr uint8_t MPU6050_ADDRESS = 0x68;
constexpr uint8_t RACK_SERVO = 25;
constexpr uint8_t SECURITY_BUZZER = 33;
constexpr uint8_t STATUS_LED = 32;

struct UltrasonicPins { const char* side; uint8_t trig; uint8_t echo; };
constexpr UltrasonicPins ULTRASONIC[] = {
  {"front", 4, 13},
  {"back", 18, 14},
  {"left", 19, 16},
  {"right", 23, 17}
};
constexpr size_t ULTRASONIC_COUNT = sizeof(ULTRASONIC) / sizeof(ULTRASONIC[0]);
constexpr uint16_t SECURITY_ALERT_CM = 5;
constexpr uint16_t SECURITY_DETECT_CM = 50;
}

