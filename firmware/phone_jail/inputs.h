#pragma once

#include <Arduino.h>

const int START_PIN = 2;
const int EMERGENCY_PIN = 3;

// Set both button pins to INPUT_PULLUP. Call once from setup().
void setupInputs();

// Returns true once per press of Start (debounced, 30 ms).
bool checkStartTap();

// Returns true once, after the Emergency button has been held for 5 seconds.
bool checkEmergencyHold();
