#include "inputs.h"

void setupInputs() {
  pinMode(START_PIN, INPUT_PULLUP);
  pinMode(EMERGENCY_PIN, INPUT_PULLUP);
}

// Start button

const unsigned long DEBOUNCE_MS = 30;

int startLastReading = HIGH;
int startStableState = HIGH;
unsigned long startLastChange = 0;

bool checkStartTap() {
  int reading = digitalRead(START_PIN);

  if (reading != startLastReading) {
    startLastChange = millis();
    startLastReading = reading;
  }

  // I wait for the button to settle so one press only counts once
  if (millis() - startLastChange >= DEBOUNCE_MS && reading != startStableState) {
    startStableState = reading;
    if (startStableState == LOW) {
      return true;
    }
  }

  return false;
}

// Emergency button

unsigned long emergencyStartTime = 0;
bool emergencyHolding = false;
bool emergencyFired = false;

bool checkEmergencyHold() {
  if (digitalRead(EMERGENCY_PIN) == LOW) {
    // Start timing when pressed
    if (!emergencyHolding) {
      emergencyStartTime = millis();
      emergencyHolding = true;
    }

    // I only want this to fire once per hold
    if (!emergencyFired && millis() - emergencyStartTime >= 5000) {
      emergencyFired = true;
      return true;
    }
  } else {
    // Let go, so start over
    emergencyHolding = false;
    emergencyFired = false;
    emergencyStartTime = 0;
  }

  return false;
}
