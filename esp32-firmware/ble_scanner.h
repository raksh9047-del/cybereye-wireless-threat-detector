#ifndef BLE_SCANNER_H
#define BLE_SCANNER_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

class BLEScanner {
public:
    void init();
    void startScan(int duration = 5);
    int getDeviceCount();
    String getDeviceName(int index);
    String getDeviceAddress(int index);
    int getDeviceRSSI(int index);
    String getDeviceType(int index);
    String getScanResultsJSON();
    bool isKnownTracker(String address, String name);
    int getAdvertisementCount();
    void clearDevices();

private:
    BLEScan* pBLEScan;
    std::vector<BLEAdvertisedDevice> devices;
    int advertisementCount;
    static void scanCallback(BLEScan* pScan);
    static BLEScanner* instance;
};

#endif // BLE_SCANNER_H
