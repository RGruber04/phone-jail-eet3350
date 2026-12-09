#pragma once

#include <Arduino.h>

// The contract between the state machine and Tyler's / Collin's code.
// For now stubs.cpp fakes these with Serial prints. At integration, the real
// versions replace stubs.cpp. Rule for all of them: no delay(), return fast.

enum LedColor { LED_OFF, LED_RED, LED_GREEN, LED_YELLOW };

// ---- Tyler ----
void setupSensors();           // servo attach, scale begin + tare (runs once in setup())
bool phoneDetected();          // called on EVERY pass of loop(); true once weight > ~100 g for 0.5 s
void lockLatch();              // servo to 90 degrees
void unlockLatch();            // servo to 0 degrees

// ---- Collin ----
void setupUi();                // LCD init, LED + buzzer pinMode (runs once in setup())
void lcdShow(const char* line1, const char* line2);  // 16 chars max per line
void setLed(LedColor color);
void playChime();              // session finished
void playErrorBeep();          // no phone / session failed
