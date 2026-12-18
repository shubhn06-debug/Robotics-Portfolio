#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <PulseSensorPlayground.h>

// =====================================================
// PREMIUM HEART RATE MONITOR
// OLED + Pulse Sensor + Buzzer + LEDs
// Optimized for Arduino UNO
// =====================================================

// ================= OLED =================
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);

// ================= Pulse Sensor =================
const int PulseWire = A0;
int Threshold = 520;

PulseSensorPlayground pulseSensor;

// ================= Buzzer =================
const int buzzerPin = 3;

// ================= LEDs =================
const int greenLED  = 4;
const int yellowLED = 5;
const int redLED    = 6;

// ================= Variables =================
int bpm = 0;
bool beatDetected = false;

unsigned long beatTime = 0;
bool heartPulse = false;

int scanOffset = 0;

// =====================================================
// HEART ICON
// =====================================================
void drawHeart(int x, int y, bool big)
{
  if(big)
  {
    u8g2.drawDisc(x-4, y-2, 4);
    u8g2.drawDisc(x+4, y-2, 4);
    u8g2.drawTriangle(x-8, y, x+8, y, x, y+10);
  }
  else
  {
    u8g2.drawDisc(x-3, y-2, 3);
    u8g2.drawDisc(x+3, y-2, 3);
    u8g2.drawTriangle(x-6, y, x+6, y, x, y+8);
  }
}

// =====================================================
// ECG GRAPH
// =====================================================
void drawECG()
{
  int baseY = 52;

  for(int x = 0; x < 128; x += 8)
  {
    int pos = (x + scanOffset) % 32;

    if(pos == 0)
    {
      u8g2.drawLine(x, baseY, x+2, baseY-8);
      u8g2.drawLine(x+2, baseY-8, x+4, baseY+5);
      u8g2.drawLine(x+4, baseY+5, x+6, baseY);
    }
    else
    {
      u8g2.drawLine(x, baseY, x+8, baseY);
    }
  }
}

// =====================================================
// STARTUP SOUND
// =====================================================
void startupSound()
{
  tone(buzzerPin, 1200, 100);
  delay(120);

  tone(buzzerPin, 1800, 100);
  delay(120);

  tone(buzzerPin, 2400, 150);
  delay(180);
}

// =====================================================
// LED STARTUP EFFECT
// =====================================================
void ledStartup()
{
  digitalWrite(redLED, HIGH);
  delay(120);

  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, HIGH);
  delay(120);

  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, HIGH);
  delay(120);

  digitalWrite(greenLED, LOW);
}

// =====================================================
// SETUP
// =====================================================
void setup()
{
  Serial.begin(115200);

  u8g2.begin();

  // ================= Pin Modes =================
  pinMode(buzzerPin, OUTPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  // ================= Pulse Sensor =================
  pulseSensor.analogInput(PulseWire);
  pulseSensor.setThreshold(Threshold);
  pulseSensor.begin();

  // ================= OLED Boot Animation =================
  for(int i=0; i<2; i++)
  {
    u8g2.firstPage();

    do
    {
      u8g2.drawRFrame(10, 8, 108, 48, 6);

      u8g2.setFont(u8g2_font_7x14_tf);
      u8g2.drawStr(20, 28, "HEALTH SCAN");

      drawHeart(64, 42, true);

    }
    while(u8g2.nextPage());

    delay(250);

    u8g2.clearDisplay();

    delay(120);
  }

  ledStartup();
  startupSound();
}

// =====================================================
// LOOP
// =====================================================
void loop()
{
  beatDetected = pulseSensor.sawStartOfBeat();

  // ===================================================
  // HEART DETECTED
  // ===================================================
  if(beatDetected)
  {
    bpm = pulseSensor.getBeatsPerMinute();

    Serial.print("BPM: ");
    Serial.println(bpm);

    // ================= Turn OFF LEDs =================
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    // ================= Smart Status =================
    if(bpm > 100)
    {
      digitalWrite(redLED, HIGH);
      tone(buzzerPin, 2500, 60);
    }
    else if(bpm < 60)
    {
      digitalWrite(yellowLED, HIGH);
      tone(buzzerPin, 1200, 80);
    }
    else
    {
      digitalWrite(greenLED, HIGH);
      tone(buzzerPin, 1800, 40);
    }

    beatTime = millis();
    heartPulse = true;
  }

  // ===================================================
  // HEART ANIMATION TIMING
  // ===================================================
  if(millis() - beatTime > 120)
  {
    heartPulse = false;
  }

  scanOffset++;

  // ===================================================
  // OLED DISPLAY
  // ===================================================
  u8g2.firstPage();

  do
  {
    // ================= OUTER FRAME =================
    u8g2.drawRFrame(0, 0, 128, 64, 5);

    // ================= HEADER =================
    u8g2.drawBox(0, 0, 128, 11);

    u8g2.setDrawColor(0);

    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawStr(28, 8, "LIVE HEART RATE");

    u8g2.setDrawColor(1);

    // ================= SIGNAL ANIMATION =================
    u8g2.drawFrame(5, 15, 20, 10);

    for(int i=0; i<4; i++)
    {
      int h = (millis()/120 + i) % 5;

      u8g2.drawBox(8 + i*4, 22-h, 2, h);
    }

    // ================= BPM VALUE =================
    u8g2.setFont(u8g2_font_logisoso20_tf);

    char bpmText[5];
    sprintf(bpmText, "%d", bpm);

    if(bpm < 10)
      u8g2.drawStr(44, 38, bpmText);
    else if(bpm < 100)
      u8g2.drawStr(32, 38, bpmText);
    else
      u8g2.drawStr(20, 38, bpmText);

    // ================= BPM LABEL =================
    u8g2.setFont(u8g2_font_6x12_tf);
    u8g2.drawStr(92, 28, "BPM");

    // ================= HEART ICON =================
    drawHeart(103, 44, heartPulse);

    // ================= ECG GRAPH =================
    drawECG();

    // ================= STATUS =================
    u8g2.setFont(u8g2_font_5x7_tf);

    if(bpm > 45 && bpm < 160)
    {
      if(bpm > 100)
      {
        u8g2.drawStr(8, 61, "STATUS: HIGH");
      }
      else if(bpm < 60)
      {
        u8g2.drawStr(10, 61, "STATUS: LOW");
      }
      else
      {
        u8g2.drawStr(8, 61, "STATUS: NORMAL");
      }
    }
    else
    {
      u8g2.drawStr(18, 61, "PLACE FINGER...");
    }

  }
  while(u8g2.nextPage());

  delay(20);
}