#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// ======================================================
//                 OLED DISPLAY SETUP
// ======================================================
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);

// ======================================================
//                       PINS
// ======================================================
const int fsrPin = A0;
const int buzzer = 8;

// ======================================================
//                    VARIABLES
// ======================================================
int forceValue = 0;
int percentage = 0;

// Pulse animation
int pulseSize = 0;
bool pulseDir = true;

// ======================================================
//                  STARTUP SOUND
// ======================================================
void startupSound() {

  tone(buzzer, 900, 80);
  delay(100);

  tone(buzzer, 1300, 80);
  delay(100);

  tone(buzzer, 1800, 120);
  delay(150);

  noTone(buzzer);
}

// ======================================================
//                  BOOT SCREEN
// ======================================================
void bootScreen() {

  for (int i = 0; i <= 100; i += 4) {

    u8g2.clearBuffer();

    // Outer Border
    u8g2.drawRFrame(0, 0, 128, 64, 3);

    // Title
    u8g2.setFont(u8g2_font_logisoso16_tf);
    u8g2.drawStr(14, 26, "FORCE");

    // Subtitle
    u8g2.setFont(u8g2_font_10x20_tf);
    u8g2.drawStr(18, 50, "ANALYZER");

    // Loading Bar
    u8g2.drawRFrame(14, 55, 100, 7, 2);

    int width = map(i, 0, 100, 0, 96);

    u8g2.drawRBox(16, 57, width, 3, 1);

    u8g2.sendBuffer();

    delay(40);
  }

  delay(500);
}

// ======================================================
//                  STATUS LEVEL
// ======================================================
const char* getStatus(int p) {

  if (p < 25)
    return "LIGHT";

  else if (p < 55)
    return "MEDIUM";

  else if (p < 80)
    return "HARD";

  return "EXTREME";
}

// ======================================================
//                  BUZZER EFFECT
// ======================================================
void pressureSound(int p) {

  if (p > 90) {
    tone(buzzer, 2200);
  }

  else if (p > 70) {
    tone(buzzer, 1600);
  }

  else if (p > 40) {
    tone(buzzer, 900);
  }

  else {
    noTone(buzzer);
  }
}

// ======================================================
//                PULSE ANIMATION
// ======================================================
void updatePulse() {

  if (pulseDir) {
    pulseSize++;

    if (pulseSize >= 8)
      pulseDir = false;
  }

  else {

    pulseSize--;

    if (pulseSize <= 2)
      pulseDir = true;
  }
}

// ======================================================
//                    MAIN UI
// ======================================================
void drawUI() {

  u8g2.clearBuffer();

  // ==================================================
  // OUTER BORDER
  // ==================================================
  u8g2.drawRFrame(0, 0, 128, 64, 3);

  // ==================================================
  // HEADER
  // ==================================================
  u8g2.drawBox(0, 0, 128, 12);

  u8g2.setDrawColor(0);

  u8g2.setFont(u8g2_font_5x8_tf);
  u8g2.drawStr(24, 9, "SMART FORCE ANALYZER");

  u8g2.setDrawColor(1);

  // ==================================================
  // FORCE VALUE
  // ==================================================
  u8g2.setFont(u8g2_font_logisoso20_tf);

  char valueBuffer[10];
  sprintf(valueBuffer, "%d", percentage);

  if (percentage < 10)
    u8g2.drawStr(36, 35, valueBuffer);

  else if (percentage < 100)
    u8g2.drawStr(24, 35, valueBuffer);

  else
    u8g2.drawStr(10, 35, valueBuffer);

  // Percent Symbol
  u8g2.setFont(u8g2_font_10x20_tf);
  u8g2.drawStr(70, 33, "%");

  // ==================================================
  // STATUS BOX
  // ==================================================
  u8g2.drawRFrame(86, 16, 36, 16, 2);

  u8g2.setFont(u8g2_font_5x8_tf);

  const char* status = getStatus(percentage);

  if (percentage < 25)
    u8g2.drawStr(95, 27, status);

  else if (percentage < 55)
    u8g2.drawStr(91, 27, status);

  else if (percentage < 80)
    u8g2.drawStr(96, 27, status);

  else
    u8g2.drawStr(89, 27, status);

  // ==================================================
  // PRESSURE BAR
  // ==================================================
  u8g2.drawRFrame(10, 38, 108, 10, 2);

  int barWidth = map(percentage, 0, 100, 0, 104);

  u8g2.drawRBox(12, 40, barWidth, 6, 1);

  // ==================================================
  // PRESSURE PULSE ANIMATION
  // ==================================================
  int circleSize = map(percentage, 0, 100, 2, 10);

  u8g2.drawCircle(20, 57, circleSize + pulseSize, U8G2_DRAW_ALL);

  // Inner Core
  u8g2.drawDisc(20, 57, 3);

  // ==================================================
  // SIGNAL LINES
  // ==================================================
  for (int i = 0; i < 5; i++) {

    int lineHeight = map(percentage, 0, 100, 1, 10);

    u8g2.drawBox(
      45 + (i * 10),
      58 - lineHeight,
      5,
      lineHeight
    );
  }

  // ==================================================
  // BOTTOM STATUS TEXT
  // ==================================================
  u8g2.setFont(u8g2_font_5x8_tf);

  if (percentage > 85) {
    u8g2.drawStr(32, 62, "HIGH PRESSURE ALERT");
  }
  else {
    u8g2.drawStr(40, 62, "SYSTEM MONITORING");
  }

  u8g2.sendBuffer();
}

// ======================================================
//                       SETUP
// ======================================================
void setup() {

  pinMode(buzzer, OUTPUT);

  u8g2.begin();

  startupSound();

  bootScreen();
}

// ======================================================
//                        LOOP
// ======================================================
void loop() {

  // Read Sensor
  forceValue = analogRead(fsrPin);

  // Convert To Percentage
  percentage = map(forceValue, 0, 1023, 0, 100);

  percentage = constrain(percentage, 0, 100);

  // Sound Effects
  pressureSound(percentage);

  // Pulse Animation
  updatePulse();

  // Draw UI
  drawUI();

  delay(30);
}