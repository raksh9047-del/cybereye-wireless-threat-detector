#ifndef WIFI_SCANNER_H
#define WIFI_SCANNER_H

#include <Arduino.h>
#include <WiFi.h>

class WiFiScanner {
public:
    void init();
    void startScan();
    int getNetworkCount();
    String getSSID(int index);
    String getBSSID(int index);
    int getRSSI(int index);
    int getChannel(int index);
    int getEncryptionType(int index);
    String getScanResultsJSON();
    bool isScanning();
    void stopScan();

private:
    bool scanning;
    unsigned long lastScanTime;
    int networkCount;
    String ssids[WIFI_SCAN_MAX_NETWORKS];
    String bssids[WIFI_SCAN_MAX_NETWORKS];
    int rssis[WIFI_SCAN_MAX_NETWORKS];
    int channels[WIFI_SCAN_MAX_NETWORKS];
    int encTypes[WIFI_SCAN_MAX_NETWORKS];
};

#endif // WIFI_SCANNER_H
