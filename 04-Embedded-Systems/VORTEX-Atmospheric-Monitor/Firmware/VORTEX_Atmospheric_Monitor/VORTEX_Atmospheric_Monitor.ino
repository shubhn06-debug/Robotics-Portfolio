#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP085.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_BMP085 bmp;

int pressureHistory[64]; // Buffer for the graph

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  bmp.begin();
  for(int i=0; i<64; i++) pressureHistory[i] = 0; // Initialize graph
}

void drawProUI() {
  float temp = bmp.readTemperature();
  int32_t press = bmp.readPressure() / 100;
  float alt = bmp.readAltitude();

  display.clearDisplay();

  // --- 1. INVERTED HEADER ---
  display.fillRect(0, 0, 128, 12, WHITE);
  display.setTextColor(BLACK);
  display.setCursor(4, 2);
  display.print("VORTEX SYSTEMS");
  display.setCursor(100, 2);
  display.print("v2");

  // --- 2. LIVE GRAPH (LEFT SIDE) ---
  display.setTextColor(WHITE);
  display.drawRect(0, 16, 66, 32, WHITE); // Graph box
  // Shift and update graph data
  for (int i = 0; i < 63; i++) pressureHistory[i] = pressureHistory[i+1];
  pressureHistory[63] = map(press, 950, 1050, 30, 0); // Map hPa to pixel height
  
  for (int i = 0; i < 63; i++) {
    display.drawLine(i+1, 17+pressureHistory[i], i+2, 17+pressureHistory[i+1], WHITE);
  }

  // --- 3. NUMERIC DATA (RIGHT SIDE) ---
  display.setTextSize(1);
  display.setCursor(72, 18); display.print("PRESS");
  display.setCursor(72, 28); display.setTextSize(2); display.print(press);
  
  display.setTextSize(1);
  display.setCursor(72, 48); display.print("ALT:");
  display.print((int)alt); display.print("m");

  // --- 4. BOTTOM STATUS BAR ---
  display.drawFastHLine(0, 54, 128, WHITE);
  display.setCursor(0, 57);
  display.print("TEMP: "); display.print(temp, 1); display.print("C");
  
  // Pulsing Heartbeat Icon
  if((millis() / 500) % 2 == 0) {
    display.fillCircle(120, 59, 2, WHITE);
  }

  display.display();
}

void loop() {
  drawProUI();
  delay(100); // Fast refresh for the graph
}
