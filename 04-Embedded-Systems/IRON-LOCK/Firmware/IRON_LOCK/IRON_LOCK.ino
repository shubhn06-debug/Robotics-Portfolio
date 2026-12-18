#include <Wire.h>
#include <U8g2lib.h>
#include <Keypad.h>

// =====================================================
// PREMIUM CYBER LOCK SYSTEM
// =====================================================

// OLED
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0);

// =====================================================
// PINS
// =====================================================

const int relayPin = 10;
const int buzzer   = 11;

// =====================================================
// PASSWORD
// =====================================================

String password = "SET_PIN";
String input = "";

int wrongAttempts = 0;

// =====================================================
// KEYPAD
// =====================================================

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3,2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// =====================================================
// TONES
// =====================================================

void toneType() {
  tone(buzzer, 1200, 25);
}

void toneClear() {
  tone(buzzer, 600, 80);
}

void toneSuccess() {
  tone(buzzer, 1000, 80);
  delay(100);
  tone(buzzer, 1600, 120);
  delay(150);
  tone(buzzer, 2200, 150);
}

void toneDenied() {
  tone(buzzer, 250, 180);
  delay(200);
  tone(buzzer, 180, 250);
}

void toneLockdown() {
  tone(buzzer, 120, 300);
}

// =====================================================
// GRID EFFECT
// =====================================================

void drawGrid() {

  for(int x=0; x<128; x+=8) {
    for(int y=0; y<64; y+=8) {
      u8g2.drawPixel(x,y);
    }
  }
}

// =====================================================
// PREMIUM BORDER
// =====================================================

void drawPremiumFrame() {

  u8g2.drawFrame(0,0,128,64);
  u8g2.drawFrame(2,2,124,60);

  // Corner accents
  u8g2.drawLine(0,10,0,0);
  u8g2.drawLine(0,0,10,0);

  u8g2.drawLine(127,10,127,0);
  u8g2.drawLine(117,0,127,0);

  u8g2.drawLine(0,63,10,63);
  u8g2.drawLine(0,53,0,63);

  u8g2.drawLine(127,53,127,63);
  u8g2.drawLine(117,63,127,63);
}

// =====================================================
// LOCK ICON
// =====================================================

void drawLock(bool unlocked) {

  // Body
  u8g2.drawRFrame(46,18,36,28,3);

  // Shackle
  if(unlocked) {
    u8g2.drawCircle(58,15,8);
  } else {
    u8g2.drawCircle(64,15,8);
  }

  // Keyhole
  u8g2.drawDisc(64,30,2);
  u8g2.drawBox(63,30,2,8);
}

// =====================================================
// BOOT SCREEN
// =====================================================

void bootAnimation() {

  for(int i=0;i<=108;i+=3) {

    u8g2.firstPage();

    do {

      drawGrid();
      drawPremiumFrame();

      u8g2.setFont(u8g2_font_6x12_tf);

      u8g2.drawStr(32,18,"IRON LOCK");

      u8g2.setFont(u8g2_font_5x7_tf);

      u8g2.drawStr(26,34,"SECURITY SYSTEM");

      // Loading Bar
      u8g2.drawFrame(10,48,108,10);
      u8g2.drawBox(12,50,i,6);

      // Percent
      char percent[10];
      sprintf(percent,"%d%%", map(i,0,108,0,100));

      u8g2.drawStr(52,44,percent);

    } while(u8g2.nextPage());

    tone(buzzer, 800 + i*4, 8);

    delay(25);
  }

  toneSuccess();

  delay(500);
}

// =====================================================
// MAIN UI
// =====================================================

void drawUI() {

  u8g2.firstPage();

  do {

    drawGrid();

    drawPremiumFrame();

    // Header
    u8g2.setFont(u8g2_font_6x12_tf);

    u8g2.drawStr(18,12,"CYBER SECURITY");

    // Top line
    u8g2.drawLine(10,16,118,16);

    // Lock
    drawLock(false);

    // Password area
    for(int i=0;i<4;i++) {

      int x = 38 + (i*14);

      if(i < input.length()) {

        u8g2.drawDisc(x,57,3);

      } else {

        u8g2.drawCircle(x,57,3);
      }
    }

    // Side bars animation
    for(int i=0;i<64;i+=4) {

      if(millis()/150 % 2 == 0) {

        u8g2.drawPixel(5,i);

      } else {

        u8g2.drawPixel(122,i);
      }
    }

    // Status
    u8g2.setFont(u8g2_font_5x7_tf);

    char txt[20];
    sprintf(txt,"TRIES:%d",wrongAttempts);

    u8g2.drawStr(5,63,txt);

    u8g2.drawStr(90,63,"READY");

  } while(u8g2.nextPage());
}

// =====================================================
// ACCESS GRANTED - ULTRA PREMIUM
// =====================================================

void accessGranted() {

  digitalWrite(relayPin, LOW);

  toneSuccess();

  // =========================================
  // UNLOCK SCAN ANIMATION
  // =========================================

  for(int scan=0; scan<128; scan+=4) {

    u8g2.firstPage();

    do {

      drawGrid();
      drawPremiumFrame();

      // Animated scan line
      u8g2.drawBox(scan,0,4,64);

      // Lock
      drawLock(true);

      // Text
      u8g2.setFont(u8g2_font_6x12_tf);

      u8g2.drawStr(24,56,"ACCESS GRANTED");

    } while(u8g2.nextPage());

    tone(buzzer, 1000 + scan*5, 5);

    delay(18);
  }

  // =========================================
  // CYBER SUCCESS SCREEN
  // =========================================

  for(int pulse=0; pulse<6; pulse++) {

    u8g2.firstPage();

    do {

      drawPremiumFrame();

      // Animated circles
      u8g2.drawCircle(64,28,10 + pulse);
      u8g2.drawCircle(64,28,18 + pulse);

      // Lock
      drawLock(true);

      // Text
      u8g2.setFont(u8g2_font_6x12_tf);

      u8g2.drawStr(18,54,"SYSTEM UNLOCKED");

      // Side indicators
      for(int i=0;i<64;i+=6) {

        if(pulse % 2 == 0) {

          u8g2.drawPixel(4,i);
          u8g2.drawPixel(123,i);

        } else {

          u8g2.drawBox(3,i,2,2);
          u8g2.drawBox(122,i,2,2);
        }
      }

    } while(u8g2.nextPage());

    tone(buzzer, 1500 + pulse*120, 30);

    delay(120);
  }

  // =========================================
  // FINAL SCREEN
  // =========================================

  u8g2.firstPage();

  do {

    drawPremiumFrame();

    // Decorative lines
    u8g2.drawLine(10,18,118,18);
    u8g2.drawLine(10,46,118,46);

    // Lock
    drawLock(true);

    // Welcome text
    u8g2.setFont(u8g2_font_logisoso16_tf);

    u8g2.drawStr(26,40,"WELCOME");

  } while(u8g2.nextPage());

  tone(buzzer,2200,120);

  delay(2500);

  digitalWrite(relayPin, HIGH);

  wrongAttempts = 0;
}

// =====================================================
// ACCESS DENIED
// =====================================================

void accessDenied() {

  wrongAttempts++;

  toneDenied();

  for(int i=0;i<6;i++) {

    int shake = (i%2==0)?2:-2;

    u8g2.firstPage();

    do {

      drawPremiumFrame();

      u8g2.setFont(u8g2_font_6x12_tf);

      u8g2.drawStr(18+shake,26,"ACCESS DENIED");

      u8g2.drawStr(28+shake,48,"TRY AGAIN");

      u8g2.drawRFrame(10+shake,8,108,48,3);

    } while(u8g2.nextPage());

    delay(70);
  }

  delay(500);

  if(wrongAttempts >= 3) {

    lockdownMode();
  }
}

// =====================================================
// LOCKDOWN MODE
// =====================================================

void lockdownMode() {

  for(int i=10;i>0;i--) {

    u8g2.firstPage();

    do {

      drawPremiumFrame();

      // Warning stripes
      for(int x=0;x<128;x+=10) {

        u8g2.drawLine(x,0,x+20,64);
      }

      u8g2.setFont(u8g2_font_6x12_tf);

      u8g2.drawStr(34,16,"LOCKDOWN");

      u8g2.setFont(u8g2_font_fub20_tf);

      char num[5];
      sprintf(num,"%d",i);

      u8g2.drawStr(52,58,num);

    } while(u8g2.nextPage());

    toneLockdown();

    delay(1000);
  }

  wrongAttempts = 0;
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  pinMode(relayPin, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(relayPin, HIGH);

  u8g2.begin();

  bootAnimation();
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  drawUI();

  char key = keypad.getKey();

  if(key) {

    // ENTER
    if(key == '#') {

      if(input == password) {

        accessGranted();

      } else {

        accessDenied();
      }

      input = "";
    }

    // CLEAR
    else if(key == '*') {

      input = "";

      toneClear();
    }

    // STORE INPUT
    else {

      if(input.length() < 4) {

        input += key;

        toneType();
      }
    }
  }
}