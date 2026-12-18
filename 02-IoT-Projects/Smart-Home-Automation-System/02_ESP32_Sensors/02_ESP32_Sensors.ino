#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MPU6050.h>
#include <ESP32Servo.h>
#include "PinConfig.h"

// Enable exactly one sensor type.
#define USE_DHT11
// #define USE_DHT22
#if defined(USE_DHT11) == defined(USE_DHT22)
#error "Select exactly one of USE_DHT11 or USE_DHT22"
#endif
#if defined(USE_DHT11)
constexpr uint8_t DHT_SENSOR_TYPE = DHT11;
#else
constexpr uint8_t DHT_SENSOR_TYPE = DHT22;
#endif

const char* WIFI_SSID = "Blueprint_Hub";
const char* WIFI_PASSWORD = "REPLACE_WITH_YOUR_OWN_PASSWORD";
IPAddress SENSOR_IP(192, 168, 50, 2);
IPAddress GATEWAY_IP(192, 168, 50, 1);
IPAddress SUBNET_MASK(255, 255, 255, 0);

// Calibrate these four values on the assembled hardware.
constexpr int RAIN_WET_THRESHOLD = 1800;
constexpr bool RAIN_WET_WHEN_BELOW = true;
constexpr int RACK_RETRACTED_ANGLE = 0;
constexpr int RACK_EXTENDED_ANGLE = 90;
constexpr bool VIBRATION_ACTIVE_STATE = HIGH;

using namespace SmartHomePins;
WebServer server(80);
DHT dht(DHT_DATA, DHT_SENSOR_TYPE);
Adafruit_MPU6050 mpu;
Servo rackServo;

float temperatureC = NAN;
float humidityPercent = NAN;
float distancesCm[ULTRASONIC_COUNT] = {NAN, NAN, NAN, NAN};
bool rainKnown = false;
bool raining = false;
bool mpuAvailable = false;
int rackAngle = RACK_RETRACTED_ANGLE;
unsigned long motionUntil = 0;
unsigned long lastDhtAt = 0;
unsigned long lastRainAt = 0;
unsigned long lastMotionAt = 0;
unsigned long lastPingAt = 0;
unsigned long lastWifiAttemptAt = 0;
size_t ultrasonicIndex = 0;
int rainCandidateCount = 0;
bool rainCandidate = false;

bool elapsed(unsigned long now, unsigned long previous, unsigned long interval) {
  return static_cast<unsigned long>(now - previous) >= interval;
}

void commandRack(int angle) {
  rackAngle = constrain(angle, 0, 180);
  rackServo.write(rackAngle);
}

void readRain() {
  const int raw = analogRead(RAIN_ANALOG);
  const bool wet = RAIN_WET_WHEN_BELOW ? raw < RAIN_WET_THRESHOLD : raw > RAIN_WET_THRESHOLD;
  if (wet == rainCandidate) ++rainCandidateCount;
  else { rainCandidate = wet; rainCandidateCount = 1; }
  if (rainCandidateCount < 3) return;
  const bool changed = !rainKnown || raining != wet;
  rainKnown = true;
  raining = wet;
  if (changed) commandRack(raining ? RACK_RETRACTED_ANGLE : RACK_EXTENDED_ANGLE);
}

float readDistanceCm(const UltrasonicPins& sensor) {
  digitalWrite(sensor.trig, LOW);
  delayMicroseconds(2);
  digitalWrite(sensor.trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensor.trig, LOW);
  const unsigned long duration = pulseIn(sensor.echo, HIGH, 25000);
  if (duration == 0) return NAN;
  const float distance = duration * 0.0343f / 2.0f;
  return distance > 0.0f && distance <= 400.0f ? distance : NAN;
}

bool criticalProximity() {
  for (float distance : distancesCm) {
    if (isfinite(distance) && distance < SECURITY_ALERT_CM) return true;
  }
  return false;
}

void readMotion(unsigned long now) {
  bool triggered = digitalRead(EARTHQUAKE_DIGITAL) == VIBRATION_ACTIVE_STATE;
  if (mpuAvailable) {
    sensors_event_t acceleration, gyro, chipTemperature;
    mpu.getEvent(&acceleration, &gyro, &chipTemperature);
    const float accelerationG = sqrtf(
      acceleration.acceleration.x * acceleration.acceleration.x +
      acceleration.acceleration.y * acceleration.acceleration.y +
      acceleration.acceleration.z * acceleration.acceleration.z) / 9.80665f;
    const float gyroDps = sqrtf(
      gyro.gyro.x * gyro.gyro.x + gyro.gyro.y * gyro.gyro.y +
      gyro.gyro.z * gyro.gyro.z) * 57.29578f;
    triggered = triggered || fabsf(accelerationG - 1.0f) > 0.35f || gyroDps > 120.0f;
  }
  if (triggered) motionUntil = now + 3000;
}

bool motionActive(unsigned long now) {
  return static_cast<long>(motionUntil - now) > 0;
}

void appendNullable(String& json, float value, uint8_t decimals) {
  if (isfinite(value)) json += String(value, decimals);
  else json += F("null");
}

void sendStatus() {
  String json;
  json.reserve(430);
  json += F("{\"temperature\":"); appendNullable(json, temperatureC, 1);
  json += F(",\"humidity\":"); appendNullable(json, humidityPercent, 1);
  json += F(",\"rain\":"); json += rainKnown ? (raining ? F("true") : F("false")) : F("null");
  json += F(",\"earthquake\":"); json += motionActive(millis()) ? F("true") : F("false");
  json += F(",\"rack\":{\"mode\":\"auto\",\"position\":\"");
  json += rackAngle == RACK_RETRACTED_ANGLE ? F("retracted") : F("extended");
  json += F("\",\"angle\":"); json += rackAngle; json += F("},\"security\":{");
  for (size_t index = 0; index < ULTRASONIC_COUNT; ++index) {
    if (index) json += ',';
    json += '\"'; json += ULTRASONIC[index].side; json += F("Cm\":");
    appendNullable(json, distancesCm[index], 1);
  }
  json += F("}}");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void maintainWifi(unsigned long now) {
  const bool online = WiFi.status() == WL_CONNECTED;
  digitalWrite(STATUS_LED, online ? HIGH : LOW);
  if (!online && elapsed(now, lastWifiAttemptAt, 5000)) {
    lastWifiAttemptAt = now;
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_ANALOG, INPUT);
  pinMode(EARTHQUAKE_DIGITAL, INPUT);
  pinMode(SECURITY_BUZZER, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(SECURITY_BUZZER, LOW);
  digitalWrite(STATUS_LED, LOW);
  for (const auto& sensor : ULTRASONIC) {
    pinMode(sensor.trig, OUTPUT); digitalWrite(sensor.trig, LOW);
    pinMode(sensor.echo, INPUT);
  }

  rackServo.setPeriodHertz(50);
  rackServo.attach(RACK_SERVO, 500, 2400);
  commandRack(RACK_RETRACTED_ANGLE);
  dht.begin();
  Wire.begin(MPU6050_SDA, MPU6050_SCL);
  mpuAvailable = mpu.begin(MPU6050_ADDRESS, &Wire);
  if (mpuAvailable) {
    mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  }

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.config(SENSOR_IP, GATEWAY_IP, SUBNET_MASK);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/status", HTTP_GET, sendStatus);
  server.on("/health", HTTP_GET, []() {
    server.send(200, "application/json", mpuAvailable ?
      "{\"sensorNode\":true,\"mpu6050\":true}" :
      "{\"sensorNode\":true,\"mpu6050\":false}");
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
}

void loop() {
  const unsigned long now = millis();
  maintainWifi(now);
  server.handleClient();

  if (elapsed(now, lastDhtAt, 2500)) {
    lastDhtAt = now;
    const float humidity = dht.readHumidity();
    const float temperature = dht.readTemperature();
    if (isfinite(humidity) && isfinite(temperature)) {
      humidityPercent = humidity;
      temperatureC = temperature;
    } else {
      humidityPercent = NAN;
      temperatureC = NAN;
    }
  }
  if (elapsed(now, lastRainAt, 250)) { lastRainAt = now; readRain(); }
  if (elapsed(now, lastMotionAt, 50)) { lastMotionAt = now; readMotion(now); }
  if (elapsed(now, lastPingAt, 60)) {
    lastPingAt = now;
    distancesCm[ultrasonicIndex] = readDistanceCm(ULTRASONIC[ultrasonicIndex]);
    ultrasonicIndex = (ultrasonicIndex + 1) % ULTRASONIC_COUNT;
  }
  digitalWrite(SECURITY_BUZZER, criticalProximity() ? HIGH : LOW);
  delay(1);
}
