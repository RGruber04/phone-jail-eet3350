#pragma once

#include <Arduino.h>

// I made this list so Tyler and Collin knew what to name their functions.
// No delay() in any of these.

enum LedColor { LED_OFF, LED_RED, LED_GREEN, LED_YELLOW };

// Tyler: scale and servo
void setupSensors();
bool phoneDetected();
void lockLatch();
void unlockLatch();

// Collin: screen, LED and buzzer
void setupUi();
void lcdShow(const char* line1, const char* line2);
void setLed(LedColor color);
void playChime();
void playErrorBeep();
