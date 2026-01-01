#include "wifi_manager.h"
#include <LittleFS.h>
extern "C" {
  #include "user_interface.h"
  #include "lwip/dns.h"
}

// Direct SDK NAPT functions
extern "C" void ip_napt_enable(u32_t addr, int enable);
extern "C" void ip_napt_enable_no(u8_t number, int enable);
extern "C" int ip_napt_init(uint16_t max_nat, uint8_t max_portmap);

WiFiManagerCustom::WiFiManagerCustom() : server(80) {}

// ===== AP MODE (Setup) =====
void WiFiManagerCustom::beginAP() {
  Serial.println("[WiFi] Starting AP mode: HORNET-SETUP");
  WiFi.mode(WIFI_AP);
  WiFi.softAP("HORNET-SETUP", "12345678");

  setupWebServer();
  server.begin();
  Serial.println("[WiFi] AP IP: " + WiFi.softAPIP().toString());
}

void WiFiManagerCustom::stopAP() {
  Serial.println("[WiFi] Stopping AP mode");
  server.stop();
  WiFi.softAPdisconnect(true);
}

// ===== REPEATER MODE =====
void WiFiManagerCustom::beginRepeater(const String &ssid, const String &pass) {
  beginRepeater(ssid, pass, "HORNET-REPEATER");
}

void WiFiManagerCustom::beginRepeater(const String &ssid, const String &pass, const String &apName) {
  Serial.println("[WiFi] Starting repeater mode: " + ssid);
  WiFi.mode(WIFI_AP_STA);
  
  // Connect to upstream WiFi
  WiFi.begin(ssid.c_str(), pass.c_str());
  
  // Wait for connection (max 10 seconds)
  Serial.print("[WiFi] Connecting to upstream");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println("");
  
  if(WiFi.status() == WL_CONNECTED) {
    Serial.println("[WiFi] Connected! IP: " + WiFi.localIP().toString());
    
    // Start AP for clients with custom name
    WiFi.softAP(apName.c_str(), "12345678");
    Serial.println("[WiFi] Repeater AP: " + apName);
    Serial.println("[WiFi] AP IP: " + WiFi.softAPIP().toString());
    
    // Configure AP DHCP server with proper DNS
    IPAddress apIP(192, 168, 4, 1);
    IPAddress gateway = apIP;
    IPAddress subnet(255, 255, 255, 0);
    
    // Default DHCP will hand out gateway as DNS (192.168.4.1)
    WiFi.softAPConfig(apIP, gateway, subnet);

    // Force upstream DNS servers (for our DNS proxy and any internal lookups)
    ip_addr_t dns_up1, dns_up2;
    IP4_ADDR(&dns_up1, 8, 8, 8, 8);   // Google DNS
    IP4_ADDR(&dns_up2, 1, 1, 1, 1);   // Cloudflare DNS
    dns_setserver(0, &dns_up1);
    dns_setserver(1, &dns_up2);

    // Start lightweight DNS proxy so clients can resolve domains
    startDnsProxy();

    Serial.println("[WiFi] AP configured");
    Serial.println("[WiFi]   AP IP: " + apIP.toString());
    Serial.println("[WiFi]   Gateway/DNS: " + gateway.toString());
    Serial.println("[WiFi]   Upstream: " + WiFi.localIP().toString());
    
    // Enable NAPT using lwip_nat_arduino library
    delay(500); // Let everything stabilize
    
    Serial.println("[WiFi] Free heap: " + String(ESP.getFreeHeap()) + " bytes");
    
    // Enable NAPT using direct SDK functions
    Serial.println("[WiFi] Initializing NAPT (direct SDK access)...");
    
    ip_napt_init(512, 8);  // 512 NAT entries, 8 port mappings
    ip_napt_enable_no(SOFTAP_IF, 1);
    
    Serial.println("[WiFi] ✅ NAPT enabled via SDK!");
    Serial.println("[WiFi] Internet sharing should now work");
    Serial.println("[WiFi] Final heap: " + String(ESP.getFreeHeap()));
    
    delay(500);
    Serial.println("[WiFi] Repeater ready for connections!");
    Serial.println("[WiFi] Free heap after setup: " + String(ESP.getFreeHeap()) + " bytes");
    
  } else {
    Serial.println("[WiFi] Failed to connect to upstream!");
    // Tetap start AP mode untuk re-setup
    WiFi.softAP(apName.c_str(), "12345678");
  }
  
  // Setup web server HANYA di repeater mode (untuk minimal memory usage)
  setupWebServer();
  server.begin();
}

void WiFiManagerCustom::stopRepeater() {
  Serial.println("[WiFi] Stopping repeater mode");
  server.stop();
  WiFi.disconnect(false);
  WiFi.softAPdisconnect(false);
}

void WiFiManagerCustom::setupRepeaterAP() {
  WiFi.softAP("HORNET-REPEATER", "12345678");
  Serial.println("[WiFi] Repeater AP started");
}

// ===== WEB SERVER =====
void WiFiManagerCustom::setupWebServer() {
  // Root page - Setup interface
  server.on("/", [this]() {
    String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width,initial-scale=1'>";
    html += "<title>HORNET WiFi Repeater Setup</title>";
    html += "<style>body{font-family:Arial,sans-serif;background:#1a1a1a;color:#fff;margin:0;padding:20px}";
    html += ".container{max-width:600px;margin:0 auto;background:#2d2d2d;padding:20px;border-radius:10px;box-shadow:0 4px 6px rgba(0,0,0,0.3)}";
    html += "h1{color:#ffa500;text-align:center;margin-bottom:20px}h2{color:#fff;border-bottom:2px solid #ffa500;padding-bottom:10px}";
    html += ".status{background:#3a3a3a;padding:15px;border-radius:5px;margin:15px 0}.status-item{display:flex;justify-content:space-between;margin:8px 0}";
    html += ".network{background:#3a3a3a;padding:12px;margin:8px 0;border-radius:5px;cursor:pointer;transition:background 0.3s}";
    html += ".network:hover{background:#4a4a4a}.network-name{font-weight:bold;color:#ffa500}.network-rssi{color:#888;font-size:0.9em}";
    html += "input,select{width:100%;padding:10px;margin:8px 0;background:#3a3a3a;border:1px solid #555;color:#fff;border-radius:5px;box-sizing:border-box}";
    html += "button{background:#ffa500;color:#000;border:none;padding:12px 24px;font-size:16px;font-weight:bold;border-radius:5px;cursor:pointer;width:100%;margin-top:10px}";
    html += "button:hover{background:#ff8c00}.loading{text-align:center;padding:20px;color:#888}";
    html += ".icon{font-size:1.5em;margin-right:10px}";
    html += "</style></head><body><div class='container'>";
    html += "<h1>🐝 HORNET WiFi Repeater</h1>";
    
    // Status section
    html += "<h2>Status</h2><div class='status'>";
    if(isConnected()) {
      html += "<div class='status-item'><span>✅ Connected to:</span><span style='color:#ffa500'>" + getUpstreamSSID() + "</span></div>";
      html += "<div class='status-item'><span>📡 Signal:</span><span>" + String(getRSSI()) + " dBm</span></div>";
      html += "<div class='status-item'><span>🌐 Local IP:</span><span>" + getLocalIP() + "</span></div>";
    } else {
      html += "<div class='status-item'><span>❌ Not Connected</span></div>";
    }
    html += "<div class='status-item'><span>📶 AP IP:</span><span>" + getAPIP() + "</span></div>";
    html += "<div class='status-item'><span>👥 Connected Clients:</span><span>" + String(getConnectedClients()) + "</span></div>";
    html += "</div>";
    
    // WiFi Setup section
    html += "<h2>WiFi Setup</h2>";
    html += "<button onclick='scanWifi()' id='scanBtn'>🔍 Scan WiFi Networks</button>";
    html += "<div id='networks'></div>";
    html += "<form id='setupForm' style='margin-top:20px'>"; 
    html += "<input type='text' id='ssid' name='ssid' placeholder='WiFi SSID' required>";
    html += "<input type='password' id='pass' name='pass' placeholder='WiFi Password'>";
    html += "<input type='text' id='apname' name='apname' placeholder='Custom AP Name (optional)' value='HORNET-REPEATER'>";
    html += "<button type='submit'>💾 Save & Connect</button>";
    html += "</form>";
    
    html += "</div>";
    html += "<script>";
    html += "function scanWifi(){document.getElementById('scanBtn').disabled=true;document.getElementById('scanBtn').innerHTML='⏳ Scanning...';";
    html += "fetch('/scan').then(r=>r.json()).then(data=>{let html='';";
    html += "data.networks.forEach(n=>{html+=`<div class='network' onclick='selectNetwork(\"${n.ssid}\")'><div class='network-name'>${n.encryption?'🔒':'🔓'} ${n.ssid}</div><div class='network-rssi'>${n.rssi} dBm</div></div>`;});";
    html += "document.getElementById('networks').innerHTML=html;document.getElementById('scanBtn').disabled=false;document.getElementById('scanBtn').innerHTML='🔍 Scan WiFi Networks';});}";
    html += "function selectNetwork(ssid){document.getElementById('ssid').value=ssid;}";
    html += "document.getElementById('setupForm').onsubmit=function(e){e.preventDefault();let ssid=document.getElementById('ssid').value;let pass=document.getElementById('pass').value;let apname=document.getElementById('apname').value;";
    html += "fetch('/setup?ssid='+encodeURIComponent(ssid)+'&pass='+encodeURIComponent(pass)+'&apname='+encodeURIComponent(apname)).then(()=>{alert('Saved! Device will restart...');});};";
    html += "</script></body></html>";
    
    server.send(200, "text/html", html);
  });
  
  // Scan endpoint - return available networks as JSON
  server.on("/scan", [this]() {
    int n = scanNetworks();
    String json = "{\"networks\":[";
    for(int i = 0; i < n; i++) {
      if(i > 0) json += ",";
      json += "{";
      json += "\"ssid\":\"" + getScannedSSID(i) + "\",";
      json += "\"rssi\":" + String(getScannedRSSI(i)) + ",";
      json += "\"encryption\":" + String(getScannedEncryption(i) ? "true" : "false");
      json += "}";
    }
    json += "]}";
    server.send(200, "application/json", json);
  });

  // Setup endpoint - save WiFi config
  server.on("/setup", [this]() {
    String ssid = server.arg("ssid");
    String pass = server.arg("pass");
    String apname = server.arg("apname");
    if(apname.length() == 0) apname = "HORNET-REPEATER";

    saveConfig(ssid, pass, apname);
    
    server.send(200, "text/plain", "Saved! Rebooting...");
    delay(1000);
    ESP.restart();
  });

  // Status endpoint - get device info
  server.on("/status", [this]() {
    String json = "{";
    json += "\"connected\":" + String(isConnected() ? "true" : "false") + ",";
    json += "\"ssid\":\"" + getUpstreamSSID() + "\",";
    json += "\"ip\":\"" + getLocalIP() + "\",";
    json += "\"rssi\":" + String(getRSSI()) + ",";
    json += "\"clients\":" + String(getConnectedClients());
    json += "}";
    server.send(200, "application/json", json);
  });
}

// ===== UTILITIES =====
void WiFiManagerCustom::update() {
  server.handleClient();
}

String WiFiManagerCustom::getLocalIP() {
  if (WiFi.status() == WL_CONNECTED) {
    return WiFi.localIP().toString();
  }
  return "0.0.0.0";
}

String WiFiManagerCustom::getAPIP() {
  return WiFi.softAPIP().toString();
}

String WiFiManagerCustom::getGatewayIP() {
  return WiFi.gatewayIP().toString();
}

int WiFiManagerCustom::getRSSI() {
  if (WiFi.status() == WL_CONNECTED) {
    return WiFi.RSSI();
  }
  return -100;
}

int WiFiManagerCustom::getConnectedClients() {
  return WiFi.softAPgetStationNum();
}

std::vector<ClientInfo> WiFiManagerCustom::getClientList() {
  std::vector<ClientInfo> clients;
  
  // ESP8266 client list retrieval
  struct station_info *station = wifi_softap_get_station_info();
  
  while (station != NULL) {
    ClientInfo client;
    
    // Convert IP
    char ip_str[16];
    snprintf(ip_str, sizeof(ip_str), "%d.%d.%d.%d",
             IP2STR(&station->ip));
    client.ip = String(ip_str);
    
    // Convert MAC
    char mac[18];
    snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
             station->bssid[0], station->bssid[1], station->bssid[2],
             station->bssid[3], station->bssid[4], station->bssid[5]);
    client.mac = String(mac);
    
    clients.push_back(client);
    station = STAILQ_NEXT(station, next);
  }
  
  wifi_softap_free_station_info();
  return clients;
}

// ===== CONFIG STORAGE =====
void WiFiManagerCustom::saveConfig(const String &ssid, const String &pass) {
  saveConfig(ssid, pass, "HORNET-REPEATER");
}

void WiFiManagerCustom::saveConfig(const String &ssid, const String &pass, const String &apName) {
  if (!LittleFS.begin()) {
    Serial.println("[LittleFS] Failed to mount");
    return;
  }

  File f = LittleFS.open("/wifi.txt", "w");
  if (!f) {
    Serial.println("[LittleFS] Failed to open wifi.txt");
    return;
  }

  f.println(ssid);
  f.println(pass);
  f.println(apName);
  f.close();
  
  Serial.println("[LittleFS] Config saved: " + ssid + " | AP: " + apName);
}

bool WiFiManagerCustom::loadConfig(String &ssid, String &pass) {
  String apName;
  return loadConfig(ssid, pass, apName);
}

bool WiFiManagerCustom::loadConfig(String &ssid, String &pass, String &apName) {
  if (!LittleFS.begin()) {
    Serial.println("[LittleFS] Failed to mount");
    return false;
  }
  
  if (!LittleFS.exists("/wifi.txt")) {
    Serial.println("[LittleFS] wifi.txt not found");
    return false;
  }

  File f = LittleFS.open("/wifi.txt", "r");
  if (!f) {
    Serial.println("[LittleFS] Failed to open wifi.txt");
    return false;
  }

  ssid = f.readStringUntil('\n');
  pass = f.readStringUntil('\n');
  apName = f.readStringUntil('\n');
  ssid.trim();
  pass.trim();
  apName.trim();
  if(apName.length() == 0) apName = "HORNET-REPEATER"; // Default

  f.close();
  Serial.println("[LittleFS] Config loaded: " + ssid + " | AP: " + apName);
  return true;
}

bool WiFiManagerCustom::hasConfig() {
  return LittleFS.begin() && LittleFS.exists("/wifi.txt");
}

void WiFiManagerCustom::clearConfig() {
  if (LittleFS.begin()) {
    if (LittleFS.remove("/wifi.txt")) {
      Serial.println("[LittleFS] Config cleared successfully");
    } else {
      Serial.println("[LittleFS] Failed to clear config");
    }
  }
}

// ===== WIFI SCAN =====
int WiFiManagerCustom::scanNetworks() {
  Serial.println("[WiFi] Scanning networks...");
  return WiFi.scanNetworks();
}

String WiFiManagerCustom::getScannedSSID(int index) {
  if(index < 0 || index >= WiFi.scanComplete()) return "";
  return WiFi.SSID(index);
}

int WiFiManagerCustom::getScannedRSSI(int index) {
  if(index < 0 || index >= WiFi.scanComplete()) return -100;
  return WiFi.RSSI(index);
}

bool WiFiManagerCustom::getScannedEncryption(int index) {
  if(index < 0 || index >= WiFi.scanComplete()) return true;
  return WiFi.encryptionType(index) != ENC_TYPE_NONE;
}

String WiFiManagerCustom::getUpstreamSSID() {
  if(WiFi.status() == WL_CONNECTED) {
    return WiFi.SSID();
  }
  return "Not connected";
}

// ===== DNS PROXY =====
void WiFiManagerCustom::startDnsProxy() {
  if(dnsUdp.begin(dnsPort)) {
    Serial.println("[DNS] Proxy started on port 53");
  } else {
    Serial.println("[DNS] Failed to start proxy");
  }
}

void WiFiManagerCustom::handleDnsRequest() {
  int packetSize = dnsUdp.parsePacket();
  if(packetSize == 0) return;

  // Read request dari client
  uint8_t dnsRequest[512];
  int len = dnsUdp.read(dnsRequest, 512);
  static uint32_t dnsReqCount = 0;
  dnsReqCount++;
  if (dnsReqCount <= 5) {
    Serial.print("[DNS] Req #");
    Serial.print(dnsReqCount);
    Serial.print(" from ");
    Serial.print(dnsUdp.remoteIP());
    Serial.print(":");
    Serial.println(dnsUdp.remotePort());
  }
  
  // Relay ke upstream DNS - coba 8.8.8.8 lalu 1.1.1.1
  IPAddress upstream1(8, 8, 8, 8);
  IPAddress upstream2(1, 1, 1, 1);

  // Use persistent UDP socket bound on STA (port auto) for upstream
  static WiFiUDP relayUdp;
  static bool relayInit = false;
  if (!relayInit) {
    relayUdp.begin(0); // any ephemeral port
    relayInit = true;
  }

  auto tryUpstream = [&](IPAddress target) {
    relayUdp.beginPacket(target, 53);
    relayUdp.write(dnsRequest, len);
    relayUdp.endPacket();

    unsigned long startTime = millis();
    while(millis() - startTime < 800) {
      if(relayUdp.parsePacket()) {
        uint8_t dnsResponse[512];
        int respLen = relayUdp.read(dnsResponse, 512);

        if (dnsReqCount <= 5) {
          Serial.print("[DNS] Resp len ");
          Serial.print(respLen);
          Serial.print(" from ");
          Serial.print(target);
          Serial.print(" to ");
          Serial.print(dnsUdp.remoteIP());
          Serial.print(":");
          Serial.println(dnsUdp.remotePort());
        }

        dnsUdp.beginPacket(dnsUdp.remoteIP(), dnsUdp.remotePort());
        dnsUdp.write(dnsResponse, respLen);
        dnsUdp.endPacket();
        return true;
      }
      yield();
    }
    return false;
  };

  bool ok = tryUpstream(upstream1);
  if (!ok) {
    ok = tryUpstream(upstream2);
  }
  if (!ok && dnsReqCount <= 5) {
    Serial.println("[DNS] Upstream timeout both DNS");
  }
}
