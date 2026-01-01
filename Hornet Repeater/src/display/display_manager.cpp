#include "display/display_manager.h"
#include "system/buzzer.h"
#include <qrcode.h>

// External buzzer object
extern Buzzer buzzer;

DisplayManager display;

DisplayManager::DisplayManager()
  : _oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1),
    _isSleeping(false),
    _lastActivityTime(0) {}

void DisplayManager::begin() {
  _oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  _oled.clearDisplay();
  _oled.display();
  wake();
  Serial.println("[DISPLAY] Initialized");
}

// ===== HELPER FUNCTIONS =====

void DisplayManager::_displayLine(const String& text, uint16_t y) {
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  _oled.setCursor(0, y);
  _oled.println(text);
}

void DisplayManager::_displayCentered(const String& text, uint16_t y) {
  _oled.setTextSize(2);
  _oled.setTextColor(SSD1306_WHITE);
  
  // Rough center - adjust based on text length
  uint16_t x = (SCREEN_WIDTH - (text.length() * 12)) / 2;
  if (x < 0) x = 0;
  
  _oled.setCursor(x, y);
  _oled.println(text);
}

String DisplayManager::_getRSSIBar(int rssi) {
  // Convert RSSI to visual bar representation
  if(rssi >= -50) return "[****]";
  else if(rssi >= -60) return "[*** ]";
  else if(rssi >= -70) return "[**  ]";
  else if(rssi >= -80) return "[*   ]";
  else return "[    ]";
}

// ===== DISPLAY MODES =====

void DisplayManager::bootAnimation() {
  wake();
  Serial.println("[DISPLAY] Boot animation start");
  
  // ===== PHASE 1: Show Hornet Image =====
  _oled.clearDisplay();
  _oled.drawBitmap(0, 0, hornet_frames[0], HORNET_WIDTH, HORNET_HEIGHT, SSD1306_WHITE);
  _oled.display();
  buzzer.beep(200);
  delay(1000);
  
  Serial.println("[DISPLAY] Hornet display complete");
  
  // ===== PHASE 2: Fade to Text with Quick Flash =====
  // Quick flash effect with buzzer
  for(int i = 0; i < 2; i++) {
    _oled.invertDisplay(true);
    buzzer.beep(30);
    delay(40);
    _oled.invertDisplay(false);
    delay(40);
  }
  
  buzzer.beep(100); // Transition beep
  delay(100);
  
  // ===== PHASE 3: Animated Text "HORNET" appears with sound =====
  _oled.clearDisplay();
  _oled.setTextSize(3);
  _oled.setTextColor(SSD1306_WHITE);
  
  // Slide in "HORNET" from right to center with beeps
  int beepCounter = 0;
  for(int x = 128; x >= 10; x -= 15) {
    _oled.clearDisplay();
    _oled.setCursor(x, 15);
    _oled.println("HORNET");
    _oled.display();
    if(beepCounter % 2 == 0) { // Beep every other frame
      buzzer.beep(20);
    }
    beepCounter++;
    delay(35);
  }
  
  // Final position for HORNET
  _oled.clearDisplay();
  _oled.setTextSize(3);
  _oled.setCursor(10, 15);
  _oled.println("HORNET");
  _oled.display();
  buzzer.beep(150); // Confirmation beep
  delay(300);
  
  // ===== PHASE 4: Add "WiFi Repeater" subtitle =====
  _oled.setTextSize(1);
  _oled.setCursor(25, 45);
  _oled.println("WiFi Repeater");
  _oled.display();
  buzzer.beep(80);
  delay(400);
  
  // ===== PHASE 5: Add "V1.0" version =====
  _oled.setCursor(55, 56);
  _oled.println("V1.0");
  _oled.display();
  buzzer.beep(120); // Final beep
  
  delay(600);
  Serial.println("[DISPLAY] Boot animation complete");
}

void DisplayManager::showSetupMode(const String& text) {
  // 2. Setup Mode dengan QR Code
  wake();
  _oled.clearDisplay();
  
  // Generate QR Code untuk setup URL (version 2 lebih kecil)
  QRCode qrcode;
  uint8_t qrcodeData[qrcode_getBufferSize(2)];
  qrcode_initText(&qrcode, qrcodeData, 2, 0, "http://192.168.4.1");
  
  // Draw QR code (left side, version 2 = 25x25 modules, lebih kecil)
  int qrSize = qrcode.size;
  int scale = 2; // 2x2 pixels per QR module
  int offsetX = 4;  // Center QR code lebih baik
  int offsetY = 4;  // Start dari atas
  
  for (uint8_t y = 0; y < qrSize; y++) {
    for (uint8_t x = 0; x < qrSize; x++) {
      if (qrcode_getModule(&qrcode, x, y)) {
        _oled.fillRect(offsetX + x * scale, offsetY + y * scale, scale, scale, SSD1306_WHITE);
      }
    }
  }
  
  // Text info (right side) - lebih rapi
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  // Title
  _oled.setCursor(60, 2);
  _oled.println("SETUP");
  _oled.setCursor(60, 12);
  _oled.println("MODE");
  
  // Line separator
  _oled.drawLine(60, 22, 125, 22, SSD1306_WHITE);
  
  // Instructions
  _oled.setCursor(60, 26);
  _oled.println("Scan QR");
  _oled.setCursor(60, 36);
  _oled.println("Connect:");
  _oled.setCursor(60, 46);
  _oled.println("HORNET-");
  _oled.setCursor(60, 56);
  _oled.println("SETUP");
  
  _oled.display();
  
  Serial.println("[DISPLAY] Setup Mode with QR");
}

void DisplayManager::showConnecting(const String& text) {
  // 3. Connecting
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  _oled.setCursor(10, 20);
  _oled.println("Connecting...");
  _oled.setCursor(10, 35);
  _oled.println("Please wait");
  
  _oled.display();
  
  Serial.println("[DISPLAY] Connecting");
}

void DisplayManager::showConnected(const String& text) {
  // 4. Connected (status singkat) - akan di-update oleh showRepeaterStatus
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(2);
  _oled.setTextColor(SSD1306_WHITE);
  
  _oled.setCursor(10, 15);
  _oled.println("HORNET");
  _oled.setTextSize(1);
  _oled.setCursor(15, 40);
  _oled.println("WiFi Repeater");
  
  _oled.display();
  
  Serial.println("[DISPLAY] Connected");
}

void DisplayManager::showCustomText(const String& text) {
  // 5. Custom Text
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  _oled.setCursor(0, 20);
  
  // Simple text display (can improve with word wrap later)
  _oled.println(text);
  
  _oled.display();
  
  Serial.println("[DISPLAY] Custom Text");
}

void DisplayManager::showDisconnect(const String& text) {
  // Disconnect status
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  _oled.setCursor(20, 15);
  _oled.println("! WARNING !");
  _oled.setCursor(10, 35);
  _oled.println("WiFi Lost");
  _oled.setCursor(10, 50);
  _oled.println("Check router");
  
  _oled.display();
  
  Serial.println("[DISPLAY] Disconnect");
}

void DisplayManager::showText(const String& text) {
  // Generic text display (for setup/status messages)
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  _oled.setCursor(0, 0);
  _oled.println(text);
  _oled.display();
}

void DisplayManager::showWaiting(const String& text) {
  wake();
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  // Simple centered waiting message
  _oled.setCursor(10, 20);
  _oled.println("Checking button...");
  _oled.setCursor(25, 40);
  _oled.println(text);
  
  _oled.display();
}

// ===== POWER MANAGEMENT =====

void DisplayManager::wake() {
  _isSleeping = false;
  _lastActivityTime = millis();
  _oled.ssd1306_command(SSD1306_DISPLAYON);
  Serial.println("[DISPLAY] Wake");
}

void DisplayManager::sleep() {
  _isSleeping = true;
  _oled.ssd1306_command(SSD1306_DISPLAYOFF);
  Serial.println("[DISPLAY] Sleep");
}

void DisplayManager::update() {
  // Auto-sleep after timeout (30 seconds = 30000ms)
  if (!_isSleeping && (millis() - _lastActivityTime > 30000)) {
    sleep();
  }
}

// ===== REPEATER STATUS DISPLAY =====

void DisplayManager::showRepeaterStatus(int rssi, int clients) {
  if (_isSleeping) return;
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  // Line 1: Title
  _oled.setCursor(0, 0);
  _oled.println("HORNET REPEATER");
  
  // Line 2: Signal strength
  String signal = "Signal: " + _getRSSIBar(rssi) + " " + String(rssi) + "dBm";
  _oled.setCursor(0, 16);
  _oled.println(signal);
  
  // Line 3: Connected clients
  String clientStr = "Clients: " + String(clients);
  _oled.setCursor(0, 32);
  _oled.println(clientStr);
  
  // Line 4: IP info
  _oled.setCursor(0, 48);
  _oled.println("http://192.168.1.1");
  
  _oled.display();
  _lastActivityTime = millis();
}

void DisplayManager::showClientList(const String& clientInfo) {
  if (_isSleeping) return;
  
  _oled.clearDisplay();
  _oled.setTextSize(1);
  _oled.setTextColor(SSD1306_WHITE);
  
  _oled.setCursor(0, 0);
  _oled.println("Connected Clients:");
  
  _oled.setCursor(0, 16);
  _oled.println(clientInfo);
  
  _oled.display();
  _lastActivityTime = millis();
}

