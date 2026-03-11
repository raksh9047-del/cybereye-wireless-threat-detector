#include "evil_twin_detector.h"
#include "config.h"
#include <ArduinoJson.h>

void EvilTwinDetector::init() {
    threats.clear();
    Serial.println("Evil Twin Detector initialized");
}

bool EvilTwinDetector::detect(WiFiScanner& scanner) {
    clearThreats();
    
    int networkCount = scanner.getNetworkCount();
    
    if (networkCount < 2) {
        return false;
    }
    
    // Group networks by SSID
    for (int i = 0; i < networkCount; i++) {
        String ssid1 = scanner.getSSID(i);
        
        // Skip hidden networks
        if (ssid1.length() == 0 || ssid1 == "<Hidden Network>") {
            continue;
        }
        
        for (int j = i + 1; j < networkCount; j++) {
            String ssid2 = scanner.getSSID(j);
            
            if (ssid1 == ssid2) {
                // Same SSID but different BSSID - potential evil twin
                String bssid1 = scanner.getBSSID(i);
                String bssid2 = scanner.getBSSID(j);
                
                if (bssid1 != bssid2) {
                    EvilTwinThreat threat;
                    threat.ssid = ssid1;
                    threat.bssid1 = bssid1;
                    threat.bssid2 = bssid2;
                    threat.rssi1 = scanner.getRSSI(i);
                    threat.rssi2 = scanner.getRSSI(j);
                    threat.channel1 = scanner.getChannel(i);
                    threat.channel2 = scanner.getChannel(j);
                    
                    // Determine risk level based on signal strength
                    int maxRssi = max(threat.rssi1, threat.rssi2);
                    if (maxRssi > -50) {
                        threat.risk = "critical";
                    } else if (maxRssi > -70) {
                        threat.risk = "high";
                    } else if (maxRssi > -80) {
                        threat.risk = "medium";
                    } else {
                        threat.risk = "low";
                    }
                    
                    threats.push_back(threat);
                    Serial.print("Evil Twin detected: ");
                    Serial.println(ssid1);
                }
            }
        }
    }
    
    return threats.size() > 0;
}

String EvilTwinDetector::getAlertJSON() {
    if (threats.empty()) {
        return "{\"type\":\"evil_twin\",\"count\":0,\"threats\":[]}";
    }
    
    StaticJsonDocument<1024> doc;
    doc["type"] = "evil_twin";
    doc["count"] = threats.size();
    
    JsonArray threatArray = doc.createNestedArray("threats");
    
    for (size_t i = 0; i < threats.size(); i++) {
        JsonObject threat = threatArray.createNestedObject();
        threat["ssid"] = threats[i].ssid;
        threat["original_bssid"] = threats[i].bssid1;
        threat["fake_bssid"] = threats[i].bssid2;
        threat["risk"] = threats[i].risk;
        threat["signal"] = max(threats[i].rssi1, threats[i].rssi2);
        threat["channel"] = threats[i].channel1;
        threat["timestamp"] = millis();
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

int EvilTwinDetector::getThreatCount() {
    return threats.size();
}

std::vector<EvilTwinDetector::EvilTwinThreat> EvilTwinDetector::getThreats() {
    return threats;
}

void EvilTwinDetector::clearThreats() {
    threats.clear();
}

bool EvilTwinDetector::compareNetworks(int i, int j, WiFiScanner& scanner) {
    String ssid1 = scanner.getSSID(i);
    String ssid2 = scanner.getSSID(j);
    String bssid1 = scanner.getBSSID(i);
    String bssid2 = scanner.getBSSID(j);
    
    return (ssid1 == ssid2 && bssid1 != bssid2);
}
