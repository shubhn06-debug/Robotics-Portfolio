const int fsrPin = A0;   // FSR connected to A0
const int ledPin = 9;    // LED connected to PWM pin 9

int fsrValue = 0;
int brightness = 0;

void setup() {

  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);

  Serial.println("Force Sensor LED Project");
}

void loop() {

  // Read FSR value
  fsrValue = analogRead(fsrPin);

  // Convert FSR value to LED brightness
  brightness = map(fsrValue, 0, 1023, 0, 255);

  // Keep brightness within limits
  brightness = constrain(brightness, 0, 255);

  // Set LED brightness
  analogWrite(ledPin, brightness);

  // Show values in Serial Monitor
  Serial.print("Force: ");
  Serial.print(fsrValue);

  Serial.print("  Brightness: ");
  Serial.println(brightness);

  delay(20);
}