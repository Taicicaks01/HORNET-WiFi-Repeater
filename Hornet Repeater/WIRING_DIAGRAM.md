# 🔌 WIRING DIAGRAM - HORNET WiFi Repeater

## PIN ASSIGNMENT SUMMARY

```
Wemos D1 Mini (ESP8266)

                    ┌─────────────┐
                    │   WEMOS     │
                    │  D1 MINI    │
                    │ (ESP8266)   │
                    └─────────────┘

Top Row (Left to Right):
  RST  ← Reset button
  A0   ← ADC (not used)
  D0   ← GPIO16 (not used)
  D1   ← GPIO5 (OLED SCL) ★
  D2   ← GPIO4 (OLED SDA) ★
  D3   ← GPIO0 (Boot mode - DO NOT USE)
  D4   ← GPIO2 (LED - not used)
  D5   ← GPIO14 (Buzzer)      ★
  D6   ← GPIO12 (Button)      ★
  D7   ← GPIO13 (not used)
  D8   ← GPIO15 (Boot mode - DO NOT USE)

Bottom Row (Left to Right):
  GND  ← Common Ground  ★
  VV   ← 5V (EXTERNAL ONLY - NOT FOR OLED)
  3V3  ← 3.3V output (OLED VCC) ★
  RX   ← UART RX
  TX   ← UART TX

★ = Used in this project
```

---

## DETAILED WIRING DIAGRAM

```
┌────────────────────────────────────────────────────────────────────┐
│                     HORNET REPEATER WIRING                         │
└────────────────────────────────────────────────────────────────────┘

┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃      WEMOS D1 MINI (ESP8266)      ┃
┃                                   ┃
┃  RST  ║ GND                        ┃
┃  A0   ║ VV                         ┃
┃  D0   ║ 3V3 ─────┬──────┬──────┐   ┃
┃  D1 ──╫──────┐   │      │      │   ┃ (GPIO5 - I2C SCL)
┃  D2 ──╫────┐ │   │      │      │   ┃ (GPIO4 - I2C SDA)
┃  D3   ║    │ │   │      │      │   ┃
┃  D4   ║    │ │   │      │      │   ┃
┃  D5 ──╫────┼─┼─┬─┘      │      │   ┃ (GPIO14 - Buzzer)
┃  D6 ──╫────┼─┼─┼─┐      │      │   ┃ (GPIO12 - Button)
┃  D7   ║    │ │ │ │      │      │   ┃
┃  D8   ║    │ │ │ │      │      │   ┃
┃  GND ─╫────┼─┼─┼─┼──────┼──────┼─┐ ┃
┃  VV   ║    │ │ │ │      │      │ │ ┃ (5V - NOT USED)
┃  3V3 ─╫────┼─┼─┼─┘      │      │ │ ┃ (3.3V)
┃  RX   ║    │ │ │        │      │ │ ┃
┃  TX   ║    │ │ │        │      │ │ ┃
┗━━━━━━━╋────┼─┼─┼────────┼──────┼─┼─┛
        │    │ │ │        │      │ │
        │    │ │ └─┐      │      │ │
        │    │ └─┐ │      │      │ │
        │    └──┐│ │      │      │ │
        │       ││ │      │      │ │
        │       ││ │      │      │ │
        │       └┼─┘      │      │ │
        │        │        │      │ │
        ▼        ▼        ▼      ▼ ▼

    ┌─────────────────────────────────────┐
    │  OLED I2C Display (SSD1306)         │
    │  128x64 pixels                      │
    ├─────────────────────────────────────┤
    │ VCC ◄─────────────────────── 3.3V   │ (D1 Mini 3V3)
    │ GND ◄─────────────────────── GND    │
    │ SDA ◄─────────────────────── D2     │ (GPIO4)
    │ SCL ◄─────────────────────── D1     │ (GPIO5)
    └─────────────────────────────────────┘


    ┌──────────────────────┐
    │  Push Button (Tactile)          │
    │  With internal pullup            │
    ├──────────────────────┤
    │ Button terminal 1 ◄─── D6        │ (GPIO12)
    │ Button terminal 2 ◄─── GND       │
    └──────────────────────┘
    * Pullup is internal, no resistor needed


    ┌──────────────────────┐
    │  Buzzer (Active/Passive)        │
    │  8Ω Speaker (or piezo)           │
    ├──────────────────────┤
    │ (+) Terminal ◄─────── D5         │ (GPIO14)
    │ (-) Terminal ◄─────── GND        │
    └──────────────────────┘
    * Active buzzer: tone control via delay
    * Passive buzzer: PWM frequency needed (use tone())
```

---

## COMPONENT LIST

### 1. **Microcontroller**
```
Component: Wemos D1 Mini (ESP8266)
Voltage:   3.3V
Pins:      16 GPIO (8 usable without conflicts)
Features:  Built-in WiFi, USB-UART
```

### 2. **OLED Display**
```
Component: SSD1306 I2C Module
Size:      128x64 pixels
Interface: I2C
Voltage:   3.3V ONLY ⚠️
Address:   0x3C (default)
Pins:      SDA (GPIO4/D2), SCL (GPIO5/D1)
```

### 3. **Push Button**
```
Component: Tactile push button switch
Type:      Momentary contact
Voltage:   3.3V logic level
Pins:      D6 (GPIO12) + GND
Pullup:    Internal (INPUT_PULLUP)
Size:      ~6mm x 6mm
```

### 4. **Buzzer**
```
Component: Active piezo buzzer
Voltage:   3-5V (works at 3.3V)
Pins:      D5 (GPIO14) + GND
Current:   ~30mA
Frequency: Fixed ~2kHz (or variable if passive)
Type:      Active (self-oscillating) RECOMMENDED
```

### 5. **Power Supply**
```
Source:    Micro-USB (via Wemos)
Output:    5V USB → 3.3V internal regulator
Options:   
  • Phone charger (5V 1A minimum)
  • USB power bank
  • USB-to-serial adapter
Current:   ~500mA typical (WiFi + OLED + buzzer)
```

---

## SCHEMATIC ASCII ART

```
    USB Power Input
    │
    ▼
┌─────────────────────────┐
│  Wemos D1 Mini USB      │
│  (with power regulator) │
└──┬────┬────┬────┬───────┘
   │    │    │    │
   │    │    │    └─ GND (common)
   │    │    │
   │    │    └─ 3.3V ──────────┬─────────┐
   │    │                      │         │
   │    └─ D1 (GPIO5) ─────────┼──┐      │
   │                           │  │ I2C  │
   └─ D2 (GPIO4) ─────────────┼──┤      │
                              │  │      │
        ┌──────────────────────┘  │      │
        │    ┌────────────────────┴──┐   │
        │    │                       │   │
        └────┴──────────────────────┬┴───┴───┐
                                    │         │
    [D5 - GPIO14 - Buzzer]          │ OLED    │
        │                           │ 0x3C    │
        ├─────────────────┐         │         │
        │                 │         │         │
      Buzzer (+)   Buzzer (-)      │         │
        │                 │         │ SDA/SCL │
        │                 ├────────→│ VCC/GND │
        │                 │         │         │
        └─────────────────┴─────────┴─────────┘
        
    [D6 - GPIO12 - Button]
        │
        ├─ Button Terminal
        │
        └─ GND
```

---

## PIN SAFETY ANALYSIS

### ✅ SAFE PINS (NO BOOT CONFLICTS)

| Pin   | GPIO | Use     | Boot Mode | Notes                  |
| ----- | ---- | ------- | --------- | ---------------------- |
| **D1** | 5    | I2C SCL | SPI CLK   | OK - pulled up         |
| **D2** | 4    | I2C SDA | SPI DATA  | OK - pulled up         |
| **D5** | 14   | Buzzer  | Normal    | OK - all modes safe    |
| **D6** | 12   | Button  | Normal    | OK - all modes safe    |

### ⚠️ UNSAFE PINS (BOOT CONFLICTS)

| Pin | GPIO | Issue                                |
| --- | ---- | ------------------------------------ |
| D3  | 0    | Pulled HIGH for normal boot         |
| D8  | 15   | Pulled LOW for normal boot          |
| D0  | 16   | No pullup, may cause issues         |

### ❌ RESERVED PINS (DO NOT USE)

| Pin | Purpose           |
| --- | ----------------- |
| RX  | UART Receive      |
| TX  | UART Transmit     |
| GND | Power Ground      |
| 3V3 | Power Supply      |

---

## POWER CONSIDERATIONS

### Current Draw Estimation

```
Component         Typical Current   Peak Current
─────────────────────────────────────────────
ESP8266 (idle)    ~15 mA           ~160 mA (WiFi)
OLED display      ~10 mA           ~15 mA
Buzzer (OFF)      0 mA             ~30 mA (ON)
Button            0 mA             0 mA

Total (Idle)      ~25 mA           
Total (Peak)      ~205 mA          
```

### Power Supply Recommendation

```
Voltage:    5V USB (regulated to 3.3V internally)
Current:    1A minimum (1000mA) for stable operation
           500mA minimum (will work but may reset)

USB Cable:  Short, high quality (voltage drop issues)
Power Bank: 5V output, 1A minimum
Charger:    Any standard USB charger 5V 1A+
```

---

## I2C CONFIGURATION

### Wire Library Setup
```cpp
#define OLED_SDA_PIN 4   // GPIO4 (D2)
#define OLED_SCL_PIN 5   // GPIO5 (D1)

Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
// Speed: 100kHz default (safe for OLED)
```

### I2C Address
```
OLED Module:  0x3C (most common)
Alternative:  0x3D (if jumper set differently)

To scan:
  Wire.begin();
  for (int addr = 0x20; addr < 0x7F; addr++) {
    if (Wire.status == 0) Serial.println(addr, HEX);
  }
```

---

## TESTING CHECKLIST

### Hardware Verification

- [ ] Wemos D1 Mini powers on (LED lights)
- [ ] OLED display lights up (shows content)
- [ ] Button press detected in serial monitor
- [ ] Buzzer produces sound when triggered
- [ ] No smoke or burning smell (power issues)

### Voltage Measurements

- [ ] 3.3V output stable (multimeter)
- [ ] OLED VCC = 3.3V ✓
- [ ] No voltage spikes on I2C lines
- [ ] Button pulled HIGH when not pressed

### Serial Output

```
Expected on startup:
[SETUP] Complete
[DISPLAY] Initialized
[STATE] -> BOOT
```

---

## TROUBLESHOOTING

### OLED Not Displaying

**Symptom:** Screen blank or no display

**Solutions:**
1. Check I2C address (0x3C vs 0x3D)
2. Verify SDA/SCL connections
3. Confirm 3.3V voltage (not 5V!)
4. Check for loose wires
5. Test with I2C scanner example

### Button Not Responding

**Symptom:** Button press not detected

**Solutions:**
1. Verify GPIO12 connection to button
2. Check GND connection solid
3. Confirm INPUT_PULLUP enabled
4. Test with simple digitalRead() sketch

### Buzzer Not Working

**Symptom:** No sound output

**Solutions:**
1. Check GPIO14 delivers voltage
2. Verify buzzer polarity (+/- correct)
3. Confirm buzzer is active type
4. Test with digitalWrite(HIGH/LOW)
5. Measure current draw (should be ~30mA)

### Wemos Not Programming

**Symptom:** Upload fails or times out

**Solutions:**
1. Check USB cable quality
2. Hold RST button during upload
3. Set baud rate to 460800
4. Use shorter USB cable
5. Try different USB port

---

## CABLE SPECIFICATIONS

### I2C Cables
```
Type:       Twisted pair or flat ribbon
Length:     Max 1-2 meters
Gauge:      22AWG or thicker
Shield:     Optional (helps with interference)
Resistance: <100Ω total for I2C lines
```

### Button Wire
```
Type:       Single strand or twisted
Length:     Any (short preferred <10cm)
Gauge:      22AWG minimum
Color:      Green or Black for GND
```

### Buzzer Wires
```
Type:       Single strand or twisted
Length:     <5cm preferred
Gauge:      22AWG minimum
Color:      Red for +, Black for -
```

---

## FINALIZED PIN MAPPING (FOR CODE)

```cpp
// config.h
#define OLED_SDA_PIN    4       // GPIO4  (D2)
#define OLED_SCL_PIN    5       // GPIO5  (D1)
#define BTN_PIN        12       // GPIO12 (D6)
#define BUZZER_PIN     14       // GPIO14 (D5)

// I2C Configuration
#define OLED_ADDR      0x3C     // I2C Address
#define SCREEN_WIDTH   128      // Pixels
#define SCREEN_HEIGHT   64      // Pixels

// Timing (milliseconds)
#define BTN_SHORT_PRESS     100      // Debounce
#define BTN_LONG_PRESS_3S  3000      // Setup Mode
#define BTN_LONG_PRESS_6S  6000      // Reset WiFi
#define BTN_LONG_PRESS_10S 10000     // Factory Reset

// Display
#define OLED_SLEEP_TIMEOUT  10000    // 10 seconds

// Buzzer Tones
#define BUZZER_BEEP_SHORT   100      // ms
#define BUZZER_BEEP_MEDIUM  300      // ms
#define BUZZER_BEEP_LONG    800      // ms
```

---

## ASSEMBLY SEQUENCE

1. **Verify components** - Check all parts present
2. **Connect OLED** - I2C on pins D1/D2 + 3.3V
3. **Connect Button** - D6 + GND (with pullup)
4. **Connect Buzzer** - D5 + GND
5. **Power connection** - USB via Wemos D1
6. **Serial monitor** - Check output at 115200 baud
7. **Test each component** - Button, Buzzer, Display
8. **Load firmware** - Via platformio upload
9. **Verify operation** - Check state transitions

---

**Diagram Version**: 1.0 FINAL
**Created**: 21 Desember 2025
**Status**: ✅ Ready for Implementation
