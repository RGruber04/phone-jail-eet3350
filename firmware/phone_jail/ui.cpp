// Initializes the LCD, RGB LED, and buzzer,
// displays messages, changes LED colors, and plays sounds.

#include "hardware.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin connections
const int redPin = 5;
const int greenPin = 6;
const int bluePin = 11;
const int buzzerPin = 8;

// Sets up the LCD, LED, and buzzer
void setupUi() {
  lcd.init();
  lcd.backlight();

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  setLed(LED_OFF);
  digitalWrite(buzzerPin, LOW);
}

// Displays two lines of text on the LCD
void lcdShow(const char* line1, const char* line2) {
  // Pads each line with spaces and limits it to 16 characters
  char row[17];

  snprintf(row, sizeof(row), "%-16.16s", line1);
  lcd.setCursor(0, 0);
  lcd.print(row);

  snprintf(row, sizeof(row), "%-16.16s", line2);
  lcd.setCursor(0, 1);
  lcd.print(row);
}

// Changes the color of the RGB LED
void setLed(LedColor color) {
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);

  switch (color) {
    case LED_RED:
      digitalWrite(redPin, HIGH);
      break;

    case LED_GREEN:
      digitalWrite(greenPin, HIGH);
      break;

    case LED_YELLOW:
      digitalWrite(redPin, HIGH);
      digitalWrite(greenPin, HIGH);
      break;

    case LED_OFF:
      break;
  }
}

// Plays a high tone when a session is completed
void playChime() {
  tone(buzzerPin, 1500, 500);
}

// Plays a low tone when a session fails
void playErrorBeep() {
  tone(buzzerPin, 400, 500);
}