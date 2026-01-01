# 🗺️ STATE MACHINE DIAGRAM - HORNET WiFi Repeater

## VISUAL STATE DIAGRAM

```
                              ┌─────────────────────────────────────┐
                              │                                     │
                              │        WAIT FOR BUTTON (2s)        │
                              │                                     │
                              └──────────────┬──────────────────────┘
                                             │
                                             │ No press
                                             ▼
        ┏━━━━━━━━━━━━━┓                ┌──────────────────┐
        ┃   FACTORY   ┃                │                  │
        ┃   RESET     ┃                │  NORMAL_MODE     │ ◄─── PRIMARY TARGET
        ┃ ESP.restart ┃ ◄─────────┐    │  (Repeater ON)   │
        ┗━━━━━━━━━━━━━┛    10s    │    │  - Monitor WiFi  │
                                  │    │  - Auto sleep    │
                                  │    │    after 10s      │
            ▲                     │    │                  │
            │                     │    └────────┬─────────┘
            │ Hold button         │             │
            │ 10 seconds          │             │ WiFi lost
            │                     │             │ OR press 6s
      ┏─────────────┐             │             ▼
      │   BUTTON    │             │      ┌──────────────┐
      │   HANDLER   │─────────────┘      │ DISCONNECT   │
      │             │         6s         │              │
      └──────┬──────┘ press           │ Trying to     │
             │                         │ reconnect (5x)│
             │                         └──────┬───────┘
             │                                │
             │ 3s press                       │ Success
             │                                │ OR max retry
             ▼                                │
      ┌──────────────────────────────────────┼─────┐
      │        SETUP_MODE                    │     │
      │  ┌──────────────────────────────┐    │     │
      │  │ • Display WiFi QR code       │    │     │
      │  │ • Start AP: Hornet-WiFi      │    │     │
      │  │ • Web server active          │    │     │
      │  │ • Buzzer: setup beep         │    │     │
      │  └──────────────────────────────┘    │     │
      │           ▲                          │     │
      │           │ Hold 3s again            │     │
      │           └──────────────────────────┘     │
      │                                            │
      │         WiFi connected                     │
      │         OR manual save                     │
      │                                            │
      └──────────────────────┬────────────────────┘
                             │
                             ▼
                      ┌──────────────────────┐
                      │  CONNECTING          │
                      │  ┌────────────────┐  │
                      │  │ Timeout: 15s   │  │
                      │  │ Retry: 5x max  │  │
                      │  │ Buzzer: waiting│  │
                      │  └────────────────┘  │
                      └──────────┬───────────┘
                                 │
                    ┌────────────┴────────────┐
                    │                         │
                    │ Success               Fail
                    │                         │
                    ▼                         ▼
            ┌───────────────┐      ┌──────────────────┐
            │ Long beep ✓   │      │ → DISCONNECT     │
            │ → NORMAL_MODE │      │   (retry logic)  │
            └───────────────┘      └──────────────────┘
```

---

## DETAILED STATE BEHAVIORS

### 📍 STATE: BOOT
```
Entry:
  - Show boot animation (HORNET logo)
  - Beep power-on sound
  
Update:
  - Wait 3 seconds
  
Exit:
  - Clear screen
  
Next: → STATE_CHECK_BUTTON
```

### 📍 STATE: CHECK_BUTTON
```
Entry:
  - Display "Press button for setup"
  - Reset button state
  
Update:
  - Monitor button press
  - Timeout after 2 seconds
  
Exit:
  - None
  
Next: 
  - Button pressed → STATE_SETUP_MODE
  - Timeout → STATE_NORMAL_MODE
```

### 📍 STATE: SETUP_MODE
```
Entry:
  - Display "Scan QR Code"
  - Start WiFi AP (Hornet-WiFi)
  - Start web server
  - Buzzer: beep setup mode
  
Update:
  - Monitor for WiFi credentials
  - Listen for web form submission
  - Check button (can exit with 3s hold)
  
Exit:
  - Save credentials to LittleFS
  - Stop WiFi AP
  
Next:
  - Credentials received → STATE_CONNECTING
  - Hold 3s again → STATE_NORMAL_MODE (skip)
```

### 📍 STATE: CONNECTING
```
Entry:
  - Display "Connecting..."
  - Buzzer: slow beep pattern
  - Reset retry counter
  
Update:
  - Check WiFi status
  - Timeout after 15 seconds
  - Increment retry counter
  
Exit:
  - Clear status message
  
Next:
  - WiFi connected → STATE_NORMAL_MODE (beep long ✓)
  - Timeout & retry < 5 → STATE_CONNECTING (retry)
  - Timeout & retry = 5 → STATE_DISCONNECT
```

### 📍 STATE: NORMAL_MODE ⭐ (DEFAULT)
```
Entry:
  - Display "WiFi Active"
  - Buzzer: success beep
  - Start repeater functionality
  
Update:
  - Monitor WiFi status continuously
  - Monitor button presses:
    * Short press → Wake OLED
    * 6s hold → STATE_DISCONNECT (reset WiFi)
    * 10s hold → STATE_FACTORY_RESET
  - Handle OLED sleep timeout (10s)
  
Exit:
  - None
  
Next:
  - WiFi lost → STATE_DISCONNECT
  - Button 6s → STATE_DISCONNECT (reset WiFi)
  - Button 10s → STATE_FACTORY_RESET
```

### 📍 STATE: DISCONNECT
```
Entry:
  - Display "WiFi Lost"
  - Buzzer: error pattern (fast beeps)
  - Reset retry counter
  
Update:
  - Wait 5 seconds
  - Increment retry counter
  - Check if should reconnect
  
Exit:
  - Clear message
  
Next:
  - Retry available (< 5) → STATE_CONNECTING
  - Max retries reached → STATE_DISCONNECT (stay)
  - Manual button press → STATE_SETUP_MODE (3s)
```

### 📍 STATE: CUSTOM_TEXT
```
Entry:
  - Display custom message from web
  - Wake OLED
  
Update:
  - Monitor for timeout (10s)
  
Exit:
  - Sleep OLED
  
Next:
  - Timeout → STATE_NORMAL_MODE (sleep mode)
  - Button press → Wake OLED (reset timeout)
```

### 📍 STATE: FACTORY_RESET
```
Entry:
  - Display "FACTORY RESET"
  - Buzzer: rapid continuous beeps
  
Update:
  - Clear all LittleFS settings
  - Wait 2 seconds
  
Exit:
  - None (device restarts)
  
Next:
  - → ESP.restart() → Boot again
```

---

## STATE TRANSITION TABLE

| From              | Trigger                    | To                | Action           |
| ----------------- | -------------------------- | ----------------- | ---------------- |
| BOOT              | Timeout 3s                 | CHECK_BUTTON      | Wait for input   |
| CHECK_BUTTON      | Button pressed 3s          | SETUP_MODE        | Show QR          |
| CHECK_BUTTON      | Timeout 2s                 | NORMAL_MODE       | Start repeater   |
| SETUP_MODE        | WiFi connected             | CONNECTING        | Validate         |
| SETUP_MODE        | Button hold 3s again       | NORMAL_MODE       | Skip setup       |
| CONNECTING        | WiFi success               | NORMAL_MODE       | Beep long        |
| CONNECTING        | Timeout + retry available  | CONNECTING        | Retry            |
| CONNECTING        | Timeout + max retries      | DISCONNECT        | Give up          |
| NORMAL_MODE       | WiFi lost                  | DISCONNECT        | Notify user      |
| NORMAL_MODE       | Button hold 6s             | DISCONNECT        | Reset WiFi       |
| NORMAL_MODE       | Button hold 10s            | FACTORY_RESET     | Wipe device      |
| DISCONNECT        | Retry available            | CONNECTING        | Reconnect        |
| DISCONNECT        | Button hold 3s             | SETUP_MODE        | Re-setup         |
| CUSTOM_TEXT       | Timeout 10s                | NORMAL_MODE       | Back to sleep    |
| FACTORY_RESET     | Complete                  | BOOT              | Restart          |

---

## ⏱️ TIMEOUT VALUES

| State          | Timeout Value | Action                      |
| -------------- | ------------- | --------------------------- |
| BOOT           | 3000ms        | → CHECK_BUTTON              |
| CHECK_BUTTON   | 2000ms        | → NORMAL_MODE               |
| CONNECTING     | 15000ms       | → DISCONNECT (if fail)      |
| DISCONNECT     | 5000ms        | → CONNECTING (retry)        |
| NORMAL_MODE    | (repeater ON) | Continuous monitoring       |
| CUSTOM_TEXT    | 10000ms       | → NORMAL_MODE (sleep)       |
| FACTORY_RESET  | 2000ms        | → ESP.restart()             |

---

## 🔔 BUZZER SOUNDS AT EACH STATE

| State           | Sound Pattern          | Meaning          |
| --------------- | ---------------------- | ---------------- |
| BOOT entry      | 1x short beep          | Power ON ✓       |
| SETUP_MODE      | 1x short beep          | Setup ready      |
| CONNECTING      | Slow beeps (~1/sec)    | Waiting...       |
| NORMAL_MODE     | 1x long beep           | Connected ✓      |
| DISCONNECT      | 4x fast beeps          | Error/Lost WiFi  |
| FACTORY_RESET   | 10x rapid beeps        | Warning!         |

---

## 📺 DISPLAY MESSAGES AT EACH STATE

| State           | Primary Line    | Secondary Line       | Tertiary Line      |
| --------------- | --------------- | -------------------- | ------------------ |
| BOOT            | "HORNET"        | "REPEATER"           | "v1.0 Booting..."  |
| CHECK_BUTTON    | "Waiting..."    | "Press button..."    | "Hold 3s for setup"|
| SETUP_MODE      | "=== SETUP ===" | "Scan QR with phone" | "SSID: Hornet-WiFi"|
| CONNECTING      | "Connecting..." | "Please wait..."     | (animated dots)    |
| NORMAL_MODE     | "=== ACTIVE ===" | "WiFi Active"        | "Press to wake"    |
| CUSTOM_TEXT     | "=== MESSAGE ===" | (user text)         |                    |
| DISCONNECT      | "=== WARNING ===" | "WiFi Lost"         | "Reconnecting..."  |
| FACTORY_RESET   | (blank, then)   | "FACTORY RESET"      |                    |

---

## 🎯 KEY DESIGN PRINCIPLES

1. **Non-Blocking** - Tidak ada `delay()` yang panjang
2. **Responsive** - Button terdeteksi dalam 20ms
3. **Safe Transitions** - Setiap state ada exit handler
4. **Default Behavior** - NORMAL_MODE adalah target utama
5. **User Feedback** - Visual (OLED) + Audio (Buzzer)
6. **Recovery** - Auto-reconnect sampai 5x
7. **Graceful Degradation** - WiFi lost tidak crash

---

## 🔍 DEBUG TIPS

Serial output akan menampilkan:
```
[STATE] -> BOOT
[STATE] -> CHECK_BUTTON
[STATE] -> NORMAL_MODE
[BTN] Pressed
[BTN] Setup Mode (3s)
[BTN] Reset WiFi (6s)
[BTN] Factory Reset (10s)
[DISPLAY] Wake
[DISPLAY] Sleep
```

Monitor dengan: `pio device monitor`

---

*Diagram dibuat: 21 Desember 2025*
*Versi: 1.0 FINAL*
