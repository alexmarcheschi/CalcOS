#include <Arduino.h>
#include <cstdio>
#include <cstring>
#include <string>

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "../Display/display.h"
#include "../Languages/localizations.h"


//WORK IN PROGRESS!
std::string ServiceIDBLE = "67676767-6767-6767-6767-2204c0decafe";
BLECharacteristic *pCharacteristic = nullptr;
bool BLELoaded = false;
bool BLEAdvertisingActive = false;
bool BLEScreenActive = false;
BLEServer *pServer = nullptr;
volatile uint8_t BLEConnectionEvent = 0;
char PendingBLEPeerAddress[18] = "";
std::string BLEPeerAddress;
uint16_t BLEConnectionId = 0;
unsigned long LastBLEPoll = 0;
static const size_t BLEWriteChunkSize = 180;
struct BLEWriteChunk {
    uint16_t length;
    char data[BLEWriteChunkSize];
};
QueueHandle_t BLEWriteQueue = nullptr;
std::string PendingBLEMessage;
unsigned long LastBLEWriteAt = 0;

class CalcOSBLEServerCallbacks : public BLEServerCallbacks {
    void onConnect(BLEServer*, esp_ble_gatts_cb_param_t *param) override {
        const uint8_t *address = param->connect.remote_bda;
        snprintf(PendingBLEPeerAddress, sizeof(PendingBLEPeerAddress),
                 "%02X:%02X:%02X:%02X:%02X:%02X",
                 address[0], address[1], address[2], address[3], address[4], address[5]);
        BLEConnectionId = param->connect.conn_id;
        BLEConnectionEvent = 1;
    }

    void onDisconnect(BLEServer*, esp_ble_gatts_cb_param_t*) override {
        BLEConnectionEvent = 2;
    }
};

CalcOSBLEServerCallbacks BLECallbacks;

class CalcOSBLECharacteristicCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *characteristic) override {
        const std::string value = characteristic->getValue();
        if (BLEWriteQueue == nullptr || value.empty()) return;

        size_t offset = 0;
        while (offset < value.size()) {
            BLEWriteChunk chunk;
            size_t length = value.size() - offset;
            if (length > BLEWriteChunkSize) length = BLEWriteChunkSize;
            chunk.length = static_cast<uint16_t>(length);
            memcpy(chunk.data, value.data() + offset, length);
            if (xQueueSend(BLEWriteQueue, &chunk, 0) != pdTRUE) {
                Serial.println("BLE receive queue full; dropping a chunk");
                return;
            }
            offset += length;
        }
    }
};

CalcOSBLECharacteristicCallbacks BLECharacteristicCallbacks;

static void DeliverBLEMessage() {
    if (PendingBLEMessage.empty()) return;
    const std::string message = PendingBLEMessage;
    PendingBLEMessage.clear();
    Serial.print("BLE < ");
    Serial.println(message.c_str());
    if (BLEScreenActive) AddBLEChatMessage(GetDialogString(BLE_CHAT_PEER), message);
}

void InitBLE(){
    BLEScreenActive = true;
    if (BLELoaded) {
        if (!BLEAdvertisingActive) {
            BLEDevice::startAdvertising();
            BLEAdvertisingActive = true;
        }
        return;
    }

    BLEDevice::init("CalcOS");
    BLEDevice::setPower(ESP_PWR_LVL_N0);

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(&BLECallbacks);
    BLEService *pService = pServer->createService(ServiceIDBLE.c_str());
  BLEWriteQueue = xQueueCreate(16, sizeof(BLEWriteChunk));
  pCharacteristic = pService->createCharacteristic(
          "abcd1234-1234-1234-1234-abcdef123456", 
          BLECharacteristic::PROPERTY_READ |
          BLECharacteristic::PROPERTY_WRITE |
          BLECharacteristic::PROPERTY_NOTIFY
      );
    pCharacteristic->addDescriptor(new BLE2902());
  pCharacteristic->setCallbacks(&BLECharacteristicCallbacks);

  pCharacteristic->setValue("");
  BLEDevice::setMTU(512);

  pService->start();
  BLELoaded = true;

  // Advertising 
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(ServiceIDBLE.c_str());
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinInterval(0x320); // 500 ms
  pAdvertising->setMaxInterval(0x640); // 1000 ms
  pAdvertising->start();
  BLEAdvertisingActive = true;
}

void StopBLE(){
    BLEScreenActive = false;
    if (!BLELoaded) return;

    if (pServer != nullptr && pServer->getConnectedCount() > 0) {
        pServer->disconnect(BLEConnectionId);
    }
    if (BLEAdvertisingActive) BLEDevice::stopAdvertising();
    BLEAdvertisingActive = false;
}

bool IsBLEConnected(){
    return pServer != nullptr && pServer->getConnectedCount() > 0;
}

std::string GetBLEPeerAddress(){
    return BLEPeerAddress;
}

bool SendBLEChatMessage(const std::string& Message){
    if (!IsBLEConnected() || pCharacteristic == nullptr || Message.empty()) return false;

    uint16_t peerMtu = pServer->getPeerMTU(BLEConnectionId);
    size_t maxPayload = peerMtu > 3 ? peerMtu - 3 : 20;
    if (maxPayload > 512) maxPayload = 512;
    for (size_t offset = 0; offset < Message.size(); offset += maxPayload) {
        const size_t length = Message.size() - offset < maxPayload
            ? Message.size() - offset
            : maxPayload;
        uint8_t chunk[512];
        memcpy(chunk, Message.data() + offset, length);
        pCharacteristic->setValue(chunk, length);
        pCharacteristic->notify();
        if (offset + length < Message.size()) delay(15);
    }
    Serial.print("BLE > ");
    Serial.println(Message.c_str());
    return true;
}

void BLEASCIIReciverLoop(){
    if (!BLELoaded || millis() - LastBLEPoll < 50) return;
    LastBLEPoll = millis();

    const uint8_t connectionEvent = BLEConnectionEvent;
    if (connectionEvent != 0) {
        BLEConnectionEvent = 0;
        if (connectionEvent == 1) {
            BLEPeerAddress = PendingBLEPeerAddress;
            BLEAdvertisingActive = false;
            Serial.print("BLE connected: ");
            Serial.println(BLEPeerAddress.c_str());
            if (BLEScreenActive) DrawBLEChatScreen(BLEPeerAddress);
        } else {
            Serial.println("BLE disconnected");
            PendingBLEMessage.clear();
            if (BLEWriteQueue != nullptr) xQueueReset(BLEWriteQueue);
            if (BLEScreenActive) {
                BLEDevice::startAdvertising();
                BLEAdvertisingActive = true;
                DrawBLEChatWaitingScreen();
            }
        }
    }

    if (BLEWriteQueue != nullptr && IsBLEConnected()) {
        BLEWriteChunk chunk;
        while (xQueueReceive(BLEWriteQueue, &chunk, 0) == pdTRUE) {
            for (uint16_t i = 0; i < chunk.length; ++i) {
                const char c = chunk.data[i];
                if (c == '\r' || c == '\n') {
                    DeliverBLEMessage();
                } else {
                    PendingBLEMessage += c;
                    LastBLEWriteAt = millis();
                }
            }
        }
        // BLE clients often split a long text into several writes. A short idle
        // period joins those writes; CR/LF still allows immediate message framing.
        if (!PendingBLEMessage.empty() && millis() - LastBLEWriteAt >= 180) {
            DeliverBLEMessage();
        }
    }
}
