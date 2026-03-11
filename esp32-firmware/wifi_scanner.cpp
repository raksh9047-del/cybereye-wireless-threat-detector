#include "wifi_scanner.h"
#include "config.h"
#include <ArduinoJson.h>

void WiFiScanner::init() {
    scanning = false;
    lastScanTime = 0;
    networkCount = 0;
    
    // Initialize WiFi in station mode
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(true);
    
    Serial.println("WiFi Scanner initialized");
}

void WiFiScanner::startScan() {
    if (scanning) return;
    
    scanning = true;
    lastScanTime = millis();
    
    // Start async WiFi scan
    int result = WiFi.scanNetworks(true, true);
    
    if (result == WIFI_SCAN_FAILED) {
        Serial.println("WiFi scan failed!");
        scanning = false;
    } else if (result == 0) {
        Serial.println("No WiFi networks found");
        scanning = false;
    }
}

void WiFiScanner::stopScan() {
    // Stop scanning if needed
    scanning = false;
}

int WiFiScanner::getNetworkCount() {
    return networkCount;
}

String WiFiScanner::getSSID(int index) {
    if (index >= 0 && index < networkCount) {
        return ssids[index];
    }
    return "";
}

String WiFiScanner::getBSSID(int index) {
    if (index >= 0 && index < networkCount) {
        return bssids[index];
    }
    return "";
}

int WiFiScanner::getRSSI(int index) {
    if (index >= 0 && index < networkCount) {
        return rssis[index];
    }
    return -100;
}

int WiFiScanner::getChannel(int index) {
    if (index >= 0 && index < networkCount) {
        return channels[index];
    }
    return 0;
}

int WiFiScanner::getEncryptionType(int index) {
    if (index >= 0 && index < networkCount) {
        return encTypes[index];
    }
    return ENC_UNKNOWN;
}

String WiFiScanner::getScanResultsJSON() {
    // Check if scan is complete
    networkCount = WiFi.scanComplete();
    
    if (networkCount == WIFI_SCAN_RUNNING) {
        return "{\"type\":\"wifi_scan\",\"status\":\"scanning\",\"count\":0,\"networks\":[]}";
    }
    
    if (networkCount < 0) {
        networkCount = 0;
        return "{\"type\":\"wifi_scan\",\"status\":\"error\",\"count\":0,\"networks\":[]}";
    }
    
    if (networkCount > WIFI_SCAN_MAX_NETWORKS) {
        networkCount = WIFI_SCAN_MAX_NETWORKS;
    }
    
    StaticJsonDocument<2048> doc;
    doc["type"] = "wifi_scan";
    doc["status"] = "complete";
    doc["count"] = networkCount;
    
    JsonArray networks = doc.createNestedArray("networks");
    
    for (int i = 0; i < networkCount; i++) {
        JsonObject network = networks.createNestedObject();
        
        String ssid = WiFi.SSID(i);
        if (ssid.length() == 0) {
            ssid = "<Hidden Network>";
        }
        
        network["ssid"] = ssid;
        network["bssid"] = WiFi.BSSIDstr(i);
        network["rssi"] = WiFi.RSSI(i);
        network["ch"] = WiFi.channel(i);
        
        // Convert encryption type to string
        int enc = WiFi.encryptionType(i);
        String encStr;
        switch (enc) {
            case WIFI_AUTH_OPEN:
                encStr = "OPEN";
                break;
            case WIFI_AUTH_WEP:
                encStr = "WEP";
                break;
            case WIFI_AUTH_WPA_PSK:
                encStr = "WPA";
                break;
            case WIFI_AUTH_WPA2_PSK:
                encStr = "WPA2";
                break;
            case WIFI_AUTH_WPA_WPA2_PSK:
                encStr = "WPA2";
                break;
            case WIFI_AUTH_WPA3_PSK:
                encStr = "WPA3";
                break;
            default:
                encStr = "UNKNOWN";
        }
        network["enc"] = encStr;
        
        // Store for local access
        ssids[i] = ssid;
        bssids[i] = WiFi.BSSIDstr(i);
        rssis[i] = WiFi.RSSI(i);
        channels[i] = WiFi.channel(i);
        encTypes[i] = enc;
    }
    
    String output;
    serializeJson(doc, output);
    
    // Clear scan results
    WiFi.scanDelete();
    
    return output;
}

bool WiFiScanner::isScanning() {
    int status = WiFi.scanComplete();
    if (status == WIFI_SCAN_RUNNING) {
        scanning = true;
        return true;
    } else if (status == WIFI_SCAN_FAILED) {
        scanning = false;
        return false;
    } else {
        // Scan completed
        scanning = false;
        networkCount = status;
        return false;
    }
}
