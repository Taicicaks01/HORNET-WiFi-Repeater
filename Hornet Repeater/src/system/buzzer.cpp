#include "system/buzzer.h"

Buzzer::Buzzer(uint8_t buzzerPin)
  : _buzzerPin(buzzerPin) {}

void Buzzer::begin() {
  pinMode(_buzzerPin, OUTPUT);
  digitalWrite(_buzzerPin, LOW);  // Pastikan buzzer mati saat start
  delay(100);
}

// ===== HELPER FUNCTIONS =====

void Buzzer::_tone(uint16_t duration) {
  digitalWrite(_buzzerPin, HIGH);
  delay(duration);
}

void Buzzer::_silence(uint16_t duration) {
  digitalWrite(_buzzerPin, LOW);
  delay(duration);
}

// ===== BEEP PATTERNS (Peta Sistem) =====

void Buzzer::beepPowerOn() {
  // Beep pendek (1x) - Power ON
  _tone(BUZZER_BEEP_SHORT);
  _silence(BUZZER_BEEP_SHORT);
}

void Buzzer::beepSetupMode() {
  // Beep 1x - Setup Mode
  _tone(BUZZER_BEEP_SHORT);
  _silence(BUZZER_BEEP_SHORT);
}

void Buzzer::beepBeepBeep() {
  // Beep 2x - Reset WiFi
  _tone(BUZZER_BEEP_SHORT);
  _silence(BUZZER_BEEP_SHORT);
  _tone(BUZZER_BEEP_SHORT);
  _silence(BUZZER_BEEP_SHORT);
}

void Buzzer::beepLong() {
  // Beep panjang - WiFi Connected
  _tone(BUZZER_BEEP_LONG);
  _silence(BUZZER_BEEP_SHORT);
}

void Buzzer::beepError() {
  // Beep cepat berulang - Error / Disconnect
  for (int i = 0; i < 4; i++) {
    _tone(BUZZER_BEEP_SHORT);
    _silence(BUZZER_BEEP_SHORT);
  }
}

void Buzzer::beepConnecting() {
  // Connecting - slow beep pattern
  _tone(BUZZER_BEEP_MEDIUM);
  _silence(BUZZER_BEEP_MEDIUM);
}

// ===== LOW LEVEL CONTROL =====

void Buzzer::beep(uint16_t duration) {
  _tone(duration);
  _silence(BUZZER_BEEP_SHORT);
}

void Buzzer::beepMultiple(uint16_t duration, uint8_t count, uint16_t gap) {
  for (uint8_t i = 0; i < count; i++) {
    _tone(duration);
    _silence(gap);
  }
}

void Buzzer::beepContinuous(uint16_t duration, uint8_t count) {
  // Like factory reset - many rapid beeps
  for (uint8_t i = 0; i < count; i++) {
    _tone(duration);
    _silence(duration);
  }
}

void Buzzer::beepFast(uint16_t duration, uint8_t count) {
  // Fast beeps with minimal gap (error indicator)
  for (uint8_t i = 0; i < count; i++) {
    _tone(duration);
    _silence(50);  // Quick gap
  }
}

