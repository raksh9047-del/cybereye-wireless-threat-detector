#include "ble_scanner.h"
#include "config.h"
#include <ArduinoJson.h>

BLEScanner* BLEScanner::instance = nullptr;

void BLEScanner::init() {
    BLEDevice::init("");
    pBLEScan = BLEDevice::getScan();
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);
    
    advertisementCount = 0;
    devices.clear();
    
    instance = this;
    pBLEScan->setCallback(scanCallback);
    
    Serial.println("BLE Scanner initialized");
}

void BLEScanner::startScan(int duration) {
    devices.clear();
    advertisementCount = 0;
    
    Serial.print("Starting BLE scan for ");
    Serial.print(duration);
    Serial.println(" seconds...");
    
    pBLEScan->start(duration, false);
}

int BLEScanner::getDeviceCount() {
    return devices.size();
}

String BLEScanner::getDeviceName(int index) {
    if (index >= 0 && index < devices.size()) {
        String name = devices[index].getName().c_str();
        if (name.length() == 0) {
            return "Unknown Device";
        }
        return name;
    }
    return "";
}

String BLEScanner::getDeviceAddress(int index) {
    if (index >= 0 && index < devices.size()) {
        return devices[index].getAddress().toString().c_str();
    }
    return "";
}

int BLEScanner::getDeviceRSSI(int index) {
    if (index >= 0 && index < devices.size()) {
        return devices[index].getRSSI();
    }
    return -100;
}

String BLEScanner::getDeviceType(int index) {
    if (index >= 0 && index < devices.size()) {
        BLEAdvertisedDevice device = devices[index];
        
        // Check for specific service UUIDs
        if (device.haveServiceUUID()) {
            String svcUUID = device.getServiceUUID().toString().c_str();
            if (svcUUID.indexOf("feed") >= 0 || svcUUID.indexOf("feec") >= 0) {
                return "Tile";
            }
        }
        
        // Check manufacturer data for known trackers
        if (device.haveManufacturerData()) {
            String mfgData = device.getManufacturerData().c_str();
            if (mfgData.length() >= 2) {
                // Check for Apple (0x004C = AirTag)
                if (mfgData[0] == 0x4C && mfgData[1] == 0x00) {
                    return "AirTag";
                }
                // Check for Samsung (0x0075 = SmartTag)
                if (mfgData[0] == 0x75 && mfgData[1] == 0x00) {
                    return "SmartTag";
                }
                // Check for Tile
                if (mfgData[0] == 0xD0 && mfgData[1] == 0x07) {
                    return "Tile";
                }
            }
        }
        
        return "BLE Device";
    }
    return "Unknown";
}

String BLEScanner::getScanResultsJSON() {
    StaticJsonDocument<4096> doc;
    doc["type"] = "ble_scan";
    doc["status"] = "complete";
    doc["count"] = devices.size();
    
    JsonArray bleDevices = doc.createNestedArray("devices");
    
    for (size_t i = 0; i < devices.size(); i++) {
        BLEAdvertisedDevice device = devices[i];
        JsonObject dev = bleDevices.createNestedObject();
        
        String name = device.getName().c_str();
        if (name.length() == 0) {
            name = "Unknown Device";
        }
        
        dev["name"] = name;
        dev["address"] = device.getAddress().toString().c_str();
        dev["rssi"] = device.getRSSI();
        dev["type"] = getDeviceType(i);
        
        // Add manufacturer data if available
        if (device.haveManufacturerData()) {
            dev["manufacturer"] = device.getManufacturerData().c_str();
        }
        
        // Add service UUIDs if available
        if (device.haveServiceUUID()) {
            dev["service_uuid"] = device.getServiceUUID().toString().c_str();
        }
    }
    
    String output;
    serializeJson(doc, output);
    
    return output;
}

bool BLEScanner::isKnownTracker(String address, String name) {
    address.toUpperCase();
    name.toUpperCase();
    
    // Check for known tracker patterns
    if (name.indexOf("AIRTAG") >= 0 || name.indexOf("FIND MY") >= 0) {
        return true;
    }
    if (name.indexOf("TILE") >= 0) {
        return true;
    }
    if (name.indexOf("SMARTTAG") >= 0 || name.indexOf("GALAXY SMARTTAG") >= 0) {
        return true;
    }
    if (name.indexOf("AIRTAG") >= 0) {
        return true;
    }
    
    // Check for unknown devices with no name (potential trackers)
    if (name == "UNKNOWN DEVICE" || name.length() == 0) {
        // Could be a tracker - check address patterns
        return true;
    }
    
    return false;
}

int BLEScanner::getAdvertisementCount() {
    return advertisementCount;
}

void BLEScanner::clearDevices() {
    devices.clear();
    advertisementCount = 0;
}

void BLEScanner::scanCallback(BLEScan* pScan) {
    if (instance != nullptr) {
        BLEAdvertisedDevice advertisedDevice = pScan->getResult();
        if (advertisedDevice.haveRSSI() && advertisedDevice.getRSSI() > -100) {
            instance->devices.push_back(advertisedDevice);
            instance->advertisementCount++;
        }
    }
}
