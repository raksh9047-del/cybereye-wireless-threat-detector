#include "ble_server.h"
#include "config.h"

CyberEyeBLEServer* CyberEyeBLEServer::instance = nullptr;

void CyberEyeBLEServer::init() {
    deviceConnected = false;
    newCommand = false;
    receivedCommand = "";
    
    // Create BLE Device
    BLEDevice::init(BLE_DEVICE_NAME);
    
    // Create BLE Server
    pServer = BLEDevice::getServer();
    instance = this;
    pServer->setCallbacks(new ServerCallbacks());
    
    // Create BLE Service
    BLEService* pService = pServer->createService(CYBEREYE_SERVICE_UUID);
    
    // Create Characteristics
    pDeviceStatus = pService->createCharacteristic(
        DEVICE_STATUS_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pDeviceStatus->addDescriptor(new BLE2902());
    
    pScanResults = pService->createCharacteristic(
        SCAN_RESULTS_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pScanResults->addDescriptor(new BLE2902());
    
    pThreatAlert = pService->createCharacteristic(
        THREAT_ALERT_UUID,
        BLECharacteristic::PROPERTY_NOTIFY
    );
    pThreatAlert->addDescriptor(new BLE2902());
    
    pCommandInput = pService->createCharacteristic(
        COMMAND_INPUT_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pCommandInput->setCallbacks(new CommandCallbacks());
    
    pWiFiRadar = pService->createCharacteristic(
        WIFI_RADAR_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pWiFiRadar->addDescriptor(new BLE2902());
    
    pSafetyScore = pService->createCharacteristic(
        SAFETY_SCORE_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pSafetyScore->addDescriptor(new BLE2902());
    
    pThreatHistory = pService->createCharacteristic(
        THREAT_HISTORY_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pThreatHistory->addDescriptor(new BLE2902());
    
    pDeviceFingerprint = pService->createCharacteristic(
        DEVICE_FINGERPRINT_UUID,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
    );
    pDeviceFingerprint->addDescriptor(new BLE2902());
    
    // Start service
    pService->start();
    
    // Start advertising
    BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(CYBEREYE_SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
    
    Serial.println("BLE Server initialized");
}

bool CyberEyeBLEServer::isConnected() {
    return deviceConnected;
}

void CyberEyeBLEServer::sendDeviceStatus(String statusJSON) {
    if (!deviceConnected) return;
    pDeviceStatus->setValue(statusJSON.c_str());
    pDeviceStatus->notify();
}

void CyberEyeBLEServer::sendScanResults(String resultsJSON) {
    if (!deviceConnected) return;
    
    // Split if too large (BLE MTU limit)
    if (resultsJSON.length() > 500) {
        // Send in chunks
        int chunkSize = 500;
        for (size_t i = 0; i < resultsJSON.length(); i += chunkSize) {
            String chunk = resultsJSON.substring(i, min(i + chunkSize, resultsJSON.length()));
            pScanResults->setValue(chunk.c_str());
            pScanResults->notify();
            delay(50);
        }
    } else {
        pScanResults->setValue(resultsJSON.c_str());
        pScanResults->notify();
    }
}

void CyberEyeBLEServer::sendThreatAlert(String alertJSON) {
    if (!deviceConnected) return;
    pThreatAlert->setValue(alertJSON.c_str());
    pThreatAlert->notify();
}

void CyberEyeBLEServer::sendRadarData(String radarJSON) {
    if (!deviceConnected) return;
    pWiFiRadar->setValue(radarJSON.c_str());
    pWiFiRadar->notify();
}

void CyberEyeBLEServer::sendSafetyScore(String scoreJSON) {
    if (!deviceConnected) return;
    pSafetyScore->setValue(scoreJSON.c_str());
    pSafetyScore->notify();
}

void CyberEyeBLEServer::sendThreatHistory(String historyJSON) {
    if (!deviceConnected) return;
    
    if (historyJSON.length() > 500) {
        int chunkSize = 500;
        for (size_t i = 0; i < historyJSON.length(); i += chunkSize) {
            String chunk = historyJSON.substring(i, min(i + chunkSize, historyJSON.length()));
            pThreatHistory->setValue(chunk.c_str());
            pThreatHistory->notify();
            delay(50);
        }
    } else {
        pThreatHistory->setValue(historyJSON.c_str());
        pThreatHistory->notify();
    }
}

void CyberEyeBLEServer::sendDeviceFingerprint(String fingerprintJSON) {
    if (!deviceConnected) return;
    pDeviceFingerprint->setValue(fingerprintJSON.c_str());
    pDeviceFingerprint->notify();
}

String CyberEyeBLEServer::getReceivedCommand() {
    return receivedCommand;
}

bool CyberEyeBLEServer::hasNewCommand() {
    return newCommand;
}

void CyberEyeBLEServer::clearCommand() {
    newCommand = false;
    receivedCommand = "";
}

// Server Callbacks
void CyberEyeBLEServer::ServerCallbacks::onConnect(BLEServer* pServer) {
    CyberEyeBLEServer::instance->deviceConnected = true;
    Serial.println("BLE Client connected");
}

void CyberEyeBLEServer::ServerCallbacks::onDisconnect(BLEServer* pServer) {
    CyberEyeBLEServer::instance->deviceConnected = false;
    Serial.println("BLE Client disconnected");
    
    // Restart advertising
    BLEDevice::startAdvertising();
}

// Command Callbacks
void CyberEyeBLEServer::CommandCallbacks::onWrite(BLECharacteristic* pCharacteristic) {
    String cmd = String(pCharacteristic->getValue().c_str());
    if (cmd.length() > 0) {
        CyberEyeBLEServer::instance->receivedCommand = cmd;
        CyberEyeBLEServer::instance->newCommand = true;
        Serial.print("Command received: ");
        Serial.println(cmd);
    }
}
