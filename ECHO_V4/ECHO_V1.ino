// Project ECHO V2 - Gesture Recognition

const int SENSOR_PIN = 4;
const int LED_PIN = 23;

float baseline = 0; 
const float threshold = 40;

const unsigned long cooldown = 80;
const unsigned long gestureWindow = 350;
const unsigned long ledDuration = 40;

unsigned long lastTap = 0;
unsigned long ledStart = 0;

int tapCount = 0;
bool armed = true;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);

  Serial.println("Calibrating...");
  delay(1000);

  for (int i = 0; i < 1000; i++) {
    baseline += analogReadMilliVolts(SENSOR_PIN);
    delay(1);
  }

  baseline /= 1000;

  Serial.print("Baseline (mV): ");
  Serial.println(baseline);
  Serial.println("ECHO V2 Ready!");
}

void loop() {
  float voltage = analogReadMilliVolts(SENSOR_PIN);
  float drop = baseline - voltage;

  unsigned long now = millis();

  // Classify completed gesture
  if (tapCount > 0 && now - lastTap >= gestureWindow) {

    switch (tapCount) {
      case 1:
        Serial.println("SINGLE TAP - Play/Pause");
        break;

      case 2:
        Serial.println("DOUBLE TAP - Next Track");
        break;

      case 3:
        Serial.println("TRIPLE TAP - Previous Track");
        break;

      default:
        Serial.println("Unrecognized gesture");
        break;
    }

    tapCount = 0;
  }

  // Rearm after signal recovers
  if (drop < threshold / 2) {
    armed = true;
  }

  // Detect individual taps
  if (armed && drop > threshold &&
      now - lastTap >= cooldown) {

    tapCount++;
    lastTap = now;
    armed = false;

    digitalWrite(LED_PIN, HIGH);
    ledStart = now;

    Serial.print("Tap registered: ");
    Serial.println(tapCount);
  }

  // Turn LED off
  if (now - ledStart >= ledDuration) {
    digitalWrite(LED_PIN, LOW);
  }

  // Track slow baseline changes
  if (abs(drop) < threshold) {
    baseline = 0.999 * baseline + 0.001 * voltage;
  }
}
