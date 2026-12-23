/**
 * Project ECHO — V4
 * Wireless Piezoelectric Gesture Controller
 *
 * Author: Gregory Song 
 * Date: December 2026
 * Platform: ESP32
 * Development Environment: Arduino IDE
 * Dependency: NimBLE-Arduino
 *
 * Description:
 * Detects mechanical surface vibrations using a piezoelectric
 * sensor and translates tapping patterns into Bluetooth Low
 * Energy HID media commands.
 *
 * Gesture Mapping:
 *   1 Tap  - Play / Pause
 *   2 Taps - Next Track
 *   3 Taps - Previous Track
 *   4 Taps - Toggle Standby Mode
 *
 * Hardware:
 *   GPIO 4  - Conditioned PZT analog input
 *   GPIO 23 - LED status indicator
 *
 * Revision History:
 *   V1 - Initial sensor acquisition and tap detection
 *   V2 - Multi-tap gesture recognition
 *   V3 - Bluetooth HID media control
 *   V4 - Gesture-controlled standby mode
 */

#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

// Hardware configuration
const int SENSOR_PIN = 4;
const int LED_PIN = 23;

// ==========================================
// Signal detection parameters
// ==========================================

float baseline = 0;              // Resting sensor voltage (mV)
const float threshold = 40;      // Minimum voltage drop (mV)

const unsigned long cooldown = 80;       // Minimum tap interval (ms)
const unsigned long gestureWindow = 350; // Gesture timeout (ms)
const unsigned long ledDuration = 40;     // LED pulse duration (ms)

// Timing variables
unsigned long lastTap = 0;
unsigned long ledStart = 0;

int tapCount = 0;
bool armed = true;

// System state
bool systemEnabled = true;

// Bluetooth objects
NimBLEServer* server;
NimBLEHIDDevice* hid;
NimBLECharacteristic* mediaInput;

// Media commands
const uint8_t PLAY_PAUSE = 0x01;
const uint8_t NEXT_TRACK = 0x02;
const uint8_t PREV_TRACK = 0x04;

// Bluetooth HID media report descriptor
uint8_t reportMap[] = {
  0x05, 0x0C,       // Consumer devices
  0x09, 0x01,       // Consumer control
  0xA1, 0x01,       // Application collection
  0x85, 0x01,       // Report ID 1

  0x15, 0x00,       // Logical minimum
  0x25, 0x01,       // Logical maximum
  0x75, 0x01,       // Report size
  0x95, 0x03,       // Three buttons

  0x09, 0xCD,       // Play/Pause
  0x09, 0xB5,       // Next track
  0x09, 0xB6,       // Previous track
  0x81, 0x02,       // Input

  0x75, 0x05,       // Padding
  0x95, 0x01,
  0x81, 0x03,

  0xC0              // End collection
};

// ==========================================
// Bluetooth initialization
// ==========================================

void setupBluetooth() {

  NimBLEDevice::init("Project ECHO");

  NimBLEDevice::setSecurityAuth(true, false, true);

  server = NimBLEDevice::createServer();
  server->advertiseOnDisconnect(true);

  hid = new NimBLEHIDDevice(server);

  mediaInput = hid->getInputReport(1);

  hid->setManufacturer("Project ECHO");
  hid->setHidInfo(0x00, 0x02);

  hid->getReportMap()->setValue(
    reportMap, sizeof(reportMap)
  );

  uint8_t released = 0;
  mediaInput->setValue(&released, 1);

  server->start();

  NimBLEAdvertising* advertising =
    NimBLEDevice::getAdvertising();

  advertising->setName("Project ECHO");
  advertising->setAppearance(0x03C0);

  advertising->addServiceUUID(
    hid->getHidService()->getUUID()
  );

  advertising->start();

  Serial.println("Bluetooth ready.");
  Serial.println("Pair with Project ECHO.");
}

// ==========================================
// Send Bluetooth media command
// ==========================================

void sendMedia(uint8_t command) {

  if (server->getConnectedCount() == 0) {
    Serial.println("Bluetooth not connected.");
    return;
  }

  // Press media key
  mediaInput->setValue(&command, 1);
  mediaInput->notify();

  delay(30);

  // Release media key
  uint8_t release = 0;

  mediaInput->setValue(&release, 1);
  mediaInput->notify();
}

// ==========================================
// System ON/OFF control
// ==========================================

void toggleSystem() {

  systemEnabled = !systemEnabled;

  if (systemEnabled) {

    Serial.println("FOUR TAPS - SYSTEM ON");

    // Two short LED flashes
    digitalWrite(LED_PIN, HIGH);
    delay(120);
    digitalWrite(LED_PIN, LOW);
    delay(120);
    digitalWrite(LED_PIN, HIGH);
    delay(120);
    digitalWrite(LED_PIN, LOW);

  } else {

    Serial.println("FOUR TAPS - SYSTEM OFF");

    // One long LED flash
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
  }

  // Reset gesture detection
  tapCount = 0;
  armed = false;
  lastTap = millis();
}

// ==========================================
// Gesture recognition
// ==========================================

void processGesture() {

  // Four taps toggle standby mode
  if (tapCount == 4) {
    toggleSystem();
    return;
  }

  // Ignore media commands during standby
  if (!systemEnabled) {

    Serial.println("System in standby");
    tapCount = 0;
    return;
  }

  switch (tapCount) {

    case 1:
      Serial.println("SINGLE TAP - Play/Pause");
      sendMedia(PLAY_PAUSE);
      break;

    case 2:
      Serial.println("DOUBLE TAP - Next Track");
      sendMedia(NEXT_TRACK);
      break;

    case 3:
      Serial.println("TRIPLE TAP - Previous Track");
      sendMedia(PREV_TRACK);
      break;

    default:
      Serial.println("Unrecognized gesture");
      break;
  }

  tapCount = 0;
}

// ==========================================
// Initial setup
// ==========================================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);

  setupBluetooth();

  Serial.println("Calibrating sensor...");

  delay(1000);

  for (int i = 0; i < 1000; i++) {

    baseline += analogReadMilliVolts(SENSOR_PIN);
    delay(1);
  }

  baseline /= 1000;

  Serial.print("Baseline (mV): ");
  Serial.println(baseline);

  Serial.println("ECHO V4 READY!");
  Serial.println("SYSTEM ON");
}

// ==========================================
// Main detection loop
// ==========================================

void loop() {

  float voltage =
    analogReadMilliVolts(SENSOR_PIN);

  float drop = baseline - voltage;

  unsigned long now = millis();

  // Recognize completed gesture
  if (tapCount > 0 &&
      now - lastTap >= gestureWindow) {

    processGesture();
    return;
  }

  // Rearm sensor
  if (drop < threshold / 2) {
    armed = true;
  }

  // Detect tap
  if (armed &&
      drop > threshold &&
      now - lastTap >= cooldown) {

    tapCount++;
    lastTap = now;
    armed = false;

    // Only flash LED during active mode
    if (systemEnabled) {

      digitalWrite(LED_PIN, HIGH);
      ledStart = now;
    }

    Serial.print("Tap registered: ");
    Serial.println(tapCount);
  }

  // Turn LED off
  if (now - ledStart >= ledDuration) {
    digitalWrite(LED_PIN, LOW);
  }

  // Adaptive baseline using an exponential moving average.
  // Update only during low-amplitude fluctuations to reduce
  // the influence of intentional tapping events on calibration.
  if (abs(drop) < threshold) {

    baseline = 0.999 * baseline
             + 0.001 * voltage;
  }
}
