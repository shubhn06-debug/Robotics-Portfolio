#include <Wire.h>
#include <U8g2lib.h>

// ================= OLED SETUP =================
// 1.3 inch SH1106 OLED
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// ================= PINS =================
int irSensor = 2;
int relay = 8;

// ================= VARIABLES =================
unsigned long lastDetection = 0;

bool detected = false;

void setup() {

  pinMode(irSensor, INPUT);
  pinMode(relay, OUTPUT);

  // Relay OFF initially
  digitalWrite(relay, HIGH);

  // OLED Start
  u8g2.begin();

  // Startup Animation
  startupAnimation();
}

// =================================================
// ================= MAIN LOOP =====================
// =================================================
void loop() {

  int sensorValue = digitalRead(irSensor);

  // ================= PERSON DETECTED =================
  if(sensorValue == LOW) {

    lastDetection = millis();

    if(!detected) {

      detected = true;

      // Relay ON
      digitalWrite(relay, LOW);

      detectedScreen();
    }
  }

  // ================= NO PERSON =================
  if(millis() - lastDetection > 10000) {

    if(detected) {

      detected = false;

      // Relay OFF
      digitalWrite(relay, HIGH);

      idleScreen();
    }
  }

  // Animated Waves
  if(detected) {
    waveAnimation();
  }
}

// =================================================
// ================= STARTUP SCREEN =================
// =================================================
void startupAnimation() {

  for(int i = 0; i < 128; i += 4) {

    u8g2.clearBuffer();

    u8g2.drawFrame(0, 0, 128, 64);

    // Loading Bar Border
    u8g2.drawFrame(14, 42, 100, 10);

    // Loading Fill
    u8g2.drawBox(16, 44, i * 0.75, 6);

    // Title
    u8g2.setFont(u8g2_font_logisoso18_tr);
    u8g2.drawStr(18, 25, "SMART");

    u8g2.setFont(u8g2_font_7x14_tr);
    u8g2.drawStr(28, 38, "ROOM LIGHT");

    u8g2.sendBuffer();

    delay(40);
  }

  delay(800);

  idleScreen();
}

// =================================================
// ================= IDLE SCREEN ====================
// =================================================
void idleScreen() {

  u8g2.clearBuffer();

  // Outer Border
  u8g2.drawRFrame(0, 0, 128, 64, 5);

  // Header Line
  u8g2.drawLine(0, 16, 128, 16);

  // Title
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(30, 12, "SMART SYSTEM");

  // Main Text
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(18, 32, "ROOM EMPTY");

  // Light OFF
  u8g2.setFont(u8g2_font_7x14_tr);
  u8g2.drawStr(26, 52, "LIGHT OFF");

  // OFF Bulb Icon
  drawBulbOff();

  u8g2.sendBuffer();
}

// =================================================
// ================= DETECTED SCREEN ===============
// =================================================
void detectedScreen() {

  u8g2.clearBuffer();

  // Outer Border
  u8g2.drawRFrame(0, 0, 128, 64, 5);

  // Header Line
  u8g2.drawLine(0, 16, 128, 16);

  // Header
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(18, 12, "MOTION DETECTED");

  // Welcome Text
  u8g2.setFont(u8g2_font_logisoso16_tr);
  u8g2.drawStr(18, 38, "WELCOME");

  // Light ON
  u8g2.setFont(u8g2_font_7x14_tr);
  u8g2.drawStr(30, 56, "LIGHT ON");

  // Bulb ON
  drawBulbOn();

  u8g2.sendBuffer();
}

// =================================================
// ================= BULB ON ICON ==================
// =================================================
void drawBulbOn() {

  // Bulb
  u8g2.drawCircle(110, 40, 8);

  // Base
  u8g2.drawBox(107, 48, 6, 4);

  // Rays
  u8g2.drawLine(110, 24, 110, 18);
  u8g2.drawLine(98, 30, 94, 26);
  u8g2.drawLine(122, 30, 126, 26);
  u8g2.drawLine(98, 50, 94, 54);
  u8g2.drawLine(122, 50, 126, 54);
}

// =================================================
// ================= BULB OFF ICON =================
// =================================================
void drawBulbOff() {

  // Bulb
  u8g2.drawCircle(110, 40, 8);

  // Base
  u8g2.drawBox(107, 48, 6, 4);

  // Cross
  u8g2.drawLine(102, 32, 118, 48);
  u8g2.drawLine(118, 32, 102, 48);
}

// =================================================
// ================= WAVE ANIMATION ================
// =================================================
void waveAnimation() {

  static int wave = 0;

  u8g2.drawCircle(15, 52, wave);
  u8g2.drawCircle(15, 52, wave + 4);

  u8g2.sendBuffer();

  wave++;

  if(wave > 8) {
    wave = 0;
    detectedScreen();
  }

  delay(120);
}