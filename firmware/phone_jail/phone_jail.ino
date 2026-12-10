// Phone Jail - main program
// IDLE: waiting for Start. LOCKED: phone is locked in, timer running.

#include "inputs.h"
#include "hardware.h"

// Settings
const bool DEMO_MODE = true;   // I use this so 1 minute = 1 second when testing
const unsigned long MS_PER_MINUTE = DEMO_MODE ? 1000UL : 60000UL;
const unsigned long MESSAGE_MS = 3000;   // how long messages stay up
const unsigned long REDRAW_MS = 1000;    // update the timer once a second
const int POT_PIN = A0;

enum State { IDLE, LOCKED };
State state = IDLE;

int streak = 0;

unsigned long sessionStart = 0;
unsigned long sessionLengthMs = 0;
unsigned long lastDrawTime = 0;

bool messageActive = false;
unsigned long messageStart = 0;
int lastShownMinutes = -1;

// Dial goes from 15 to 90 minutes in steps of 5
int readSessionMinutes() {
  long raw = analogRead(POT_PIN);
  return 15 + 5 * (int)((raw * 15 + 511) / 1023);
}

// Show a message for a few seconds
void showMessage(const char* line1, const char* line2, LedColor color, unsigned long now) {
  lcdShow(line1, line2);
  setLed(color);
  messageActive = true;
  messageStart = now;
}

// Show time left as MM:SS
void drawCountdown(unsigned long elapsed) {
  unsigned long remainingMs = sessionLengthMs - elapsed;
  unsigned long secs = (remainingMs * 60 + MS_PER_MINUTE - 1) / MS_PER_MINUTE;

  char line1[17];
  char line2[17];
  snprintf(line1, sizeof(line1), "LOCKED  %02lu:%02lu", secs / 60, secs % 60);
  snprintf(line2, sizeof(line2), "Streak: %d", streak);
  lcdShow(line1, line2);
}

// Lock the box and start the timer
void startSession(unsigned long now) {
  int minutes = readSessionMinutes();
  sessionLengthMs = minutes * MS_PER_MINUTE;
  sessionStart = now;
  messageActive = false;

  lockLatch();
  setLed(LED_RED);
  drawCountdown(0);
  lastDrawTime = now;

  state = LOCKED;
  Serial.print("STATE -> LOCKED, minutes = ");
  Serial.println(minutes);
}

// Unlock the box, then add to the streak or reset it
void endSession(bool completed, unsigned long now) {
  unlockLatch();
  char line2[17];

  if (completed) {
    streak++;
    snprintf(line2, sizeof(line2), "Streak: %d", streak);
    showMessage("Done!", line2, LED_GREEN, now);
    playChime();
  } else {
    streak = 0;
    showMessage("Session failed", "Streak reset: 0", LED_YELLOW, now);
    playErrorBeep();
  }

  lastShownMinutes = -1;   // redraw the idle screen after the message
  state = IDLE;
  Serial.println(completed ? "STATE -> IDLE (done)" : "STATE -> IDLE (emergency)");
}

void updateIdle(unsigned long now, bool startTapped, bool phoneIn) {
  if (startTapped) {
    if (phoneIn) {
      startSession(now);
    } else {
      showMessage("No phone found", "", LED_YELLOW, now);
      playErrorBeep();
      lastShownMinutes = -1;
      Serial.println("Start ignored: no phone");
    }
    return;
  }

  // I keep the message up for 3 seconds so you can actually read it
  if (messageActive) {
    if (now - messageStart < MESSAGE_MS) return;
    messageActive = false;
  }

  // I only redraw when the dial changes so the screen doesn't flicker
  int minutes = readSessionMinutes();
  if (minutes != lastShownMinutes) {
    char line1[17];
    char line2[17];
    snprintf(line1, sizeof(line1), "Set: %d min", minutes);
    snprintf(line2, sizeof(line2), "Streak: %d", streak);
    lcdShow(line1, line2);
    setLed(LED_OFF);
    lastShownMinutes = minutes;
  }
}

void updateLocked(unsigned long now, bool emergency) {
  if (emergency) {
    endSession(false, now);
    return;
  }

  unsigned long elapsed = now - sessionStart;
  if (elapsed >= sessionLengthMs) {
    endSession(true, now);
    return;
  }

  if (now - lastDrawTime >= REDRAW_MS) {
    drawCountdown(elapsed);
    lastDrawTime = now;
  }
}

void setup() {
  Serial.begin(9600);
  setupInputs();
  setupSensors();
  setupUi();
  Serial.println("Phone Jail ready. STATE = IDLE");
}

void loop() {
  unsigned long now = millis();

  // I check everything every loop so nothing gets missed
  bool startTapped = checkStartTap();
  bool emergency = checkEmergencyHold();
  bool phoneIn = phoneDetected();

  switch (state) {
    case IDLE:
      updateIdle(now, startTapped, phoneIn);
      break;
    case LOCKED:
      updateLocked(now, emergency);
      break;
  }
}
