#include "Interface.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

namespace {
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool ready = false;
int led = -1;
unsigned long started;
char buffer[config::maxLine + 1];
size_t used = 0;
bool invalid = false;
}

// Start the serial monitor connection, lights, buzzer and screen.
void beginInterface() {
  Serial.begin(9600);
  pinMode(config::red, OUTPUT);
  pinMode(config::green, OUTPUT);
  pinMode(config::buzzer, OUTPUT);
  digitalWrite(config::red, LOW);
  digitalWrite(config::green, LOW);
  Wire.begin(config::sda, config::scl);
  ready = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C, false, false);
  if (!ready) Serial.println("OLED unavailable; using serial");
}

// Always send the message to the computer, even if the screen failed to start.
void show(const char* message) {
  Serial.println(message);
  if (!ready) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 16);
  oled.print(message);
  oled.display();
}

// Pair a green light with a low beep for approval, or a red light with a high beep for denial.
void signalDecision(bool granted, unsigned long now) {
  started = now;
  led = granted ? config::green : config::red;
  digitalWrite(led, HIGH);
  tone(config::buzzer, granted ? 300 : 1800, granted ? 600 : 350);
}

// Check the clock on each pass so the rest of the program can keep running.
bool feedbackActive(unsigned long now) {
  // A negative pin number means no light is blinking.
  if (led < 0) return false;
  const unsigned long elapsed = now - started;
  // Switch the light on and off every quarter second for two seconds.
  if (elapsed < 2000) {
    digitalWrite(led, (elapsed / 250) % 2 == 0 ? HIGH : LOW);
    return true;
  }
  digitalWrite(led, LOW);
  led = -1;
  return false;
}

// Clear the previous answer so it cannot carry over to the next question.
void resetInput() {
  memset(buffer, 0, sizeof buffer);
  used = 0;
  invalid = false;
  // Discard only the bytes already queued, not future input.
  for (int n = Serial.available(); n > 0; --n) Serial.read();
}

// Save partial answers between calls until a full line arrives.
bool pollLine(String& line) {
  // Read at most 32 bytes per pass so long messages cannot hold up the loop.
  for (int budget = 32; budget > 0 && Serial.available(); --budget) {
    int c = Serial.read();
    // Some terminals send two characters for Enter. Only the newline finishes the answer.
    if (c == '\r') continue;
    if (c == '\n') {
      buffer[used] = 0;
      line = invalid ? "" : buffer;
      line.trim();
      memset(buffer, 0, sizeof buffer);
      used = 0;
      invalid = false;
      return true;
    }
    // Reject the whole line if it contains a zero byte or is too long.
    if (c <= 0 || used == config::maxLine) invalid = true;
    else buffer[used++] = static_cast<char>(c);
  }
  return false;
}
