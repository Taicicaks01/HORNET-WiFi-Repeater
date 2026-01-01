#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <Arduino.h>
#include "../config.h"
#include "button.h"  // For ButtonAction enum

// ===== SYSTEM STATES =====
enum SystemState {
  STATE_BOOT,          // Power on, show animation
  STATE_CHECK_BUTTON,  // Wait 3s to see if button held (for Setup Mode)
  STATE_SETUP_MODE,    // WiFi setup + QR code display
  STATE_CONNECTING,    // Connecting to WiFi
  STATE_NORMAL_MODE,   // Active repeater, monitor WiFi
  STATE_CUSTOM_TEXT,   // Display custom text from web
  STATE_DISCONNECT,    // WiFi lost, try reconnect
  STATE_FACTORY_RESET  // Full reset mode
};

class StateMachine {
public:
  StateMachine();

  void begin();
  void update();
  void setState(SystemState newState);
  SystemState getState() const { return currentState; }

  // Button callback
  void onButtonAction(ButtonAction action);

  // WiFi status callback
  void onWiFiConnected();
  void onWiFiDisconnected();

private:
  void onEnter(SystemState state);
  void onUpdateState(SystemState state);
  void onExit(SystemState state);

  SystemState currentState;
  unsigned long stateStartTime;
  unsigned long lastEventTime;

  // State tracking
  bool wifiConnected = false;
  uint8_t reconnectAttempts = 0;
  const uint8_t MAX_RECONNECT_ATTEMPTS = 5;
};

#endif


