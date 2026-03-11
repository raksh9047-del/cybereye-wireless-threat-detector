#include "signal_radar.h"
#include "config.h"
#include <ArduinoJson.h>

void SignalRadar::update(WiFiScanner& scanner) {
    points.clear();
    
    int networkCount = scanner.getNetworkCount();
    
    for (int i = 0; i < networkCount; i++) {
        RadarPoint point;
        point.ssid = scanner.getSSID(i);
        point.rssi = scanner.getRSSI(i);
        point.angle = channelToAngle(scanner.getChannel(i));
        point.distance = rssiToDistance(point.rssi);
        
        // Check if secure
        int encType = scanner.getEncryptionType(i);
        point.isSecure = (encType != WIFI_AUTH_OPEN && encType != WIFI_AUTH_WEP);
        
        points.push_back(point);
    }
}

String SignalRadar::getRadarJSON() {
    StaticJsonDocument<2048> doc;
    doc["type"] = "radar";
    doc["count"] = points.size();
    
    JsonArray pointArray = doc.createNestedArray("points");
    
    for (size_t i = 0; i < points.size(); i++) {
        JsonObject point = pointArray.createNestedObject();
        point["ssid"] = points[i].ssid;
        point["rssi"] = points[i].rssi;
        point["angle"] = points[i].angle;
        point["dist"] = points[i].distance;
        point["secure"] = points[i].isSecure;
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

void SignalRadar::drawRadar(Adafruit_ST7735& tft) {
    // Radar drawing code for TFT display
    // This would draw concentric circles and network points
    // For now, simplified placeholder
    tft.fillScreen(ST7735_BLACK);
    tft.setTextColor(ST7735_GREEN);
    tft.setTextSize(1);
    tft.setCursor(10, 10);
    tft.print("Radar View");
}

int SignalRadar::rssiToDistance(int rssi) {
    // Convert RSSI to distance (0-100)
    // -30 dBm = 0 (close)
    // -100 dBm = 100 (far)
    int distance = map(rssi, -30, -100, 0, 100);
    if (distance < 0) distance = 0;
    if (distance > 100) distance = 100;
    return distance;
}

int SignalRadar::channelToAngle(int channel) {
    // Map WiFi channel (1-14) to angle (0-360)
    if (channel < 1) channel = 1;
    if (channel > 14) channel = 14;
    return map(channel, 1, 14, 0, 360);
}
