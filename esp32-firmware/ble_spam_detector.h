#ifndef BLE_SPAM_DETECTOR_H
#define BLE_SPAM_DETECTOR_H

#include <Arduino.h>
#include "ble_scanner.h"

class BLESpamDetector {
public:
    void init();
    bool detect(BLEScanner& scanner);
    String getAlertJSON();
    bool isSpamDetected();

private:
    int previousAdvCount;
    unsigned long lastCheckTime;
    bool spamDetected;
    String spamSourceMAC;
    int spamCount;
};

#endif // BLE_SPAM_DETECTOR_H
