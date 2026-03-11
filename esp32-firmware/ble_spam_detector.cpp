#include "ble_spam_detector.h"
#include "config.h"
#include <ArduinoJson.h>

void BLESpamDetector::init() {
    previousAdvCount = 0;
    lastCheckTime = millis();
    spamDetected = false;
    spamSourceMAC = "";
    spamCount = 0;
    Serial.println("BLE Spam Detector initialized");
}

bool BLESpamDetector::detect(BLEScanner& scanner) {
    int advCount = scanner.getAdvertisementCount();
    
    // Check for high advertisement count (spam)
    if (advCount > BLE_SPAM_THRESHOLD) {
        spamDetected = true;
        spamCount = advCount;
        spamSourceMAC = "Multiple Sources";
        
        Serial.print("BLE Spam detected! Count: ");
        Serial.println(advCount);
        
        return true;
    }
    
    // Check for potential Flipper Zero or similar attack tools
    int deviceCount = scanner.getDeviceCount();
    for (int i = 0; i < deviceCount; i++) {
        String name = scanner.getDeviceName(i);
        name.toUpperCase();
        
        // Check for device name patterns associated with spam tools
        if (name.indexOf("FLIPPER") >= 0 || 
            name.indexOf("BADKB") >= 0 ||
            name.indexOf("QCF") >= 0) {
            spamDetected = true;
            spamCount = advCount;
            spamSourceMAC = scanner.getDeviceAddress(i);
            
            Serial.print("BLE spam tool detected: ");
            Serial.println(name);
            
            return true;
        }
    }
    
    // Check for rapid advertisement from single source
    if (deviceCount > 0) {
        // Get first device address
        String firstAddr = scanner.getDeviceAddress(0);
        int sameAddrCount = 0;
        
        for (int i = 0; i < deviceCount; i++) {
            if (scanner.getDeviceAddress(i) == firstAddr) {
                sameAddrCount++;
            }
        }
        
        // If same MAC sending multiple ads rapidly
        if (sameAddrCount > 10) {
            spamDetected = true;
            spamCount = sameAddrCount;
            spamSourceMAC = firstAddr;
            
            return true;
        }
    }
    
    spamDetected = false;
    return false;
}

String BLESpamDetector::getAlertJSON() {
    StaticJsonDocument<512> doc;
    doc["type"] = "ble_spam";
    doc["source"] = spamSourceMAC;
    doc["adv_count"] = spamCount;
    
    // Determine possible tool
    String possibleTool = "Unknown";
    if (spamSourceMAC.indexOf("FLIPPER") >= 0) {
        possibleTool = "Flipper Zero";
    } else if (spamCount > 100) {
        possibleTool = "BLE Spam App";
    } else {
        possibleTool = "Unknown";
    }
    
    doc["possible_tool"] = possibleTool;
    doc["risk"] = spamCount > 100 ? "critical" : "high";
    doc["timestamp"] = millis();
    
    String output;
    serializeJson(doc, output);
    return output;
}

bool BLESpamDetector::isSpamDetected() {
    return spamDetected;
}
