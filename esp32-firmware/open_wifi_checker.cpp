#include "open_wifi_checker.h"
#include "config.h"
#include <ArduinoJson.h>

void OpenWiFiChecker::check(WiFiScanner& scanner) {
    weakNetworks.clear();
    
    int networkCount = scanner.getNetworkCount();
    
    for (int i = 0; i < networkCount; i++) {
        int encType = scanner.getEncryptionType(i);
        int rssi = scanner.getRSSI(i);
        
        // Check for insecure networks
        String encStr = encryptionToString(encType);
        String risk = assessRisk(encType, rssi);
        
        if (risk != "safe") {
            WeakNetwork weak;
            weak.ssid = scanner.getSSID(i);
            weak.bssid = scanner.getBSSID(i);
            weak.rssi = rssi;
            weak.encryption = encStr;
            weak.risk = risk;
            
            // Add reason
            if (encType == WIFI_AUTH_OPEN) {
                weak.reason = "No encryption - honeypot risk";
            } else if (encType == WIFI_AUTH_WEP) {
                weak.reason = "WEP encryption is obsolete";
            } else if (encType == WIFI_AUTH_WPA_PSK) {
                weak.reason = "WPA is outdated";
            } else {
                weak.reason = "Weak security";
            }
            
            weakNetworks.push_back(weak);
        }
    }
}

String OpenWiFiChecker::getAlertJSON() {
    if (weakNetworks.empty()) {
        return "{\"type\":\"open_wifi\",\"count\":0,\"networks\":[]}";
    }
    
    StaticJsonDocument<1024> doc;
    doc["type"] = "open_wifi";
    doc["count"] = weakNetworks.size();
    
    JsonArray networkArray = doc.createNestedArray("networks");
    
    for (size_t i = 0; i < weakNetworks.size(); i++) {
        JsonObject network = networkArray.createNestedObject();
        network["ssid"] = weakNetworks[i].ssid;
        network["bssid"] = weakNetworks[i].bssid;
        network["rssi"] = weakNetworks[i].rssi;
        network["encryption"] = weakNetworks[i].encryption;
        network["risk"] = weakNetworks[i].risk;
        network["reason"] = weakNetworks[i].reason;
        network["timestamp"] = millis();
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

int OpenWiFiChecker::getOpenNetworkCount() {
    int count = 0;
    for (const auto& net : weakNetworks) {
        if (net.encryption == "OPEN") {
            count++;
        }
    }
    return count;
}

int OpenWiFiChecker::getWeakNetworkCount() {
    return weakNetworks.size();
}

std::vector<OpenWiFiChecker::WeakNetwork> OpenWiFiChecker::getWeakNetworks() {
    return weakNetworks;
}

String OpenWiFiChecker::encryptionToString(int encType) {
    switch (encType) {
        case WIFI_AUTH_OPEN:
            return "OPEN";
        case WIFI_AUTH_WEP:
            return "WEP";
        case WIFI_AUTH_WPA_PSK:
            return "WPA";
        case WIFI_AUTH_WPA2_PSK:
            return "WPA2";
        case WIFI_AUTH_WPA_WPA2_PSK:
            return "WPA2";
        case WIFI_AUTH_WPA3_PSK:
            return "WPA3";
        default:
            return "UNKNOWN";
    }
}

String OpenWiFiChecker::assessRisk(int encType, int rssi) {
    // Open networks
    if (encType == WIFI_AUTH_OPEN) {
        if (rssi > -50) {
            return "critical"; // Strong signal open network - likely honeypot
        } else if (rssi > -70) {
            return "high";
        } else {
            return "medium";
        }
    }
    
    // WEP - completely broken
    if (encType == WIFI_AUTH_WEP) {
        return "high";
    }
    
    // WPA - outdated
    if (encType == WIFI_AUTH_WPA_PSK) {
        return "medium";
    }
    
    // WPA2 - acceptable
    if (encType == WIFI_AUTH_WPA2_PSK || encType == WIFI_AUTH_WPA_WPA2_PSK) {
        return "low";
    }
    
    // WPA3 - best
    if (encType == WIFI_AUTH_WPA3_PSK) {
        return "safe";
    }
    
    return "low";
}
