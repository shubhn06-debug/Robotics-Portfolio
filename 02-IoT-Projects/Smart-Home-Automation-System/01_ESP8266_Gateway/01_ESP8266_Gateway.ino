#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include "dashboard.h"

constexpr uint8_t FAN_PWM = 5;        // D1
constexpr uint8_t KITCHEN_PWM = 4;    // D2
constexpr uint8_t BED_PWM = 0;        // D3, boot-strap pin: see wiring guide
constexpr uint8_t HALL_PWM = 2;       // D4, boot-strap pin: see wiring guide
constexpr uint8_t FLAME_KITCHEN = 14; // D5
constexpr uint8_t FLAME_HALL = 12;    // D6
constexpr uint8_t FLAME_BED = 13;     // D7
constexpr uint8_t GAS_SENSOR = A0;

const char* AP_SSID = "Blueprint_Hub";
const char* AP_PASSWORD = "REPLACE_WITH_YOUR_OWN_PASSWORD";
const char* ESP32_STATUS_URL = "http://192.168.50.2/status";
IPAddress AP_IP(192, 168, 50, 1);
IPAddress AP_GATEWAY(192, 168, 50, 1);
IPAddress AP_SUBNET(255, 255, 255, 0);

ESP8266WebServer server(80);
int fanValue = 0;
int kitchenValue = 0;
int bedValue = 0;
int hallValue = 0;

void noCache() {
  server.sendHeader("Cache-Control", "no-store, max-age=0");
}

bool parsePWM(const String& text, int& result) {
  if (text.length() == 0 || text.length() > 4) return false;
  int value = 0;
  for (size_t index = 0; index < text.length(); ++index) {
    const char character = text.charAt(index);
    if (character < '0' || character > '9') return false;
    value = value * 10 + (character - '0');
  }
  if (value > 1023) return false;
  result = value;
  return true;
}

void sendSensors() {
  const int rawGas = analogRead(GAS_SENSOR);
  const int gasPercent = constrain(map(rawGas, 0, 1023, 0, 100), 0, 100);
  const int fireKit = digitalRead(FLAME_KITCHEN) == LOW ? 1 : 0;
  const int fireHall = digitalRead(FLAME_HALL) == LOW ? 1 : 0;
  const int fireBed = digitalRead(FLAME_BED) == LOW ? 1 : 0;

  String json;
  json.reserve(210);
  json += F("{\"gas\":"); json += gasPercent;
  json += F(",\"fireKit\":"); json += fireKit;
  json += F(",\"fireBed\":"); json += fireBed;
  json += F(",\"fireHall\":"); json += fireHall;
  json += F(",\"outputs\":{\"kitchen\":"); json += kitchenValue;
  json += F(",\"fan\":"); json += fanValue;
  json += F(",\"bed\":"); json += bedValue;
  json += F(",\"hall\":"); json += hallValue;
  json += F("}}");
  noCache();
  server.send(200, "application/json", json);
}

void applyOutput() {
  noCache();
  if (!server.hasArg("dev") || !server.hasArg("val")) {
    server.send(400, "text/plain", "Missing dev or val");
    return;
  }
  int value = 0;
  if (!parsePWM(server.arg("val"), value)) {
    server.send(400, "text/plain", "Invalid PWM value");
    return;
  }
  const String device = server.arg("dev");
  if (device == "fan") {
    analogWrite(FAN_PWM, value); fanValue = value;
  } else if (device == "kitchen") {
    analogWrite(KITCHEN_PWM, value); kitchenValue = value;
  } else if (device == "bed") {
    analogWrite(BED_PWM, value); bedValue = value;
  } else if (device == "hall") {
    analogWrite(HALL_PWM, value); hallValue = value;
  } else {
    server.send(400, "text/plain", "Unknown device");
    return;
  }
  server.send(200, "text/plain", "OK");
}

void proxyESP32Status() {
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(1200);
  if (!http.begin(client, ESP32_STATUS_URL)) {
    server.send(503, "application/json", "{\"error\":\"esp32 unavailable\"}");
    return;
  }
  const int status = http.GET();
  if (status != HTTP_CODE_OK) {
    http.end();
    server.send(503, "application/json", "{\"error\":\"esp32 unavailable\"}");
    return;
  }
  const String payload = http.getString();
  http.end();
  noCache();
  server.send(200, "application/json", payload);
}

void setup() {
  Serial.begin(115200);
  analogWriteRange(1023);
  pinMode(FAN_PWM, OUTPUT); pinMode(KITCHEN_PWM, OUTPUT);
  pinMode(BED_PWM, OUTPUT); pinMode(HALL_PWM, OUTPUT);
  analogWrite(FAN_PWM, 0); analogWrite(KITCHEN_PWM, 0);
  analogWrite(BED_PWM, 0); analogWrite(HALL_PWM, 0);
  pinMode(FLAME_KITCHEN, INPUT_PULLUP);
  pinMode(FLAME_HALL, INPUT_PULLUP);
  pinMode(FLAME_BED, INPUT_PULLUP);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_GATEWAY, AP_SUBNET);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD, 1, false, 4)) {
    Serial.println(F("Access point startup failed"));
  }

  server.on("/", HTTP_GET, []() {
    noCache();
    server.send_P(200, PSTR("text/html; charset=utf-8"), DASHBOARD_HTML);
  });
  server.on("/sensors", HTTP_GET, sendSensors);
  server.on("/api", HTTP_GET, applyOutput);
  server.on("/esp32/status", HTTP_GET, proxyESP32Status);
  server.on("/health", HTTP_GET, []() {
    noCache();
    server.send(200, "application/json", "{\"gateway\":true,\"ip\":\"192.168.50.1\"}");
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
  Serial.println(F("Dashboard: http://192.168.50.1/"));
}

void loop() {
  server.handleClient();
  yield();
}
