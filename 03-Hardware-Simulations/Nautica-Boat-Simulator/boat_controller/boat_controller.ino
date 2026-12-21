// Save as: boat_controller.ino
// Board: ESP32-C3 Super Mini (USB CDC On Boot: Enabled)

const int PIN_THROTTLE = 0;  // Joystick 1 Y-axis (Forward / Reverse)
const int PIN_STEER    = 1;  // Joystick 2 X-axis (Left / Right)
const int PIN_BTN      = 2;  // Optional Joystick SW button (Camera toggle)

const int DEADZONE = 150;
const float SMOOTH = 0.22f;

float midT = 2048.0f;
float midS = 2048.0f;
float outT = 0.0f;
float outS = 0.0f;
unsigned long lastTx = 0;

float readNormalized(int pin, float mid) {
  float diff = analogRead(pin) - mid;
  if (abs(diff) < DEADZONE) return 0.0f;
  if (diff > 0) {
    return constrain((diff - DEADZONE) / max(100.0f, 4095.0f - mid - DEADZONE), 0.0f, 1.0f);
  }
  return constrain((diff + DEADZONE) / max(100.0f, mid - DEADZONE), -1.0f, 0.0f);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN, INPUT_PULLUP);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // Calibrate resting center on boot (keep sticks centered for 0.5s)
  long sumT = 0, sumS = 0;
  for (int i = 0; i < 40; i++) {
    sumT += analogRead(PIN_THROTTLE);
    sumS += analogRead(PIN_STEER);
    delay(10);
  }
  midT = sumT / 40.0f;
  midS = sumS / 40.0f;
}

void loop() {
  if (millis() - lastTx >= 20) { // 50 Hz
    lastTx = millis();

    float rawT = -readNormalized(PIN_THROTTLE, midT);
    float rawS =  readNormalized(PIN_STEER, midS);

    outT += SMOOTH * (rawT - outT);
    outS += SMOOTH * (rawS - outS);

    if (abs(outT) < 0.01f) outT = 0.0f;
    if (abs(outS) < 0.01f) outS = 0.0f;

    int btn = (digitalRead(PIN_BTN) == LOW) ? 1 : 0;

    // Tagged packet format: T:0.50,S:-0.25,B:0
    Serial.printf("T:%.2f,S:%.2f,B:%d\n", outT, outS, btn);
  }
}
