#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <DHT.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define ENA 9 
#define IN1 8
#define IN2 7

int fanFrame = 0; // For fan animation

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  dht.begin();
  u8g2.begin();
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) return;

  // Fan Speed Logic
  int fanSpeed = 0;
  if (t > 25.0) {
    fanSpeed = map(t, 25, 40, 80, 255);
    fanSpeed = constrain(fanSpeed, 0, 255);
  }

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, fanSpeed);

  // Animation logic: faster fan = faster icon blink
  if(fanSpeed > 0) fanFrame++; 

  u8g2.firstPage();
  do {
    // --- 1. Sidebar Background ---
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, 0, 32, 64);
    
    // --- 2. Icons (White on Black Sidebar) ---
    u8g2.setDrawColor(0); // Inverse color
    u8g2.setFont(u8g2_font_open_iconic_weather_2x_t);
    u8g2.drawGlyph(8, 24, 0x0045); // Thermometer icon
    
    u8g2.setFont(u8g2_font_open_iconic_thing_2x_t);
    // Animated Fan Icon logic
    if (fanSpeed == 0) {
       u8g2.drawGlyph(8, 54, 0x0042); // Static Fan
    } else {
       u8g2.drawGlyph(8, 54, (fanFrame % 2 == 0) ? 0x0042 : 0x0043); // Toggle icons to "spin"
    }

    // --- 3. Main Data Area (Black on White) ---
    u8g2.setDrawColor(1);
    u8g2.setFont(u8g2_font_7x14B_tr);
    u8g2.drawStr(40, 15, "CLIMATE");
    u8g2.drawHLine(40, 18, 88);

    // Temp Reading
    u8g2.setFont(u8g2_font_helvB18_tn); // Large Bold Numbers
    u8g2.setCursor(40, 42);
    u8g2.print(t, 1);
    u8g2.setFont(u8g2_font_9x15_tf);
    u8g2.drawStr(105, 42, "C");

    // Humidity mini-text
    u8g2.setFont(u8g2_font_5x8_tr);
    u8g2.drawStr(40, 54, "HUMIDITY:");
    u8g2.setCursor(95, 54);
    u8g2.print((int)h); u8g2.print("%");

    // --- 4. Smooth Bottom Progress Bar ---
    u8g2.drawFrame(40, 58, 80, 4);
    int barLen = map(fanSpeed, 0, 255, 0, 78);
    u8g2.drawBox(41, 59, barLen, 2);

  } while (u8g2.nextPage());
}
