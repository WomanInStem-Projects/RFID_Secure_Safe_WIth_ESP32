#include "Reader.h"
#include "Interface.h"

namespace {
// Each state names the step the safe is on right now.
enum class State { Setup, Scan, Granted, Denied, Enroll, Verify, Wrong, Retry, Notice, Fault };
State state;
unsigned long entered;
AccessList allowed;
Card pending;
String password;

// Start the next step with a fresh timer and discard replies to the old prompt.
void enter(State next, const char* message) {
  state = next;
  entered = millis();
  resetInput();
  show(message);
}

// Forget the last card so the next tap starts a new check.
void scan() {
  pending = Card{};
  enter(State::Scan, "Tap card");
}

// Clear the pending card and briefly show how enrollment ended.
void finish(const char* message) {
  pending = Card{};
  enter(State::Notice, message);
}

// Only an approved card gets the green light and success sound.
void decide(State next) {
  const bool granted = next == State::Granted;
  enter(next, granted ? "Access granted" : next == State::Wrong ?
        "Incorrect password" : "Access denied");
  signalDecision(granted, millis());
}
}

// Start the hardware once. If the reader fails, stop accepting cards until reset.
void setup() {
  beginInterface();
  if (!beginReader()) {
    enter(State::Fault, "RFID error: reset");
    return;
  }
  enter(State::Setup, "Set admin password\n6-64 bytes");
}

// Arduino repeats this function. Check the current step, then give the next pass a turn.
void loop() {
  const unsigned long now = millis();
  const unsigned long elapsed = now - entered;
  const bool busy = feedbackActive(now);
  String line;
  switch (state) {
    case State::Fault:
      return;
    // Ask again if the password is too short. It lasts only until reset.
    case State::Setup:
      if (!pollLine(line)) return;
      if (line.length() < 6) {
        enter(State::Setup, "Use 6-64 bytes\nSet admin password");
        return;
      }
      password = line;
      scan();
      return;
    // When a card appears, check its ID against the approved list.
    case State::Scan:
      if (pollCard(pending)) decide(allowed.contains(pending) ? State::Granted : State::Denied);
      return;
    // Let the lights finish blinking before scanning or asking the next question.
    case State::Granted:
      if (!busy) scan();
      return;
    case State::Denied:
      if (!busy) enter(State::Enroll, "Add card? (y/n)");
      return;
    case State::Wrong:
      if (!busy) enter(State::Retry, "Try again? (y/n)");
      return;
    case State::Notice:
      if (elapsed >= config::messageMs) scan();
      return;
    // All three prompts share the same time limit. A timeout cancels enrollment.
    case State::Enroll:
    case State::Retry:
    case State::Verify:
      if (elapsed >= config::promptMs) {
        finish("Timed out");
        return;
      }
      if (!pollLine(line)) return;
      // A correct password adds the original card. It still needs another tap for access.
      if (state == State::Verify) {
        if (line != password) decide(State::Wrong);
        else finish(allowed.add(pending) ? "Card added" : "Card list full");
      } else if (line.equalsIgnoreCase("y")) {
        // Both adding a card and trying again lead to the password prompt.
        enter(State::Verify, "Admin password:");
      } else {
        finish(line.equalsIgnoreCase("n") ? "Not added" : "Invalid choice");
      }
      return;
  }
}
