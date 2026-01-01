#pragma once
#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "../config.h"
#include "hornet_bitmap.h"  // Include hornet bitmap for boot animation

class DisplayManager {
public:
  DisplayManager();
  void begin();

  // ===== DISPLAY MODES (dari Peta Sistem) =====
  void bootAnimation();        // 1. Boot Animation
  void showSetupMode(const String& text = "Setup Mode");  // 2. Setup Mode (QR)
  void showConnecting(const String& text = "Connecting..."); // 3. Connecting
  void showConnected(const String& text = "WiFi Active");    // 4. Connected
  void showCustomText(const String& text);                   // 5. Custom Text
  void showDisconnect(const String& text = "WiFi Lost");
  
  // ===== REPEATER INFO DISPLAY =====
  void showRepeaterStatus(int rssi, int clients);  // Show signal + client count
  void showClientList(const String& clientInfo);   // Show connected clients
  
  // ===== UTILITY =====
  void showText(const String& text);    // Generic text display
  void showWaiting(const String& text);
  
  void update();      // Handle sleep timeout
  void wake();        // Manually wake (button press)
  void sleep();       // Go to sleep

  bool isSleeping() const { return _isSleeping; }

private:
  Adafruit_SSD1306 _oled;
  bool _isSleeping;
  unsigned long _lastActivityTime;
  
  void _displayLine(const String& text, uint16_t y = 0);
  void _displayCentered(const String& text, uint16_t y = 32);
  String _getRSSIBar(int rssi);  // Convert RSSI to signal bar
};

extern DisplayManager display;

