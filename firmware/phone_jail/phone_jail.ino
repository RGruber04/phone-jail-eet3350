// Phone Jail - EET 3350 final project
// Main state machine. Two states:
//
//   IDLE   --(Start + phone)----> LOCKED   lock latch, red LED, start countdown
//   IDLE   --(Start, no phone)--> IDLE     "No phone found" for 3 s, yellow, error beep
//   LOCKED --(timer hits 0)-----> IDLE     "Done!" for 3 s, green, chime, streak + 1
//   LOCKED --(Emergency 5 s)----> IDLE     "Session failed" for 3 s, yellow, beep, streak = 0
//
// loop() never calls delay(): each pass reads inputs, then updates the state.

#include "inputs.h"
#include "hardware.h"

// ---------- Settings ----------

const bool DEMO_MODE = true;   // true: 1 minute lasts 1 second
const unsigned long MS_PER_MINUTE = DEMO_MODE ? 1000UL : 60000UL;
const unsigned long MESSAGE_MS = 3000;   // how long result messages stay up
const unsigned long REDRAW_MS = 1000;    // countdown redraw rate (avoids flicker)
const int POT_PIN = A0;

// ---------- State ----------

enum State { IDLE, LOCKED };
State state = IDLE;

int streak = 0;

unsigned long sessionStart = 0;     // millis() when the lid locked
unsigned long sessionLengthMs = 0;  // chosen length, in ms
unsigned long lastDrawTime = 0;     // last countdown redraw

bool messageActive = false;         // a 3-second result message is on screen
unsigned long messageStart = 0;
int lastShownMinutes = -1;          // idle screen only redraws when this changes

// ---------- Helpers ----------

// Pot 0-1023 -> 15, 20, ... 90 minutes
int readSessionMinutes() {
  long raw = analogRead(POT_PIN);
  return 15 + 5 * (int)((raw * 15 + 511) / 1023);
}

void showMessage(const char* line1, const char* line2, LedColor color, unsigned long now) {
  lcdShow(line1, line2);
  setLed(color);
  messageActive = true;
  messageStart = now;
}

void drawCountdown(unsigned long elapsed) {
  unsigned long remainingMs = sessionLengthMs - elapsed;
  // Convert to "display seconds" (scaled in demo mode), rounded up so it starts at e.g. 15:00
  unsigned long secs = (remainingMs * 60 + MS_PER_MINUTE - 1) / MS_PER_MINUTE;

  char line1[17];
  char line2[17];
  snprintf(line1, sizeof(line1), "LOCKED  %02lu:%02lu", secs / 60, secs % 60);
  snprintf(line2, sizeof(line2), "Streak: %d", streak);
  lcdShow(line1, line2);
}

void startSession(unsigned long now) {
  int minutes = readSessionMinutes();   // dial is read here and ignored while locked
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

  lastShownMinutes = -1;   // force the idle screen to redraw after the message
  state = IDLE;
  Serial.println(completed ? "STATE -> IDLE (done)" : "STATE -> IDLE (emergency)");
}

// ---------- One function per state ----------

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

  // Leave a result message up for 3 s
  if (messageActive) {
    if (now - messageStart < MESSAGE_MS) return;
    messageActive = false;
  }

  // Normal idle screen: redraw only when the dial moves to a new step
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

  unsigned long elapsed = now - sessionStart;   // subtraction stays correct when millis() wraps
  if (elapsed >= sessionLengthMs) {
    endSession(true, now);
    return;
  }

  if (now - lastDrawTime >= REDRAW_MS) {
    drawCountdown(elapsed);
    lastDrawTime = now;
  }
}

// ---------- Arduino entry points ----------

void setup() {
  Serial.begin(9600);
  setupInputs();
  setupSensors();
  setupUi();
  Serial.println("Phone Jail ready. STATE = IDLE");
}

void loop() {
  unsigned long now = millis();

  // Read every input on every pass, whatever the state, so the
  // button timers and the scale's 0.5 s settle check stay accurate.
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
