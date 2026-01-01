#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>
#include "../config.h"

enum ButtonAction {
  BTN_ACTION_NONE,
  BTN_ACTION_SHORT,      // Quick press < 100ms
  BTN_ACTION_3S,         // Hold 3 seconds
  BTN_ACTION_6S,         // Hold 6 seconds
  BTN_ACTION_10S         // Hold 10 seconds
};

typedef void (*ButtonCallback)(ButtonAction);

class Button {
public:
  Button(uint8_t pin);

  void begin();
  void update();
  
  void setCallback(ButtonCallback cb) { _callback = cb; }
  
  ButtonAction getLastAction() const { return lastAction; }
  bool isPressed() const;
  bool isHeld() const { return _isHeld; }
  unsigned long getPressDuration() const;

private:
  uint8_t _pin;
  bool _lastState;
  bool _isPressed;
  bool _isHeld;
  unsigned long _pressStartTime;
  unsigned long _lastChangeTime;
  ButtonAction lastAction;
  ButtonCallback _callback;
  
  // Debounce & detection
  const uint16_t DEBOUNCE_TIME = 20;  // ms
  
  void detectPress();
};

#endif

