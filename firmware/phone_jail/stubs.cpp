// Stand-ins for Tyler's and Collin's parts. Each one just prints what it
// would do. Delete this file once the real versions are pasted in.

#include "hardware.h"

// Change to false to test the "No phone found" path.
const bool STUB_PHONE_PRESENT = true;

void setupSensors() {
  Serial.println("[stub] setupSensors");
}

void setupUi() {
  Serial.println("[stub] setupUi");
}

bool phoneDetected() {
  return STUB_PHONE_PRESENT;
}

void lockLatch() {
  Serial.println("[stub] servo -> LOCKED (90)");
}

void unlockLatch() {
  Serial.println("[stub] servo -> UNLOCKED (0)");
}

void lcdShow(const char* line1, const char* line2) {
  Serial.print("[stub] LCD | ");
  Serial.print(line1);
  Serial.print(" | ");
  Serial.println(line2);
}

void setLed(LedColor color) {
  const char* names[] = {"OFF", "RED", "GREEN", "YELLOW"};
  Serial.print("[stub] LED -> ");
  Serial.println(names[color]);
}

void playChime() {
  Serial.println("[stub] buzzer: chime");
}

void playErrorBeep() {
  Serial.println("[stub] buzzer: error beep");
}
