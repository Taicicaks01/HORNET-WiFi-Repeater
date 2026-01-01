#include "system/state_machine.h"
#include "system/button.h"
#include "system/buzzer.h"
#include "display/display_manager.h"
#include "wifi/wifi_manager.h"

// Forward declarations for global objects
extern Button button;
extern Buzzer buzzer;
extern DisplayManager display;
extern WiFiManagerCustom wifiManager;

StateMachine::StateMachine()
  : currentState(STATE_BOOT),
    stateStartTime(0),
    lastEventTime(0),
    wifiConnected(false),
    reconnectAttempts(0) {}

void StateMachine::begin() {
  // Force call onEnter for initial state
  stateStartTime = millis();
  lastEventTime = millis();
  onEnter(STATE_BOOT);  // STATE_BOOT is already set in constructor
}

void StateMachine::setState(SystemState newState) {
  if (newState == currentState) return; // Prevent redundant state changes
  
  Serial.print("[STATE CHANGE] ");
  Serial.print(currentState);
  Serial.print(" -> ");
  Serial.println(newState);
  
  onExit(currentState);
  currentState = newState;
  stateStartTime = millis();
  lastEventTime = millis();
  onEnter(newState);
}

void StateMachine::update() {
  onUpdateState(currentState);
}

void StateMachine::onButtonAction(ButtonAction action) {
  lastEventTime = millis();
  
  // Don't allow state changes during BOOT and CHECK_BUTTON - ignore all button presses
  if (currentState == STATE_BOOT) {
    Serial.println("[STATE] Boot in progress - ignoring button");
    return;
  }
  
  if (currentState == STATE_CHECK_BUTTON) {
    Serial.println("[STATE] Check button phase - allowing only 3S for setup");
    // During CHECK_BUTTON, only allow 3S press to enter SETUP
    if (action == BTN_ACTION_3S) {
      Serial.println("[BTN] 3S press - ENTER SETUP_MODE from CHECK_BUTTON");
      setState(STATE_SETUP_MODE);
    }
    return;
  }
  
  switch (action) {
    case BTN_ACTION_SHORT:
      // Wake OLED
      display.wake();
      buzzer.beep(BUZZER_BEEP_SHORT);
      Serial.println("[BTN] SHORT press - wake OLED");
      break;

    case BTN_ACTION_3S:
      if (currentState == STATE_SETUP_MODE) {
        // Exit Setup Mode, return to Normal Mode
        Serial.println("[BTN] 3S press - EXIT SETUP_MODE");
        setState(STATE_NORMAL_MODE);
      } else {
        // Enter Setup Mode from any other state
        Serial.println("[BTN] 3S press - ENTER SETUP_MODE");
        setState(STATE_SETUP_MODE);
      }
      break;

    case BTN_ACTION_6S:
      // Reset WiFi (clear credentials, stay in normal mode)
      Serial.println("[BTN] 6S press - RESET WIFI");
      buzzer.beepBeepBeep();
      setState(STATE_DISCONNECT);
      break;

    case BTN_ACTION_10S:
      // Factory Reset
      Serial.println("[BTN] 10S press - FACTORY RESET");
      buzzer.beepContinuous(BUZZER_BEEP_SHORT, 10);
      setState(STATE_FACTORY_RESET);
      break;

    default:
      break;
  }
}

void StateMachine::onWiFiConnected() {
  wifiConnected = true;
  reconnectAttempts = 0;
  
  if (currentState == STATE_CONNECTING) {
    buzzer.beepLong();
    setState(STATE_NORMAL_MODE);
  }
}

void StateMachine::onWiFiDisconnected() {
  wifiConnected = false;
  Serial.println("[WiFi EVENT] Disconnected - current state: " + String(currentState));
  
  // Only react to disconnect if we're in an active WiFi state
  if (currentState == STATE_NORMAL_MODE || currentState == STATE_CUSTOM_TEXT) {
    Serial.println("[WiFi EVENT] Triggering DISCONNECT state");
    buzzer.beepFast(BUZZER_BEEP_SHORT, 4);
    setState(STATE_DISCONNECT);
  } else {
    Serial.println("[WiFi EVENT] Ignoring disconnect (not in active WiFi state)");
  }
}

// ===== STATE ENTRY HANDLERS =====

void StateMachine::onEnter(SystemState state) {
  switch (state) {
    case STATE_BOOT:
      Serial.println("[STATE] -> BOOT");
      display.bootAnimation();
      buzzer.beepPowerOn();
      break;

    case STATE_CHECK_BUTTON:
      Serial.println("[STATE] -> CHECK_BUTTON");
      display.showWaiting("Press button...");
      break;

    case STATE_SETUP_MODE:
      Serial.println("[STATE] -> SETUP_MODE");
      display.showSetupMode("HORNET-SETUP\n192.168.4.1");
      buzzer.beepSetupMode();
      wifiManager.beginAP();
      break;

    case STATE_CONNECTING:
      Serial.println("[STATE] -> CONNECTING");
      display.showConnecting("Connecting...");
      buzzer.beepConnecting();
      reconnectAttempts = 0;
      break;

    case STATE_NORMAL_MODE: {
      Serial.println("[STATE] -> NORMAL_MODE");
      display.showConnected("WiFi Active");
      wifiManager.stopAP();
      // Start repeater mode if configured dengan custom AP name
      String ssid, pass, apName;
      if (wifiManager.loadConfig(ssid, pass, apName)) {
        // Validate credentials before using them
        if (ssid.length() > 0 && pass.length() > 0) {
          Serial.println("[STATE] Valid config found, starting repeater");
          wifiManager.beginRepeater(ssid, pass, apName);
        } else {
          Serial.println("[STATE] CONFIG ERROR: Empty SSID or password!");
          Serial.println("[STATE] Entering SETUP_MODE to reconfigure");
          setState(STATE_SETUP_MODE);
        }
      } else {
        Serial.println("[STATE] No config found, entering SETUP_MODE");
        setState(STATE_SETUP_MODE);
      }
      break;
    }

    case STATE_CUSTOM_TEXT:
      Serial.println("[STATE] -> CUSTOM_TEXT");
      display.wake();
      break;

    case STATE_DISCONNECT:
      Serial.println("[STATE] -> DISCONNECT");
      display.showDisconnect("WiFi Lost");
      buzzer.beepError();
      break;

    case STATE_FACTORY_RESET:
      Serial.println("[STATE] -> FACTORY_RESET");
      display.showText("FACTORY RESET");
      // Clear WiFi config to prevent bootloop
      wifiManager.clearConfig();
      delay(2000);
      ESP.restart();
      break;

    default:
      break;
  }
}

// ===== STATE UPDATE HANDLERS =====

void StateMachine::onUpdateState(SystemState state) {
  unsigned long elapsed = millis() - stateStartTime;

  switch (state) {
    case STATE_BOOT:
      // After 3 seconds of boot, go to CHECK_BUTTON
      if (elapsed > 3000) {
        Serial.print("[STATE] BOOT -> CHECK_BUTTON after ");
        Serial.print(elapsed);
        Serial.println("ms");
        setState(STATE_CHECK_BUTTON);
      }
      break;

    case STATE_CHECK_BUTTON:
      // If no button press in 2 seconds, go to NORMAL_MODE
      if (elapsed > 2000) {
        Serial.print("[STATE] CHECK_BUTTON -> NORMAL_MODE after ");
        Serial.print(elapsed);
        Serial.println("ms (no button)");
        setState(STATE_NORMAL_MODE);
      }
      break;

    case STATE_SETUP_MODE:
      // Stay in setup mode - user must press button again to exit
      // Don't auto-transition to any other state
      break;

    case STATE_CONNECTING:
      // Timeout after WIFI_CONNECT_TIMEOUT
      if (elapsed > WIFI_CONNECT_TIMEOUT) {
        reconnectAttempts++;
        if (reconnectAttempts >= MAX_RECONNECT_ATTEMPTS) {
          setState(STATE_DISCONNECT);
        } else {
          setState(STATE_CONNECTING);
        }
      }
      break;

    case STATE_NORMAL_MODE:
      // Monitor WiFi status continuously & update display
      display.update(); // Handle sleep timeout
      
      // Update repeater status every 5 seconds
      if(elapsed > 5000 && (elapsed % 5000) < 100) {
        int rssi = wifiManager.getRSSI();
        int clients = wifiManager.getConnectedClients();
        display.showRepeaterStatus(rssi, clients);
      }
      // Stay in NORMAL_MODE until user action or WiFi lost
      break;

    case STATE_CUSTOM_TEXT:
      // Sleep after timeout
      if (elapsed > OLED_SLEEP_TIMEOUT) {
        setState(STATE_NORMAL_MODE);
      }
      break;

    case STATE_DISCONNECT:
      // Don't auto-reconnect - user must manually restart
      // Stay in DISCONNECT state showing error
      break;

    default:
      break;
  }
}

// ===== STATE EXIT HANDLERS =====

void StateMachine::onExit(SystemState state) {
  switch (state) {
    case STATE_SETUP_MODE:
      Serial.println("[STATE EXIT] SETUP_MODE");
      wifiManager.stopAP();
      break;

    case STATE_CUSTOM_TEXT:
      display.sleep();
      break;

    default:
      break;
  }
}


