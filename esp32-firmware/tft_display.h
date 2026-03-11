#ifndef TFT_DISPLAY_H
#define TFT_DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "wifi_scanner.h"
#include "signal_radar.h"

class TFTDisplay {
public:
    void init();
    void showBootScreen();
    void showDashboard(int wifiCount, int bleCount, int threatCount, String safetyRating, int batteryPercent, bool bleConnected);
    void showThreatAlert(String type, String details, String risk);
    void showWiFiList(WiFiScanner& scanner);
    void showBLEList(BLEScanner& scanner);
    void showRadar(SignalRadar& radar);
    void showSafetyScore(int score, String rating);
    void showSOSActive();
    void showPatrolMode(String currentMode);
    void showScamAlert(String scamInfo);
    void showCyberTip(String tip);
    void showBatteryWarning(int percent);
    void showLanguageSwitch(String lang);
    void clearScreen();
    void setLanguage(String lang);

private:
    Adafruit_ST7735 tft;
    String currentLanguage;
    uint16_t riskToColor(String risk);
    void drawHeader(String title);
    void drawBatteryIcon(int percent);
    void drawBLEIcon(bool connected);
    void drawProgressBar(int x, int y, int width, int height, int percent, uint16_t color);
};

#endif // TFT_DISPLAY_H
