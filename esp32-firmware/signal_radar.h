#ifndef SIGNAL_RADAR_H
#define SIGNAL_RADAR_H

#include <Arduino.h>
#include <vector>
#include "wifi_scanner.h"

class SignalRadar {
public:
    void update(WiFiScanner& scanner);
    String getRadarJSON();
    void drawRadar(Adafruit_ST7735& tft);
    
private:
    struct RadarPoint {
        String ssid;
        int rssi;
        int angle;
        int distance;
        bool isSecure;
    };
    std::vector<RadarPoint> points;
    int rssiToDistance(int rssi);
    int channelToAngle(int channel);
};

#endif // SIGNAL_RADAR_H
