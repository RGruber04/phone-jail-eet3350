// Initializes the load cell and servo, detects phone presence,
// and controls the locking and unlocking of the latch.

#include "hardware.h"
#include <HX711.h>
#include <Servo.h>

HX711 scale;
Servo latch;

// Pin connections
const int dtPin = 4;
const int sckPin = 7;
const int servoPin = 9;
// Load cell settings
const float calibrationFactor = 420.0;
const float threshold = 0.1;
unsigned long detectionStart = 0;
bool detecting = false;
bool detected = false;

// Sets up the load cell and servo
void setupSensors() {
  latch.attach(servoPin);
  unlockLatch();

  scale.begin(dtPin, sckPin);
  scale.set_scale(calibrationFactor);
  scale.tare();
}

// Checks if a phone is inside the box
bool phoneDetected() {
  // Checks if the load cell is ready
  if (!scale.is_ready()) {
    return detected;
  }

  float weight = scale.get_units(1);

  // Checks if the weight is above 100 grams
  if (weight > threshold) {
    if (!detecting) {
      detectionStart = millis();
      detecting = true;
    }

    // Confirm the phone after 0.5 seconds
    if (millis() - detectionStart >= 500) {
      detected = true;
    }
  } else {
    // Resets when the phone is removed
    detecting = false;
    detected = false;
  }

  return detected;
}

// Locks the box
void lockLatch() {
  latch.write(90);
}
// Unlocks the box
void unlockLatch() {
  latch.write(0);
}
