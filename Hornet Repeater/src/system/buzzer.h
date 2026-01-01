// src/system/buzzer.h
#pragma once
#include <Arduino.h>
#include "../config.h"

class Buzzer {
public:
  Buzzer(uint8_t buzzerPin);

  void begin();
  
  // ===== BEEP PATTERNS (dari Peta Sistem) =====
  void beepPowerOn();      // Beep pendek 1x - Power ON
  void beepSetupMode();    // Beep 1x - Setup Mode
  void beepBeepBeep();     // Beep 2x - Reset WiFi
  void beepLong();         // Beep panjang - WiFi Connected
  void beepError();        // Beep cepat berulang - Error / Disconnect
  
  // ===== LOW LEVEL CONTROL =====
  void beep(uint16_t duration = BUZZER_BEEP_SHORT);
  void beepMultiple(uint16_t duration, uint8_t count, uint16_t gap = 100);
  void beepContinuous(uint16_t duration, uint8_t count);
  void beepFast(uint16_t duration, uint8_t count);
  void beepConnecting();

private:
  uint8_t _buzzerPin;
  
  // Helper function
  void _tone(uint16_t duration);
  void _silence(uint16_t duration);
};

