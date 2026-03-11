#ifndef DEAUTH_DETECTOR_H
#define DEAUTH_DETECTOR_H

#include <Arduino.h>
#include <esp_wifi.h>

class DeauthDetector {
public:
    void init();
    void startMonitoring();
    void stopMonitoring();
    bool isAttackDetected();
    int getDeauthCount();
    String getAlertJSON();
    void resetCounter();

private:
    static int deauthPacketCount;
    static unsigned long windowStart;
    static String attackerMAC;
    static String targetMAC;
    static bool monitoring;
    static void promiscuousCallback(void* buf, wifi_promiscuous_pkt_type_t type);
    String macToString(const uint8_t* mac);
};

#endif // DEAUTH_DETECTOR_H
