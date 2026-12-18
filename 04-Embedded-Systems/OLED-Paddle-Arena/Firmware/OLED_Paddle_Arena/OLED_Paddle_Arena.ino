// ======================================================
//         PREMIUM PONG GAME FOR ARDUINO UNO
// ======================================================
// COMPONENTS:
// Arduino UNO
// 1.3" OLED Display
// Joystick Module
// Buzzer
//
// FEATURES:
// ✅ Smooth Gameplay
// ✅ Premium UI
// ✅ Animated Start Screen
// ✅ Game Over Screen
// ✅ Restart With Joystick
// ✅ Buzzer Sounds
// ✅ Smart AI
// ✅ Optimized For Arduino UNO
// ======================================================

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// ======================================================
// OLED DISPLAY
// ======================================================

// SH1106 DISPLAY
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);

// IF DISPLAY IS BLANK USE THIS:
// U8G2_SSD1306_128X64_NONAME_1_HW_I2C

// ======================================================
// PINS
// ======================================================

#define JOY_Y A1
#define BUZZER 11

// ======================================================
// SCREEN
// ======================================================

const int SCREEN_W = 128;
const int SCREEN_H = 64;

// ======================================================
// GAME SETTINGS
// ======================================================

const int paddleW = 4;
const int paddleH = 16;

const int playerX = 5;
const int aiX = 119;

const int WIN_SCORE = 5;

// ======================================================
// PLAYER + AI
// ======================================================

float playerY = 24;
float aiY = 24;

// ======================================================
// BALL
// ======================================================

float ballX = 64;
float ballY = 32;

float ballSpeedX = 2.0;
float ballSpeedY = 1.5;

// Ball trail
float oldBallX = 64;
float oldBallY = 32;

// ======================================================
// SCORE
// ======================================================

int playerScore = 0;
int aiScore = 0;

// ======================================================
// GAME STATE
// ======================================================

bool gameStarted = false;
bool gameOver = false;
bool playerWin = false;

// ======================================================
// TIMERS
// ======================================================

unsigned long ballTimer = 0;
unsigned long paddleTimer = 0;
unsigned long menuTimer = 0;

const int BALL_DELAY = 10;
const int PADDLE_DELAY = 12;

// ======================================================
// START SCREEN ANIMATION
// ======================================================

int menuBallX = 20;
int menuDir = 2;

// ======================================================
// BUZZER
// ======================================================

void beep(int freq, int duration)
{
  tone(BUZZER, freq, duration);
}

// ======================================================
// SOUNDS
// ======================================================

void startupSound()
{
  beep(900, 60);
  delay(70);

  beep(1300, 60);
  delay(70);

  beep(1800, 100);
}

void hitSound()
{
  beep(2500, 12);
}

void wallSound()
{
  beep(1700, 8);
}

void scoreSound()
{
  beep(3000, 80);
}

void winSound()
{
  for (int i = 0; i < 4; i++)
  {
    beep(1500 + i * 300, 80);
    delay(90);
  }
}

void loseSound()
{
  beep(1000, 120);
  delay(140);

  beep(700, 180);
}

// ======================================================
// RESET GAME
// ======================================================

void resetGame()
{
  playerScore = 0;
  aiScore = 0;

  playerY = 24;
  aiY = 24;

  ballX = 64;
  ballY = 32;

  ballSpeedX = 2.0;
  ballSpeedY = 1.5;

  gameStarted = false;
  gameOver = false;
}

// ======================================================
// RESET BALL
// ======================================================

void resetBall()
{
  ballX = 64;
  ballY = random(10, 54);

  if (random(0, 2))
    ballSpeedX = 2.0;
  else
    ballSpeedX = -2.0;

  ballSpeedY = random(-15, 15) / 10.0;
}

// ======================================================
// DRAW BORDER
// ======================================================

void drawBorder()
{
  u8g2.drawRFrame(0, 0, 128, 64, 3);

  // Corner dots
  u8g2.drawPixel(3, 3);
  u8g2.drawPixel(124, 3);

  u8g2.drawPixel(3, 60);
  u8g2.drawPixel(124, 60);

  // Animated center line
  for (int i = 0; i < 64; i += 6)
  {
    if ((millis() / 150) % 2)
      u8g2.drawBox(63, i, 2, 3);
  }
}

// ======================================================
// START SCREEN
// ======================================================

void drawStartScreen()
{
  if (millis() - menuTimer > 25)
  {
    menuTimer = millis();

    menuBallX += menuDir;

    if (menuBallX > 108 || menuBallX < 20)
    {
      menuDir = -menuDir;
    }
  }

  u8g2.firstPage();

  do
  {
    drawBorder();

    // Side paddles
    u8g2.drawRBox(8, 18, 5, 28, 2);
    u8g2.drawRBox(115, 18, 5, 28, 2);

    // Animated ball
    u8g2.drawDisc(menuBallX, 32, 3);

    // Title
    u8g2.setFont(u8g2_font_10x20_tf);
    u8g2.drawStr(22, 28, "PONG");

    // Underline
    u8g2.drawLine(20, 36, 108, 36);

    // Blinking text
    u8g2.setFont(u8g2_font_6x12_tf);

    if ((millis() / 400) % 2)
    {
      u8g2.drawStr(16, 56, "MOVE JOYSTICK");
    }

  } while (u8g2.nextPage());
}

// ======================================================
// GAME OVER SCREEN
// ======================================================

void drawGameOver()
{
  u8g2.firstPage();

  do
  {
    drawBorder();

    if (playerWin)
    {
      u8g2.setFont(u8g2_font_9x15_tf);
      u8g2.drawStr(18, 24, "YOU WIN!");

      // Trophy
      u8g2.drawCircle(64, 40, 8);
      u8g2.drawLine(60, 48, 68, 48);
      u8g2.drawLine(64, 48, 64, 56);
    }
    else
    {
      u8g2.setFont(u8g2_font_9x15_tf);
      u8g2.drawStr(14, 24, "YOU LOSE");

      // Sad face
      u8g2.drawCircle(64, 40, 8);

      u8g2.drawDisc(61, 38, 1);
      u8g2.drawDisc(67, 38, 1);

      u8g2.drawLine(61, 45, 67, 45);
    }

    // Score
    char scoreText[20];

    sprintf(scoreText, "%d : %d", playerScore, aiScore);

    u8g2.setFont(u8g2_font_7x14_tf);
    u8g2.drawStr(48, 62, scoreText);

    // Restart text
    if ((millis() / 350) % 2)
    {
      u8g2.setFont(u8g2_font_5x8_tf);
      u8g2.drawStr(15, 54, "MOVE TO RESTART");
    }

  } while (u8g2.nextPage());

  // Restart
  int joy = analogRead(JOY_Y);

  if (joy < 450 || joy > 570)
  {
    beep(2500, 100);

    delay(250);

    resetGame();
  }
}

// ======================================================
// SETUP
// ======================================================

void setup()
{
  pinMode(BUZZER, OUTPUT);

  u8g2.begin();

  randomSeed(analogRead(A0));

  startupSound();
}

// ======================================================
// LOOP
// ======================================================

void loop()
{
  // ====================================================
  // START SCREEN
  // ====================================================

  if (!gameStarted)
  {
    drawStartScreen();

    int joy = analogRead(JOY_Y);

    if (joy < 450 || joy > 570)
    {
      gameStarted = true;

      beep(2600, 100);

      delay(200);
    }

    return;
  }

  // ====================================================
  // GAME OVER
  // ====================================================

  if (gameOver)
  {
    drawGameOver();
    return;
  }

  unsigned long currentTime = millis();

  // ====================================================
  // PLAYER CONTROL
  // ====================================================

  if (currentTime - paddleTimer > PADDLE_DELAY)
  {
    paddleTimer = currentTime;

    int joy = analogRead(JOY_Y);

    if (joy < 450)
      playerY -= 2.5;

    else if (joy > 570)
      playerY += 2.5;

    playerY = constrain(playerY, 2, 46);

    // Smart AI
    float aiCenter = aiY + paddleH / 2;

    if (ballY > aiCenter)
      aiY += 1.8;

    if (ballY < aiCenter)
      aiY -= 1.8;

    aiY = constrain(aiY, 2, 46);
  }

  // ====================================================
  // BALL UPDATE
  // ====================================================

  if (currentTime - ballTimer > BALL_DELAY)
  {
    ballTimer = currentTime;

    oldBallX = ballX;
    oldBallY = ballY;

    ballX += ballSpeedX;
    ballY += ballSpeedY;

    // Wall collision
    if (ballY <= 2 || ballY >= 61)
    {
      ballSpeedY *= -1;

      wallSound();
    }

    // Player collision
    if (ballX <= playerX + paddleW &&
        ballY >= playerY &&
        ballY <= playerY + paddleH)
    {
      ballSpeedX *= -1.05;

      float hitPos = (ballY - playerY) / paddleH;

      ballSpeedY = (hitPos - 0.5) * 5;

      ballX = playerX + paddleW + 1;

      hitSound();
    }

    // AI collision
    if (ballX >= aiX - 1 &&
        ballY >= aiY &&
        ballY <= aiY + paddleH)
    {
      ballSpeedX *= -1.05;

      float hitPos = (ballY - aiY) / paddleH;

      ballSpeedY = (hitPos - 0.5) * 5;

      ballX = aiX - 2;

      hitSound();
    }

    // AI score
    if (ballX < 0)
    {
      aiScore++;

      scoreSound();

      resetBall();
    }

    // Player score
    if (ballX > 128)
    {
      playerScore++;

      scoreSound();

      resetBall();
    }

    // Win check
    if (playerScore >= WIN_SCORE)
    {
      playerWin = true;
      gameOver = true;

      winSound();
    }

    if (aiScore >= WIN_SCORE)
    {
      playerWin = false;
      gameOver = true;

      loseSound();
    }
  }

  // ====================================================
  // DRAW GAME
  // ====================================================

  u8g2.firstPage();

  do
  {
    drawBorder();

    // Score HUD
    u8g2.drawRFrame(39, 0, 50, 15, 3);

    u8g2.drawLine(64, 0, 64, 14);

    u8g2.setFont(u8g2_font_7x14_tf);

    u8g2.setCursor(48, 12);
    u8g2.print(playerScore);

    u8g2.setCursor(74, 12);
    u8g2.print(aiScore);

    // Player paddle
    u8g2.drawRBox(playerX, playerY, paddleW, paddleH, 2);

    // AI paddle
    u8g2.drawRBox(aiX, aiY, paddleW, paddleH, 2);

    // Ball trail
    u8g2.drawPixel(oldBallX, oldBallY);

    // Ball
    u8g2.drawDisc(ballX, ballY, 2);

  } while (u8g2.nextPage());
}