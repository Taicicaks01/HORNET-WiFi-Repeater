#include "system/button.h"

Button::Button(uint8_t pin)
  : _pin(pin),
    _lastState(HIGH),
    _isPressed(false),
    _isHeld(false),
    _pressStartTime(0),
    _lastChangeTime(0),
    lastAction(BTN_ACTION_NONE),
    _callback(nullptr) {}

void Button::begin() {
  pinMode(_pin, INPUT_PULLUP);
  _lastState = digitalRead(_pin);
  _lastChangeTime = millis();
}

void Button::update() {
  bool currentState = digitalRead(_pin);
  unsigned long now = millis();

  // Debounce: only register change if stable for DEBOUNCE_TIME
  if (currentState != _lastState) {
    _lastChangeTime = now;
  }

  if (now - _lastChangeTime >= DEBOUNCE_TIME) {
    if (currentState != _isPressed) {
      _isPressed = currentState == LOW;  // LOW = pressed (pullup)

      if (_isPressed) {
        // Button just pressed
        _pressStartTime = now;
        _isHeld = false;
        lastAction = BTN_ACTION_NONE;
        Serial.println("[BTN] Pressed");
      } else {
        // Button just released
        unsigned long pressDuration = now - _pressStartTime;
        
        if (pressDuration >= BTN_LONG_PRESS_10S) {
          lastAction = BTN_ACTION_10S;
          Serial.println("[BTN] Factory Reset (10s)");
        } else if (pressDuration >= BTN_LONG_PRESS_6S) {
          lastAction = BTN_ACTION_6S;
          Serial.println("[BTN] Reset WiFi (6s)");
        } else if (pressDuration >= BTN_LONG_PRESS_3S) {
          lastAction = BTN_ACTION_3S;
          Serial.println("[BTN] Setup Mode (3s)");
        } else if (pressDuration >= BTN_SHORT_PRESS) {
          lastAction = BTN_ACTION_SHORT;
          Serial.println("[BTN] Short Press");
        }

        // Trigger callback
        if (_callback != nullptr && lastAction != BTN_ACTION_NONE) {
          _callback(lastAction);
        }

        _isHeld = false;
      }
    }
  }

  // Detect long hold triggers (while still pressed)
  if (_isPressed && !_isHeld) {
    unsigned long pressDuration = now - _pressStartTime;

    // Trigger at 10s threshold while holding
    if (pressDuration >= BTN_LONG_PRESS_10S) {
      _isHeld = true;
      Serial.println("[BTN] Hold detected (10s)");
    }
    // Trigger at 6s threshold while holding
    else if (pressDuration >= BTN_LONG_PRESS_6S) {
      _isHeld = true;
      Serial.println("[BTN] Hold detected (6s)");
    }
    // Trigger at 3s threshold while holding
    else if (pressDuration >= BTN_LONG_PRESS_3S) {
      _isHeld = true;
      Serial.println("[BTN] Hold detected (3s)");
    }
  }

  _lastState = currentState;
}

bool Button::isPressed() const {
  return _isPressed;
}

unsigned long Button::getPressDuration() const {
  if (_isPressed) {
    return millis() - _pressStartTime;
  }
  return 0;
}


