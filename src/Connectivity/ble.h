#include <Arduino.h>
#ifndef BLE_H
#define BLE_H

#include <string>

void InitBLE();
void StopBLE();
void BLEASCIIReciverLoop();
bool IsBLEConnected();
bool SendBLEChatMessage(const std::string& Message);
std::string GetBLEPeerAddress();

#endif
