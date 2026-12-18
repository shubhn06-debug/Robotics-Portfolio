#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <math.h>

// ======================================================
//              ULTRA PREMIUM FORCE PIANO
// ======================================================

// ===== OLED SETUP =====
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

// ===== PINS =====
const int fsrPin = A0;
const int buzzerPin = 8;
const int ledPin = 9;

// ===== VARIABLES =====
int fsrValue = 0;
float smoothValue = 0;

int brightness = 0;
int toneValue = 0;

int waveOffset = 0;

// ======================================================
//                    BOOT SCREEN
// ======================================================

void bootScreen() {

  for (int i = 0; i <= 104; i += 4) {

    u8g2.clearBuffer();

    // Outer Frame
    u8g2.drawRFrame(0, 0, 128, 64, 4);

    // Title
    u8g2.setFont(u8g2_font_logisoso18_tf);
    u8g2.drawStr(10, 28, "FORCE");

    u8g2.setFont(u8g2_font_6x13_tf);
    u8g2.drawStr(24, 48, "PIANO SYSTEM");

    // Loading Bar
    u8g2.drawRFrame(10, 54, 108, 6, 2);
    u8g2.drawBox(12, 56, i, 2);

    u8g2.sendBuffer();

    delay(35);
  }

  delay(600);
}

// ======================================================
//                  WAVE ANIMATION
// ======================================================

void drawWave() {

  for (int x = 0; x < 128; x += 3) {

    int y = 12 + sin((x + waveOffset) * 0.12) * 3;

    u8g2.drawPixel(x, y);
    u8g2.drawPixel(x, y + 1);
  }
}

// ======================================================
//                        SETUP
// ======================================================

void setup() {

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);

  u8g2.begin();

  bootScreen();
}

// ======================================================
//                         LOOP
// ======================================================

void loop() {

  // ===== SENSOR READ =====
  fsrValue = analogRead(fsrPin);

  // Smooth Filtering
  smoothValue = (smoothValue * 0.85) + (fsrValue * 0.15);

  // ===== LED CONTROL =====
  brightness = map((int)smoothValue, 0, 1023, 0, 255);
  brightness = constrain(brightness, 0, 255);

  analogWrite(ledPin, brightness);

  // ===== SOUND CONTROL =====
  toneValue = map((int)smoothValue, 0, 1023, 120, 2500);

  if (smoothValue > 15) {

    tone(buzzerPin, toneValue);

  } else {

    noTone(buzzerPin);
  }

  // ======================================================
  //                    OLED UI
  // ======================================================

  u8g2.clearBuffer();

  // ===== MAIN BORDER =====
  u8g2.drawRFrame(0, 0, 128, 64, 4);

  // ===== TOP ANIMATION =====
  drawWave();

  // ===== TITLE =====
  u8g2.setFont(u8g2_font_6x13_tf);
  u8g2.drawStr(28, 10, "FORCE PIANO");

  // ======================================================
  //                  PRESSURE PANEL
  // ======================================================

  u8g2.drawRFrame(4, 16, 58, 20, 3);

  u8g2.setFont(u8g2_font_5x8_tf);
  u8g2.drawStr(8, 24, "PRESSURE");

  char pressureText[10];
  sprintf(pressureText, "%d", (int)smoothValue);

  u8g2.setFont(u8g2_font_logisoso16_tf);
  u8g2.drawStr(8, 35, pressureText);

  // ======================================================
  //                    TONE PANEL
  // ======================================================

  u8g2.drawRFrame(66, 16, 58, 20, 3);

  u8g2.setFont(u8g2_font_5x8_tf);
  u8g2.drawStr(86, 24, "TONE");

  char toneText[10];
  sprintf(toneText, "%d", toneValue);

  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(78, 35, toneText);

  // ======================================================
  //                  PRESSURE BAR
  // ======================================================

  int barWidth = map((int)smoothValue, 0, 1023, 0, 116);

  u8g2.drawRFrame(6, 42, 116, 10, 2);

  for (int i = 0; i < barWidth; i += 4) {

    u8g2.drawBox(8 + i, 44, 3, 6);
  }

  // ======================================================
  //                     STATUS BOX
  // ======================================================

  u8g2.drawRFrame(20, 54, 88, 8, 2);

  u8g2.setFont(u8g2_font_5x8_tf);

  if (smoothValue < 80) {

    u8g2.drawStr(42, 61, "STANDBY");

  }
  else if (smoothValue < 300) {

    u8g2.drawStr(34, 61, "LIGHT TOUCH");

  }
  else if (smoothValue < 700) {

    u8g2.drawStr(30, 61, "MEDIUM FORCE");

  }
  else {

    u8g2.drawStr(38, 61, "MAX POWER");
  }

  // ======================================================
  //                RIGHT SIDE VISUALIZER
  // ======================================================

  int visualHeight = map((int)smoothValue, 0, 1023, 0, 28);

  for (int i = 0; i < visualHeight; i += 3) {

    u8g2.drawBox(124, 52 - i, 2, 2);
  }

  // ======================================================
  //                 CENTER REACTOR EFFECT
  // ======================================================

  if (smoothValue > 120) {

    int radius = map((int)smoothValue, 0, 1023, 2, 11);

    u8g2.drawCircle(64, 32, radius, U8G2_DRAW_ALL);
  }

  // ======================================================
  //                 SIGNAL CORNER ICONS
  // ======================================================

  u8g2.drawDisc(118, 6, 1);
  u8g2.drawDisc(122, 6, 1);
  u8g2.drawDisc(126, 6, 1);

  // ======================================================
  //                  SEND TO DISPLAY
  // ======================================================

  u8g2.sendBuffer();

  // Animation Movement
  waveOffset += 3;

  // ======================================================
  //                   SERIAL MONITOR
  // ======================================================

  Serial.print("Pressure: ");
  Serial.print((int)smoothValue);

  Serial.print(" | Tone: ");
  Serial.println(toneValue);

  delay(15);
}