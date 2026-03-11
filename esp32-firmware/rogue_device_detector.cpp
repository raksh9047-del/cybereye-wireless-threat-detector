#include "rogue_device_detector.h"
#include "config.h"
#include "mac_vendor_lookup.h"
#include <ArduinoJson.h>

void RogueDeviceDetector::init() {
    knownDevices.clear();
    rogueDevices.clear();
    loadWhitelist();
    Serial.println("Rogue Device Detector initialized");
}

void RogueDeviceDetector::updateKnownDevices() {
    // This would update known devices from stored history
    // For now, we'll populate from whitelist and some common devices
    knownDevices.clear();
    knownDevices.insert(knownDevices.end(), whitelist.begin(), whitelist.end());
}

bool RogueDeviceDetector::detectRogueDevices(BLEScanner& bleScanner, WiFiScanner& wifiScanner) {
    rogueDevices.clear();
    
    // Check BLE devices
    int bleCount = bleScanner.getDeviceCount();
    for (int i = 0; i < bleCount; i++) {
        String address = bleScanner.getDeviceAddress(i);
        address.toUpperCase();
        
        // Skip if in whitelist
        if (isInWhitelist(address)) {
            continue;
        }
        
        // Skip if already in known devices (seen before)
        bool isKnown = false;
        for (const auto& known : knownDevices) {
            if (known == address) {
                isKnown = true;
                break;
            }
        }
        
        if (!isKnown) {
            rogueDevices.push_back(address);
            knownDevices.push_back(address);
        }
    }
    
    return rogueDevices.size() > 0;
}

String RogueDeviceDetector::getAlertJSON() {
    if (rogueDevices.empty()) {
        return "{\"type\":\"rogue_device\",\"count\":0,\"devices\":[]}";
    }
    
    StaticJsonDocument<1024> doc;
    doc["type"] = "rogue_device";
    doc["count"] = rogueDevices.size();
    
    JsonArray deviceArray = doc.createNestedArray("devices");
    
    for (size_t i = 0; i < rogueDevices.size(); i++) {
        JsonObject device = deviceArray.createNestedObject();
        device["mac"] = rogueDevices[i];
        device["name"] = "Unknown Device";
        device["vendor"] = lookupVendor(rogueDevices[i]);
        device["rssi"] = 0;
        device["risk"] = "medium";
        device["timestamp"] = millis();
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

void RogueDeviceDetector::addToWhitelist(String mac) {
    mac.toUpperCase();
    
    if (!isInWhitelist(mac)) {
        whitelist.push_back(mac);
        saveWhitelist();
        Serial.print("Added to whitelist: ");
        Serial.println(mac);
    }
}

void RogueDeviceDetector::removeFromWhitelist(String mac) {
    mac.toUpperCase();
    
    for (auto it = whitelist.begin(); it != whitelist.end(); ++it) {
        if (*it == mac) {
            whitelist.erase(it);
            saveWhitelist();
            Serial.print("Removed from whitelist: ");
            Serial.println(mac);
            break;
        }
    }
}

std::vector<String> RogueDeviceDetector::getWhitelist() {
    return whitelist;
}

void RogueDeviceDetector::loadWhitelist() {
    prefs.begin("whitelist", true);
    String stored = prefs.getString("devices", "");
    prefs.end();
    
    whitelist.clear();
    if (stored.length() > 0) {
        int start = 0;
        int end = stored.indexOf(',');
        while (end != -1) {
            String mac = stored.substring(start, end);
            mac.trim();
            if (mac.length() > 0) {
                whitelist.push_back(mac);
            }
            start = end + 1;
            end = stored.indexOf(',', start);
        }
        // Last item
        String mac = stored.substring(start);
        mac.trim();
        if (mac.length() > 0) {
            whitelist.push_back(mac);
        }
    }
    
    Serial.print("Loaded whitelist: ");
    Serial.print(whitelist.size());
    Serial.println(" devices");
}

void RogueDeviceDetector::saveWhitelist() {
    prefs.begin("whitelist", false);
    String stored = "";
    for (size_t i = 0; i < whitelist.size(); i++) {
        if (i > 0) stored += ",";
        stored += whitelist[i];
    }
    prefs.putString("devices", stored);
    prefs.end();
}

bool RogueDeviceDetector::isInWhitelist(String mac) {
    mac.toUpperCase();
    for (const auto& w : whitelist) {
        if (w == mac) {
            return true;
        }
    }
    return false;
}
