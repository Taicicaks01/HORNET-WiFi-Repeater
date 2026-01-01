#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <vector>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WiFiUdp.h>

struct ClientInfo {
  String ip;
  String mac;
};

class WiFiManagerCustom {
public:
  WiFiManagerCustom();

  // AP Mode (Setup)
  void beginAP();
  void stopAP();

  // Repeater Mode
  void beginRepeater(const String &ssid, const String &pass);
  void beginRepeater(const String &ssid, const String &pass, const String &apName);
  void stopRepeater();

  void update();
  bool isConnected() const { return WiFi.status() == WL_CONNECTED; }

  // Get info
  String getLocalIP();
  String getAPIP();
  String getGatewayIP();
  int getRSSI();
  int getConnectedClients();
  std::vector<ClientInfo> getClientList();
  String getUpstreamSSID();
  
  // WiFi Scan
  int scanNetworks();
  String getScannedSSID(int index);
  int getScannedRSSI(int index);
  bool getScannedEncryption(int index);

  void saveConfig(const String &ssid, const String &pass);
  void saveConfig(const String &ssid, const String &pass, const String &apName);
  bool loadConfig(String &ssid, String &pass);
  bool loadConfig(String &ssid, String &pass, String &apName);
  bool hasConfig();
  void clearConfig();

private:
  ESP8266WebServer server;
  WiFiUDP dnsUdp;
  unsigned int dnsPort = 53;

  void setupWebServer();
  void setupRepeaterAP();
  void startDnsProxy();

public:
  void handleDnsRequest();
};

#endif
