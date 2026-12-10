#pragma once

#include <Arduino.h>

const int START_PIN = 2;
const int EMERGENCY_PIN = 3;

void setupInputs();
bool checkStartTap();       // true once per press
bool checkEmergencyHold();  // true after a 5 second hold
