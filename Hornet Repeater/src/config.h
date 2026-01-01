#pragma once

// ===== PIN MAPPING (WEMOS D1 MINI) =====
// OLED I2C (using Wire library - SDA/SCL pins)
#define OLED_SDA_PIN    4   // GPIO4  - D2 - I2C Data
#define OLED_SCL_PIN    5   // GPIO5  - D1 - I2C Clock

// Push Button
#define BTN_PIN         12  // GPIO12 - D6 - INPUT_PULLUP

// Buzzer
#define BUZZER_PIN      14  // GPIO14 - D5 - OUTPUT

// ===== OLED DISPLAY =====
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT   64
#define OLED_ADDR      0x3C

// ===== TIMING CONSTANTS (milliseconds) =====
#define BTN_SHORT_PRESS      100    // ms - for debounce
#define BTN_LONG_PRESS_3S   3000    // ms - Setup Mode
#define BTN_LONG_PRESS_6S   6000    // ms - Reset WiFi
#define BTN_LONG_PRESS_10S 10000    // ms - Factory Reset

#define OLED_SLEEP_TIMEOUT  30000   // ms - 30 seconds auto sleep
#define BUZZER_BEEP_SHORT    100    // ms
#define BUZZER_BEEP_MEDIUM   300    // ms
#define BUZZER_BEEP_LONG     800    // ms

// ===== WIFI CONFIG =====
#define MAX_SSID_LEN       32
#define MAX_PASS_LEN       64
#define WIFI_CONNECT_TIMEOUT 15000  // ms - 15 seconds

// ===== LITTLEFS CONFIG =====
#define CONFIG_FILE "/config.json"

