#ifndef DEVICE_FINGERPRINT_H
#define DEVICE_FINGERPRINT_H

#include <Arduino.h>
#include "mac_vendor_lookup.h"

class DeviceFingerprint {
public:
    String identifyDevice(String macAddress);
    String getVendor(String macAddress);
    String getDeviceType(String macAddress, String name, int rssi);
    String getFingerprintJSON(String macAddress, String name, int rssi);

private:
    String lookupOUI(String macPrefix);
};

#endif // DEVICE_FINGERPRINT_H
