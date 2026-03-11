#include "ble_tracker_detector.h"
#include "config.h"
#include <ArduinoJson.h>

void BLETrackerDetector::init() {
    trackers.clear();
    Serial.println("BLE Tracker Detector initialized");
}

bool BLETrackerDetector::detect(BLEScanner& scanner) {
    int deviceCount = scanner.getDeviceCount();
    bool foundTracker = false;
    
    for (int i = 0; i < deviceCount; i++) {
        String address = scanner.getDeviceAddress(i);
        String name = scanner.getDeviceName(i);
        String type = scanner.getDeviceType(i);
        int rssi = scanner.getDeviceRSSI(i);
        
        address.toUpperCase();
        name.toUpperCase();
        
        // Check for known tracker patterns
        bool isTracker = false;
        String trackerType = "";
        
        if (isAirTag(address, name, "")) {
            isTracker = true;
            trackerType = "AirTag";
        } else if (isTile(address, name, "")) {
            isTracker = true;
            trackerType = "Tile";
        } else if (isSmartTag(address, name, "")) {
            isTracker = true;
            trackerType = "SmartTag";
        } else if (isGenericTracker(address, name)) {
            isTracker = true;
            trackerType = "Unknown Tracker";
        }
        
        if (isTracker) {
            updateTrackerHistory(address, name, trackerType, rssi);
            foundTracker = true;
            Serial.print("Tracker detected: ");
            Serial.print(name);
            Serial.print(" (");
            Serial.print(trackerType);
            Serial.println(")");
        }
    }
    
    return foundTracker;
}

String BLETrackerDetector::getAlertJSON() {
    if (trackers.empty()) {
        return "{\"type\":\"ble_tracker\",\"count\":0,\"trackers\":[]}";
    }
    
    StaticJsonDocument<1024> doc;
    doc["type"] = "ble_tracker";
    doc["count"] = trackers.size();
    
    JsonArray trackerArray = doc.createNestedArray("trackers");
    
    for (size_t i = 0; i < trackers.size(); i++) {
        JsonObject tracker = trackerArray.createNestedObject();
        tracker["tracker"] = trackers[i].type;
        tracker["addr"] = trackers[i].address;
        tracker["name"] = trackers[i].name;
        tracker["rssi"] = trackers[i].rssi;
        
        // Determine risk based on detection count
        String risk;
        if (trackers[i].detectionCount >= 5) {
            risk = "critical";
        } else if (trackers[i].detectionCount >= 3) {
            risk = "warning";
        } else {
            risk = "info";
        }
        tracker["risk"] = risk;
        
        tracker["persist"] = trackers[i].detectionCount;
        tracker["first_seen"] = trackers[i].firstSeen;
        tracker["timestamp"] = trackers[i].lastSeen;
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

int BLETrackerDetector::getTrackerCount() {
    return trackers.size();
}

std::vector<BLETrackerDetector::TrackerInfo> BLETrackerDetector::getTrackers() {
    return trackers;
}

bool BLETrackerDetector::isAirTag(String address, String name, String manufacturer) {
    // Check by name
    if (name.indexOf("AIRTAG") >= 0 || name.indexOf("FIND MY") >= 0) {
        return true;
    }
    
    // Check address patterns for AirTag (often have specific patterns)
    if (address.indexOf("F0:18:98") >= 0 || address.indexOf("DC:53:7C") >= 0) {
        return true;
    }
    
    return false;
}

bool BLETrackerDetector::isTile(String address, String name, String serviceUUID) {
    if (name.indexOf("TILE") >= 0) {
        return true;
    }
    
    // Tile addresses often start with certain patterns
    if (address.indexOf("56:C5:1A") >= 0 || address.indexOf("6C:4F:6A") >= 0) {
        return true;
    }
    
    return false;
}

bool BLETrackerDetector::isSmartTag(String address, String name, String manufacturer) {
    if (name.indexOf("SMARTTAG") >= 0 || name.indexOf("GALAXY") >= 0) {
        return true;
    }
    
    // Samsung SmartTag
    if (address.indexOf("94:4B:FE") >= 0 || address.indexOf("98:D2:93") >= 0) {
        return true;
    }
    
    return false;
}

bool BLETrackerDetector::isGenericTracker(String address, String name) {
    // Unknown device with no name - potential tracker
    if (name == "UNKNOWN DEVICE" || name.length() == 0) {
        // Check for frequently changing MAC (spoofing)
        return true;
    }
    
    return false;
}

void BLETrackerDetector::updateTrackerHistory(String address, String name, String type, int rssi) {
    unsigned long currentTime = millis();
    
    // Check if we already have this tracker
    for (auto& tracker : trackers) {
        if (tracker.address == address) {
            tracker.lastSeen = currentTime;
            tracker.rssi = rssi;
            tracker.detectionCount++;
            return;
        }
    }
    
    // Add new tracker
    TrackerInfo newTracker;
    newTracker.address = address;
    newTracker.name = name;
    newTracker.type = type;
    newTracker.rssi = rssi;
    newTracker.firstSeen = currentTime;
    newTracker.lastSeen = currentTime;
    newTracker.detectionCount = 1;
    
    trackers.push_back(newTracker);
}

String BLETrackerDetector::getTrackerTypeByAddress(String address) {
    // Could implement MAC vendor lookup here
    return "Unknown";
}
