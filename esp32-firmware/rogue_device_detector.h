#ifndef ROGUE_DEVICE_DETECTOR_H
#define ROGUE_DEVICE_DETECTOR_H

#include <Arduino.h>
#include <vector>
#include "wifi_scanner.h"
#include "ble_scanner.h"
#include <Preferences.h>

class RogueDeviceDetector {
public:
    void init();
    void updateKnownDevices();
    bool detectRogueDevices(BLEScanner& bleScanner, WiFiScanner& wifiScanner);
    String getAlertJSON();
    void addToWhitelist(String mac);
    void removeFromWhitelist(String mac);
    std::vector<String> getWhitelist();

private:
    std::vector<String> knownDevices;
    std::vector<String> whitelist;
    std::vector<String> rogueDevices;
    Preferences prefs;
    void loadWhitelist();
    void saveWhitelist();
    bool isInWhitelist(String mac);
};

#endif // ROGUE_DEVICE_DETECTOR_H
