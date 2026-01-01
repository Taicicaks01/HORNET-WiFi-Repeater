#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "system/button.h"
#include "system/buzzer.h"
#include "system/state_machine.h"
#include "display/display_manager.h"
#include "wifi/wifi_manager.h"

// ===== GLOBAL OBJECTS =====
Button button(BTN_PIN);
Buzzer buzzer(BUZZER_PIN);
StateMachine stateMachine;
WiFiManagerCustom wifiManager;

// ===== BUTTON CALLBACK =====
void onButtonPress(ButtonAction action) {
  stateMachine.onButtonAction(action);
}

// ===== WIFI EVENT HANDLER =====
void handleWiFiEvent(WiFiEvent_t event) {
  switch(event) {
    case WIFI_EVENT_STAMODE_GOT_IP:
      Serial.println("[WiFi] Connected! IP: " + WiFi.localIP().toString());
      stateMachine.onWiFiConnected();
      break;
      
    case WIFI_EVENT_STAMODE_DISCONNECTED:
      Serial.println("[WiFi] Disconnected!");
      stateMachine.onWiFiDisconnected();
      break;
      
    default:
      break;
  }
}

// ===== SETUP =====
void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);
  delay(100);
  
  Serial.println("\n\n");
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║   HORNET WIFI REPEATER - v1.0      ║");
  Serial.println("║   Initializing...                  ║");
  Serial.println("║   BUTTON DISABLED (HW ISSUE)       ║");
  Serial.println("╚════════════════════════════════════╝");
  
  // Initialize I2C for OLED
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  delay(100);
  
  // Initialize all components
  display.begin();
  buzzer.begin();
  // button.begin();  // DISABLED - Hardware issue detected
  stateMachine.begin();
  
  // Setup button callback
  // button.setCallback(onButtonPress);  // DISABLED
  
  // Setup WiFi event handler
  WiFi.onEvent(handleWiFiEvent);
  
  // State machine starts at STATE_BOOT, which will show boot animation
  // After boot animation (5 seconds total), it will auto-transition
  // But since button is disabled, we'll manually transition after boot
  
  Serial.println("[SETUP] Complete");
}

// ===== MAIN LOOP =====
void loop() {
  static bool autoSetupChecked = false;
  
  // Auto-enter SETUP_MODE hanya kalau BELUM ada config (first time setup)
  if (!autoSetupChecked && stateMachine.getState() == STATE_NORMAL_MODE) {
    autoSetupChecked = true;
    
    // Cek apakah sudah ada WiFi config tersimpan
    if (!wifiManager.hasConfig()) {
      Serial.println("[SETUP] No config found - entering SETUP_MODE");
      stateMachine.setState(STATE_SETUP_MODE);
    } else {
      Serial.println("[SETUP] Config exists - staying in NORMAL_MODE (repeater active)");
    }
  }
  
  // Handle DNS proxy requests for clients
  wifiManager.handleDnsRequest();
  
  // button.update();  // DISABLED - Hardware issue
  stateMachine.update();
  wifiManager.update();
  
  // Frequent yield untuk prevent watchdog timeout saat NAPT aktif
  yield();
  delayMicroseconds(100);
  yield();
}

