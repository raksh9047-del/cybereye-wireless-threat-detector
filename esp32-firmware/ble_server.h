#ifndef BLE_SERVER_H
#define BLE_SERVER_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

class CyberEyeBLEServer {
public:
    void init();
    bool isConnected();
    void sendDeviceStatus(String statusJSON);
    void sendScanResults(String resultsJSON);
    void sendThreatAlert(String alertJSON);
    void sendRadarData(String radarJSON);
    void sendSafetyScore(String scoreJSON);
    void sendThreatHistory(String historyJSON);
    void sendDeviceFingerprint(String fingerprintJSON);
    String getReceivedCommand();
    bool hasNewCommand();
    void clearCommand();

private:
    BLEServer* pServer;
    BLECharacteristic* pDeviceStatus;
    BLECharacteristic* pScanResults;
    BLECharacteristic* pThreatAlert;
    BLECharacteristic* pCommandInput;
    BLECharacteristic* pWiFiRadar;
    BLECharacteristic* pSafetyScore;
    BLECharacteristic* pThreatHistory;
    BLECharacteristic* pDeviceFingerprint;
    bool deviceConnected;
    String receivedCommand;
    bool newCommand;
    
    class ServerCallbacks : public BLEServerCallbacks {
    public:
        void onConnect(BLEServer* pServer);
        void onDisconnect(BLEServer* pServer);
    };
    
    class CommandCallbacks : public BLECharacteristicCallbacks {
    public:
        void onWrite(BLECharacteristic* pCharacteristic);
    };
    
    static CyberEyeBLEServer* instance;
    static void staticOnConnect(BLEServer* pServer);
    static void staticOnDisconnect(BLEServer* pServer);
    static void staticOnWrite(BLECharacteristic* pCharacteristic);
};

#endif // BLE_SERVER_H
