# WiFi Repeater Internet Sharing Troubleshooting

## Checklist untuk Debug

### 1. **Upstream Connection**
```
Serial log harus show:
[WiFi] Connected! IP: 192.168.1.x
[WiFi] Upstream DNS: 192.168.1.1 (atau DNS lain)
```
✓ Jika ada → upstream OK

### 2. **AP Status**
```
Serial log harus show:
[WiFi] Repeater AP: HORNET-REPEATER
[WiFi] AP IP: 192.168.4.1
[WiFi] AP DHCP configured - Gateway: 192.168.4.1
[WiFi] NAPT enabled - Internet sharing active!
[WiFi] Repeater mode ready!
```
✓ Jika ada → AP OK

### 3. **Client Connection Test**

**From your phone/laptop:**
1. Connect ke WiFi "HORNET-REPEATER" password "12345678"
2. Check IP yang didapat:
   - Should be: 192.168.4.x (like 192.168.4.2, 192.168.4.3, dst)
   - Gateway: 192.168.4.1
   - DNS: should auto-resolve

3. **Ping test:**
   ```
   ping 192.168.4.1          # Ping AP (should reply)
   ping 192.168.1.1          # Ping upstream router (should reply if NAPT works)
   ping 8.8.8.8              # Ping Google DNS
   ping google.com           # DNS resolve test
   ```

### 4. **Common Issues & Fixes**

#### Issue: No IP dari DHCP
- **Cause**: DHCP server tidak running di AP
- **Solution**: Sudah di-fix dengan `WiFi.softAPConfig()`

#### Issue: IP dapat tapi ga bisa ping 192.168.4.1
- **Cause**: AP gateway tidak set correctly
- **Solution**: Sudah di-fix dengan `WiFi.softAPConfig(apIP, gateway, subnet)`

#### Issue: Bisa ping 192.168.4.1 tapi ga bisa internet
- **Cause**: NAPT tidak aktif atau routing salah
- **Solution**: Check serial log apakah "NAPT enabled" keluar
- **Alternative**: Coba dengan static DNS: 8.8.8.8

#### Issue: NAPT enabled tapi ga dapat internet
- **Possible causes**:
  1. Upstream WiFi tidak stable
  2. DNS tidak resolve
  3. Firewall upstream router block NAT
  4. Buffer/memory issue

### 5. **Serial Monitor Check**

Start monitor setelah boot:
```
$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe device monitor --project-dir 'c:\Users\WAYAN\Downloads\Gadget esp\Gadget wifi Repeater\Hornet Repeater'
```

Look for these patterns in order:
1. `[WiFi] Connecting to upstream` ← connecting phase
2. `[WiFi] Connected! IP: 192.168.1.x` ← upstream connected
3. `[WiFi] Repeater AP: HORNET-REPEATER` ← AP started
4. `[WiFi] AP DHCP configured` ← DHCP configured
5. `[WiFi] NAPT enabled` ← NAT activated
6. `[WiFi] Repeater mode ready!` ← Ready!

### 6. **Next Steps if Still No Internet**

If masih ga ada internet:

**Option A: Check if NAPT library is available**
- Try add: `-D LWIP_NAT=1` to build flags

**Option B: Try alternative implementation**
- Instead of NAPT, implement manual routing table
- Forward all packets dari AP subnet ke upstream

**Option C: Use mDNS**
- Implement mDNS client/responder untuk DNS resolution

---

## Commands untuk Test

### Monitor serial output
```powershell
cd $env:USERPROFILE\.platformio\penv\Scripts
.\platformio.exe device monitor --project-dir 'c:\Users\WAYAN\Downloads\Gadget esp\Gadget wifi Repeater\Hornet Repeater' --baud 115200
```

### Test from phone (after connecting to HORNET-REPEATER)
```bash
# Android/Linux/Mac terminal
ping 192.168.4.1
ping 8.8.8.8
nslookup google.com    # or: ping google.com

# Windows
ping 192.168.4.1
ping 8.8.8.8
nslookup google.com
```
