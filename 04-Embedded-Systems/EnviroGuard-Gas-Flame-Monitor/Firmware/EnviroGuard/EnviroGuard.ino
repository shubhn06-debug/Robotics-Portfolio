#include "U8glib.h"

// Initialize display: SH1106 128x64 I2C
U8GLIB_SH1106_128X64 u8g(U8G_I2C_OPT_NONE);

const int mq2Pin = A0;
const int flamePin = 2;
const int greenLed = 8;
const int yellowLed = 9;
const int redLed = 10;
const int buzzer = 11;

// Calibration - Adjust based on your sensor readings
const int minGas = 100;  // Base level in clean air
const int maxGas = 800;  // Level where bar is "Full"
const int warnGas = 350; // Yellow threshold
const int alertGas = 600; // Red threshold

void setup() {
  pinMode(flamePin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void drawUI(int gasVal, bool isFire) {
  // --- Header Bar ---
  u8g.drawBox(0, 0, 128, 14); // Black bar at top
  u8g.setFont(u8g_font_6x10r);
  u8g.setDefaultBackgroundColor(); // Set text to white (on black box)
  u8g.drawStr(4, 11, "ENV MONITOR v1.0");
  u8g.setDefaultForegroundColor(); // Set back to black text

  // --- Gas Level Section ---
  u8g.setFont(u8g_font_04b_03r); // Tiny font for labels
  u8g.drawStr(0, 28, "GAS CONCENTRATION");
  
  // Draw Progress Bar Frame
  u8g.drawFrame(0, 32, 128, 10); 
  
  // Calculate fill width (mapped 0 to 124 pixels)
  int fillWidth = map(gasVal, minGas, maxGas, 0, 124);
  fillWidth = constrain(fillWidth, 0, 124);
  u8g.drawBox(2, 34, fillWidth, 6);

  // --- Dynamic Status Area ---
  if (isFire) {
    u8g.setFont(u8g_font_9x18B); // Big Bold Font
    u8g.drawStr(0, 60, "!!! FIRE !!!");
    // Draw a simple warning triangle icon
    u8g.drawTriangle(100, 60, 110, 45, 120, 60);
  } else {
    u8g.setFont(u8g_font_6x12);
    u8g.drawStr(0, 58, "STATUS:");
    
    if (gasVal > alertGas) {
      u8g.drawStr(50, 58, "EXTREME LEAK");
    } else if (gasVal > warnGas) {
      u8g.drawStr(50, 58, "WARNING");
    } else {
      u8g.drawStr(50, 58, "SYSTEM OK");
    }
  }
}

void loop() {
  int gasValue = analogRead(mq2Pin);
  bool isFire = (digitalRead(flamePin) == LOW);

  // LED and Buzzer Logic
  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(redLed, LOW);

  if (isFire || gasValue > alertGas) {
    digitalWrite(redLed, HIGH);
    tone(buzzer, 2000, 100); // Beeping pattern
    delay(100);
    noTone(buzzer);
  } else if (gasValue > warnGas) {
    digitalWrite(yellowLed, HIGH);
    noTone(buzzer);
  } else {
    digitalWrite(greenLed, HIGH);
    noTone(buzzer);
  }

  // U8G Refresh
  u8g.firstPage();  
  do {
    drawUI(gasValue, isFire);
  } while( u8g.nextPage() );
}
