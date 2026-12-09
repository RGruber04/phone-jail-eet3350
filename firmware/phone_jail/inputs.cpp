#include "inputs.h"

void setupInputs() {
  pinMode(START_PIN, INPUT_PULLUP);
  pinMode(EMERGENCY_PIN, INPUT_PULLUP);
}

// ---------- Start button: debounced tap ----------

const unsigned long DEBOUNCE_MS = 30;

int startLastReading = HIGH;          // raw reading on the previous pass
int startStableState = HIGH;          // reading that has held steady for DEBOUNCE_MS
unsigned long startLastChange = 0;    // when the raw reading last changed

bool checkStartTap() {
  int reading = digitalRead(START_PIN);

  // Any change restarts the debounce timer
  if (reading != startLastReading) {
    startLastChange = millis();
    startLastReading = reading;
  }

  // Accept the new reading only once it has stayed the same for 30 ms
  if (millis() - startLastChange >= DEBOUNCE_MS && reading != startStableState) {
    startStableState = reading;
    if (startStableState == LOW) {
      return true;  // the button just went down
    }
  }

  return false;
}

// ---------- Emergency button: 5-second hold (Ryan's tested version) ----------

unsigned long emergencyStartTime = 0;
bool emergencyHolding = false;
bool emergencyFired = false;

// Check if the button is held for 5 seconds
bool checkEmergencyHold() {
  if (digitalRead(EMERGENCY_PIN) == LOW) {
    // Start the timer when the button is pressed
    if (!emergencyHolding) {
      emergencyStartTime = millis();
      emergencyHolding = true;
    }

    // Return true once after 5 seconds
    if (!emergencyFired && millis() - emergencyStartTime >= 5000) {
      emergencyFired = true;
      return true;
    }
  } else {
    // Reset when the button is released
    emergencyHolding = false;
    emergencyFired = false;
    emergencyStartTime = 0;
  }

  return false;
}
