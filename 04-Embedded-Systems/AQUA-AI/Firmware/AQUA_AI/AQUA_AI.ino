#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <math.h>

// OLED
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Pins
const int waterSensor = A0;

const int redLED = 3;
const int yellowLED = 4;
const int greenLED = 5;

const int buzzer = 6;

// Variables
int sensorValue;
int waterPercent;

int waveOffset = 0;
int radarAngle = 0;

unsigned long animTimer = 0;

// Mini graph
int graphData[32];

// ================= STARTUP =================
void startup()
{
  for (int i = 0; i <= 128; i += 4)
  {
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_logisoso18_tf);
    u8g2.drawStr(8, 28, "AQUA AI");

    u8g2.drawFrame(8, 42, 112, 10);
    u8g2.drawBox(10, 44, i - 12, 6);

    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.drawStr(24, 60, "INITIALIZING CORE");

    u8g2.sendBuffer();

    delay(25);
  }
}

// ================= ALERT SYSTEM =================
void alerts()
{
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);

  noTone(buzzer);

  if (waterPercent < 25)
  {
    digitalWrite(redLED, HIGH);

    if (millis() % 500 < 80)
      tone(buzzer, 1400);
  }
  else if (waterPercent < 70)
  {
    digitalWrite(yellowLED, HIGH);
  }
  else
  {
    digitalWrite(greenLED, HIGH);

    if (millis() % 1000 < 50)
      tone(buzzer, 2200);
  }
}

// ================= WATER TANK =================
void drawTank()
{
  int x = 4;
  int y = 16;
  int w = 30;
  int h = 44;

  // Outer Frame
  u8g2.drawRFrame(x, y, w, h, 2);

  // Cap
  u8g2.drawBox(x + 9, y - 4, 12, 4);

  // Fill
  int fill = map(waterPercent, 0, 100, 0, h - 4);

  u8g2.drawBox(x + 2, y + h - fill - 2, w - 4, fill);

  // Dual animated waves
  int waveY = y + h - fill - 2;

  for (int i = 0; i < w - 4; i++)
  {
    int wave1 = sin((i + waveOffset) * 0.4) * 2;
    int wave2 = cos((i + waveOffset) * 0.3) * 1;

    u8g2.drawPixel(x + 2 + i, waveY + wave1);
    u8g2.drawPixel(x + 2 + i, waveY + wave2);
  }

  // Reflection line
  u8g2.drawLine(x + 5, y + 5, x + 5, y + h - 5);
}

// ================= RADAR =================
void drawRadar()
{
  int cx = 100;
  int cy = 23;
  int r = 18;

  // Radar rings
  u8g2.drawCircle(cx, cy, r);
  u8g2.drawCircle(cx, cy, r - 6);
  u8g2.drawCircle(cx, cy, r - 12);

  // Crosshair
  u8g2.drawLine(cx - r, cy, cx + r, cy);
  u8g2.drawLine(cx, cy - r, cx, cy + r);

  // Rotating scan
  float rad = radarAngle * 3.14159 / 180;

  int x2 = cx + cos(rad) * r;
  int y2 = cy + sin(rad) * r;

  u8g2.drawLine(cx, cy, x2, y2);

  radarAngle += 8;

  if (radarAngle >= 360)
    radarAngle = 0;
}

// ================= LIVE GRAPH =================
void drawGraph()
{
  int gx = 40;
  int gy = 52;

  // Shift graph
  for (int i = 0; i < 31; i++)
  {
    graphData[i] = graphData[i + 1];
  }

  graphData[31] = map(waterPercent, 0, 100, 0, 10);

  // Draw graph
  for (int i = 0; i < 31; i++)
  {
    int y1 = gy - graphData[i];
    int y2 = gy - graphData[i + 1];

    u8g2.drawLine(gx + i * 2, y1, gx + (i + 1) * 2, y2);
  }

  // Border
  u8g2.drawFrame(gx - 2, gy - 12, 66, 14);
}

// ================= STATUS PANEL =================
void drawStatus()
{
  u8g2.setFont(u8g2_font_5x8_tf);

  if (waterPercent < 25)
  {
    if (millis() % 300 < 150)
      u8g2.drawStr(44, 38, "WARNING LOW");
  }
  else if (waterPercent < 70)
  {
    u8g2.drawStr(52, 38, "STABLE");
  }
  else
  {
    u8g2.drawStr(58, 38, "FULL");
  }
}

// ================= MAIN =================
void setup()
{
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  u8g2.begin();

  startup();

  // Initialize graph
  for (int i = 0; i < 32; i++)
  {
    graphData[i] = 0;
  }
}

void loop()
{
  sensorValue = analogRead(waterSensor);

  waterPercent = map(sensorValue, 0, 700, 0, 100);

  waterPercent = constrain(waterPercent, 0, 100);

  alerts();

  // Animation timing
  if (millis() - animTimer > 50)
  {
    waveOffset++;
    animTimer = millis();
  }

  // ================= UI =================
  u8g2.clearBuffer();

  // Outer HUD Border
  u8g2.drawFrame(0, 0, 128, 64);

  // Top Bar
  u8g2.drawBox(0, 0, 128, 10);

  u8g2.setDrawColor(0);
  u8g2.setFont(u8g2_font_5x8_tf);
  u8g2.drawStr(28, 8, "AQUA AI CONTROL");
  u8g2.setDrawColor(1);

  // Decorative HUD lines
  u8g2.drawLine(0, 12, 20, 12);
  u8g2.drawLine(108, 12, 127, 12);

  // Tank
  drawTank();

  // Radar
  drawRadar();

  // Big Percentage
  u8g2.setFont(u8g2_font_logisoso16_tf);

  char txt[10];
  sprintf(txt, "%d%%", waterPercent);

  u8g2.drawStr(42, 28, txt);

  // Status
  drawStatus();

  // Graph
  drawGraph();

  // Sensor label
  u8g2.setFont(u8g2_font_4x6_tf);
  u8g2.drawStr(82, 60, "LIVE SENSOR");

  // Flashing danger corners
  if (waterPercent < 25 && millis() % 300 < 150)
  {
    u8g2.drawBox(0, 0, 6, 6);
    u8g2.drawBox(122, 0, 6, 6);
    u8g2.drawBox(0, 58, 6, 6);
    u8g2.drawBox(122, 58, 6, 6);
  }

  u8g2.sendBuffer();

  delay(30);
}