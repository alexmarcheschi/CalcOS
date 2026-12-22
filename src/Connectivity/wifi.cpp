//Copyright (c) 2026, Alex Marcheschi. All rights reserved.

#include <Arduino.h>
#include <WiFi.h>
#include <vector>

#include "../RAM/temp_memory.h"

std::vector<String>Wifis;
String WifisSSID;

std::vector<String> ScanWifi(){
  Serial.println("==Wifi Scanning Beginning==");
  Wifis.clear();
  WiFi.mode(WIFI_STA);
  // Stop a previous timed-out connection attempt before starting a new scan.
  WiFi.disconnect(false, false);
  delay(100);
  WiFi.scanDelete();
  int numSsid = WiFi.scanNetworks();

  std::vector<String> WifiContainer;

  Serial.print("SSID List:");
  Serial.println(numSsid);
  if (numSsid < 0) {
    Serial.println("Scansione Wi-Fi non riuscita.");
    WiFi.scanDelete();
    return WifiContainer;
  }
  for (int thisNet = 0; thisNet<numSsid; thisNet++) {
    Serial.print(thisNet);
    Serial.print(") Network: ");
    Serial.println(WiFi.SSID(thisNet));
    WifiContainer.push_back(WiFi.SSID(thisNet));
  }

  Wifis = WifiContainer;
  return WifiContainer;
}

wl_status_t ConnectToWifi(int WifiIndex, const char* pass){
  if (WifiIndex < 0 || WifiIndex >= static_cast<int>(Wifis.size())) {
    return WL_CONNECT_FAILED;
  }

  WifisSSID = Wifis[WifiIndex];
  const String password = pass != nullptr ? String(pass) : String();

  Serial.print("Connecting to ");
  Serial.print(WifisSSID);
  Serial.print(" (password length: ");
  Serial.print(password.length());
  Serial.println(")");
  WiFi.mode(WIFI_STA);
  if (password.isEmpty()) {
    WiFi.begin(WifisSSID.c_str());
  } else {
    WiFi.begin(WifisSSID.c_str(), password.c_str());
  }

  const unsigned long timeout = millis() + 15000;
  while (WiFi.status() != WL_CONNECTED && millis() < timeout) {
    delay(100);
  }

  if(WiFi.status() == WL_CONNECTED){
    Serial.print("Connected to ");
    Serial.println(WifisSSID);

    SetIsConnectedToWifi(true);
    SetWifiConnectedName(WifisSSID.c_str());
  } else {
    const wl_status_t connectionStatus = WiFi.status();
    Serial.print("Wi-Fi connection failed, status: ");
    Serial.println(static_cast<int>(connectionStatus));
    WiFi.disconnect(false, false);
    SetIsConnectedToWifi(false);
    SetWifiConnectedName("");
    return connectionStatus;
  }

  return WL_CONNECTED;
}

void DisconnectToWifi(){
  Serial.print("Disconnected from WiFi");
  WiFi.disconnect();
  SetIsConnectedToWifi(false);
  SetWifiConnectedName("");
}
