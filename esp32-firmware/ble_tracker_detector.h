#ifndef BLE_TRACKER_DETECTOR_H
#define BLE_TRACKER_DETECTOR_H

#include <Arduino.h>
#include <vector>
#include <BLEDevice.h>
#include "ble_scanner.h"

class BLETrackerDetector {
public:
    void init();
    bool detect(BLEScanner& scanner);
    String getAlertJSON();
    int getTrackerCount();
    
    struct TrackerInfo {
        String address;
        String name;
        String type;
        int rssi;
        unsigned long firstSeen;
        unsigned long lastSeen;
        int detectionCount;
    };
    
    std::vector<TrackerInfo> getTrackers();

private:
    std::vector<TrackerInfo> trackers;
    bool isAirTag(String address, String name, String manufacturer);
    bool isTile(String address, String name, String serviceUUID);
    bool isSmartTag(String address, String name, String manufacturer);
    bool isGenericTracker(String address, String name);
    void updateTrackerHistory(String address, String name, String type, int rssi);
    String getTrackerTypeByAddress(String address);
};

#endif // BLE_TRACKER_DETECTOR_H
