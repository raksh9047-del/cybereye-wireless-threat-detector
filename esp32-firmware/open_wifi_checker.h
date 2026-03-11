#ifndef OPEN_WIFI_CHECKER_H
#define OPEN_WIFI_CHECKER_H

#include <Arduino.h>
#include <vector>
#include "wifi_scanner.h"

class OpenWiFiChecker {
public:
    void check(WiFiScanner& scanner);
    String getAlertJSON();
    int getOpenNetworkCount();
    int getWeakNetworkCount();
    
    struct WeakNetwork {
        String ssid;
        String bssid;
        int rssi;
        String encryption;
        String risk;
        String reason;
    };
    
    std::vector<WeakNetwork> getWeakNetworks();

private:
    std::vector<WeakNetwork> weakNetworks;
    String encryptionToString(int encType);
    String assessRisk(int encType, int rssi);
};

#endif // OPEN_WIFI_CHECKER_H
