#ifndef EVIL_TWIN_DETECTOR_H
#define EVIL_TWIN_DETECTOR_H

#include <Arduino.h>
#include <vector>
#include "wifi_scanner.h"

class EvilTwinDetector {
public:
    void init();
    bool detect(WiFiScanner& scanner);
    String getAlertJSON();
    int getThreatCount();
    
    struct EvilTwinThreat {
        String ssid;
        String bssid1;
        String bssid2;
        int rssi1;
        int rssi2;
        int channel1;
        int channel2;
        String risk;
    };
    
    std::vector<EvilTwinThreat> getThreats();

private:
    std::vector<EvilTwinThreat> threats;
    void clearThreats();
    bool compareNetworks(int i, int j, WiFiScanner& scanner);
};

#endif // EVIL_TWIN_DETECTOR_H
