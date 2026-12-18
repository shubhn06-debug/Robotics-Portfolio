#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

// Pin 2-6 (Left side), Pin 7-11 (Right side)
int leftLeds[] = {6, 5, 4, 3, 2};   
int rightLeds[] = {7, 8, 9, 10, 11}; 

void setup() {
  Serial.begin(115200);
  if (!mpu.begin()) {
    while (1) yield();
  }

  // Set all pins 2 through 11 as OUTPUT
  for (int i = 2; i <= 11; i++) {
    pinMode(i, OUTPUT);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float tilt = a.acceleration.y;

  // Turn all LEDs off at the start of every loop
  for (int i = 2; i <= 11; i++) {
    digitalWrite(i, LOW);
  }

  // Tilt Right (Positive Y) - LEDs 7 to 11
  if (tilt > 1.0) digitalWrite(rightLeds[0], HIGH);
  if (tilt > 3.0) digitalWrite(rightLeds[1], HIGH);
  if (tilt > 5.0) digitalWrite(rightLeds[2], HIGH);
  if (tilt > 7.0) digitalWrite(rightLeds[3], HIGH);
  if (tilt > 9.0) digitalWrite(rightLeds[4], HIGH);

  // Tilt Left (Negative Y) - LEDs 6 to 2
  if (tilt < -1.0) digitalWrite(leftLeds[0], HIGH);
  if (tilt < -3.0) digitalWrite(leftLeds[1], HIGH);
  if (tilt < -5.0) digitalWrite(leftLeds[2], HIGH);
  if (tilt < -7.0) digitalWrite(leftLeds[3], HIGH);
  if (tilt < -9.0) digitalWrite(leftLeds[4], HIGH);

  delay(20); 
}