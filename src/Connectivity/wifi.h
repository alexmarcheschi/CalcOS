//Copyright (c) 2026, Alex Marcheschi. All rights reserved.

#include <Arduino.h>
#include <vector>
#include <WiFi.h>

#ifndef wifi_h
#define wifi_h

std::vector<String> ScanWifi();
wl_status_t ConnectToWifi(int WifiIndex, const char* pass);
void DisconnectToWifi();

#endif
