#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

const int firePin = 2;

float pitch = 0;
float roll = 0;
float pitchOffset = 0;
float rollOffset = 0;

const float smoothing = 0.15;

void setup() {
  Serial.begin(115200);
  Wire.begin(4, 5);

  pinMode(firePin, INPUT_PULLUP);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) {
      delay(100);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  delay(1000);

  sensors_event_t a, g, temp;

  for (int i = 0; i < 100; i++) {
    mpu.getEvent(&a, &g, &temp);

    pitchOffset += atan2(
      -a.acceleration.x,
      sqrt(a.acceleration.y * a.acceleration.y +
           a.acceleration.z * a.acceleration.z)
    ) * 180.0 / PI;

    rollOffset += atan2(
      a.acceleration.y,
      a.acceleration.z
    ) * 180.0 / PI;

    delay(10);
  }

  pitchOffset /= 100.0;
  rollOffset /= 100.0;
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float rawPitch = atan2(
    -a.acceleration.x,
    sqrt(a.acceleration.y * a.acceleration.y +
         a.acceleration.z * a.acceleration.z)
  ) * 180.0 / PI - pitchOffset;

  float rawRoll = atan2(
    a.acceleration.y,
    a.acceleration.z
  ) * 180.0 / PI - rollOffset;

  pitch += smoothing * (rawPitch - pitch);
  roll += smoothing * (rawRoll - roll);

  Serial.print(pitch, 2);
  Serial.print(",");
  Serial.println(roll, 2);

  // Report the current button state each sample so the browser can
  // start on press, stop on release and recover state after connecting.
  if (digitalRead(firePin) == LOW) {
    Serial.println("FIRE_ON");
  } else {
    Serial.println("FIRE_OFF");
  }

  delay(20);
}
