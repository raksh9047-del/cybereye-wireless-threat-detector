#include "tft_display.h"
#include "config.h"

void TFTDisplay::init() {
    // Initialize TFT display
    tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(ST7735_BLACK);
    tft.setRotation(1);
    
    // Turn on backlight
    pinMode(TFT_LED, OUTPUT);
    digitalWrite(TFT_LED, HIGH);
    
    currentLanguage = "en";
    Serial.println("TFT Display initialized");
}

void TFTDisplay::showBootScreen() {
    tft.fillScreen(ST7735_BLACK);
    
    // Draw CyberEye logo text
    tft.setTextColor(ST7735_GREEN);
    tft.setTextSize(3);
    tft.setCursor(25, 40);
    tft.print("CyberEye");
    
    tft.setTextSize(1);
    tft.setCursor(55, 70);
    tft.print("v1.0.0");
    
    // Draw shield icon (simplified)
    tft.drawRect(65, 90, 30, 35, ST7735_GREEN);
    tft.fillRect(75, 95, 10, 25, ST7735_GREEN);
    
    // Draw progress bar
    for (int i = 0; i < 100; i += 5) {
        drawProgressBar(20, 140, 120, 10, i, ST7735_GREEN);
        delay(30);
    }
    
    delay(500);
}

void TFTDisplay::showDashboard(int wifiCount, int bleCount, int threatCount, String safetyRating, int batteryPercent, bool bleConnected) {
    tft.fillScreen(ST7735_BLACK);
    
    // Header
    tft.setTextColor(ST7735_WHITE);
    tft.setTextSize(1);
    tft.setCursor(5, 5);
    tft.print("CyberEye");
    
    // Battery icon
    drawBatteryIcon(batteryPercent);
    
    // BLE status
    drawBLEIcon(bleConnected);
    
    // WiFi count
    tft.setTextSize(2);
    tft.setCursor(10, 30);
    tft.setTextColor(ST7735_CYAN);
    tft.print("WiFi: ");
    tft.print(wifiCount);
    
    // BLE count
    tft.setCursor(10, 55);
    tft.setTextColor(ST7735_MAGENTA);
    tft.print("BLE: ");
    tft.print(bleCount);
    
    // Threat count
    tft.setCursor(10, 80);
    if (threatCount > 0) {
        tft.setTextColor(ST7735_RED);
    } else {
        tft.setTextColor(ST7735_GREEN);
    }
    tft.print("Threats: ");
    tft.print(threatCount);
    
    // Safety rating
    tft.setTextSize(1);
    tft.setCursor(10, 105);
    tft.setTextColor(ST7735_WHITE);
    tft.print("Safety: ");
    
    if (safetyRating == "SAFE") {
        tft.setTextColor(ST7735_GREEN);
    } else if (safetyRating == "MODERATE") {
        tft.setTextColor(ST7735_YELLOW);
    } else if (safetyRating == "RISKY") {
        tft.setTextColor(0xFD80); // Orange
    } else {
        tft.setTextColor(ST7735_RED);
    }
    tft.print(safetyRating);
}

void TFTDisplay::showThreatAlert(String type, String details, String risk) {
    tft.fillScreen(ST7735_BLACK);
    
    // Draw warning border
    uint16_t color = riskToColor(risk);
    for (int i = 0; i < 5; i++) {
        tft.drawRect(i, i, 160 - i*2, 128 - i*2, color);
    }
    
    // Warning text
    tft.setTextSize(2);
    tft.setTextColor(color);
    tft.setCursor(15, 20);
    tft.print("WARNING!");
    
    // Threat type
    tft.setTextSize(1);
    tft.setTextColor(ST7735_YELLOW);
    tft.setCursor(10, 50);
    tft.print("Type: ");
    tft.print(type);
    
    // Risk level
    tft.setCursor(10, 65);
    tft.setTextColor(color);
    tft.print("Risk: ");
    tft.print(risk);
    
    // Details
    tft.setTextColor(ST7735_WHITE);
    tft.setCursor(10, 85);
    if (details.length() > 30) {
        tft.print(details.substring(0, 30));
    } else {
        tft.print(details);
    }
    
    delay(3000);
}

void TFTDisplay::showWiFiList(WiFiScanner& scanner) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("WiFi Networks");
    
    int count = scanner.getNetworkCount();
    tft.setCursor(10, 20);
    tft.setTextColor(ST7735_WHITE);
    tft.print("Found: ");
    tft.print(count);
    tft.print(" networks");
}

void TFTDisplay::showBLEList(BLEScanner& scanner) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("BLE Devices");
    
    int count = scanner.getDeviceCount();
    tft.setCursor(10, 20);
    tft.setTextColor(ST7735_WHITE);
    tft.print("Found: ");
    tft.print(count);
    tft.print(" devices");
}

void TFTDisplay::showRadar(SignalRadar& radar) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Signal Radar");
    
    // Draw radar circles
    tft.drawCircle(64, 64, 20, ST7735_GREEN);
    tft.drawCircle(64, 64, 40, ST7735_GREEN);
    tft.drawCircle(64, 64, 60, ST7735_GREEN);
}

void TFTDisplay::showSafetyScore(int score, String rating) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Safety Score");
    
    tft.setTextSize(3);
    tft.setCursor(50, 50);
    
    if (rating == "SAFE") {
        tft.setTextColor(ST7735_GREEN);
    } else if (rating == "MODERATE") {
        tft.setTextColor(ST7735_YELLOW);
    } else if (rating == "RISKY") {
        tft.setTextColor(0xFD80);
    } else {
        tft.setTextColor(ST7735_RED);
    }
    
    tft.print(score);
    
    tft.setTextSize(1);
    tft.setCursor(60, 80);
    tft.setTextColor(ST7735_WHITE);
    tft.print(rating);
}

void TFTDisplay::showSOSActive() {
    tft.fillScreen(ST7735_RED);
    
    tft.setTextSize(3);
    tft.setTextColor(ST7735_WHITE);
    tft.setCursor(40, 50);
    tft.print("SOS");
    
    tft.setTextSize(1);
    tft.setCursor(30, 90);
    tft.print("ACTIVE - Press to cancel");
}

void TFTDisplay::showPatrolMode(String currentMode) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Patrol Mode");
    
    tft.setTextSize(1);
    tft.setTextColor(ST7735_CYAN);
    tft.setCursor(10, 30);
    tft.print("Current: ");
    tft.print(currentMode);
    
    tft.setTextColor(ST7735_WHITE);
    tft.setCursor(10, 50);
    tft.print("Rotating through scan modes...");
}

void TFTDisplay::showScamAlert(String scamInfo) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Scam Alert");
    
    tft.setTextSize(1);
    tft.setTextColor(ST7735_YELLOW);
    tft.setCursor(5, 25);
    
    // Print in multiple lines
    int pos = 0;
    int line = 0;
    while (pos < scamInfo.length() && line < 5) {
        String sub = scamInfo.substring(pos, min(pos + 30, (int)scamInfo.length()));
        tft.setCursor(5, 25 + line * 18);
        tft.print(sub);
        pos += 30;
        line++;
    }
}

void TFTDisplay::showCyberTip(String tip) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Cyber Tip");
    
    tft.setTextSize(1);
    tft.setTextColor(ST7735_GREEN);
    tft.setCursor(5, 25);
    
    // Print in multiple lines
    int pos = 0;
    int line = 0;
    while (pos < tip.length() && line < 5) {
        String sub = tip.substring(pos, min(pos + 30, (int)tip.length()));
        tft.setCursor(5, 25 + line * 18);
        tft.print(sub);
        pos += 30;
        line++;
    }
}

void TFTDisplay::showBatteryWarning(int percent) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Battery Warning");
    
    tft.setTextSize(2);
    tft.setTextColor(ST7735_RED);
    tft.setCursor(20, 40);
    tft.print("LOW!");
    
    tft.setTextSize(1);
    tft.setTextColor(ST7735_WHITE);
    tft.setCursor(20, 70);
    tft.print("Battery: ");
    tft.print(percent);
    tft.print("%");
    
    delay(2000);
}

void TFTDisplay::showLanguageSwitch(String lang) {
    tft.fillScreen(ST7735_BLACK);
    drawHeader("Language");
    
    tft.setTextSize(1);
    tft.setTextColor(ST7735_GREEN);
    tft.setCursor(20, 40);
    tft.print("Switched to: ");
    tft.print(lang);
    
    delay(1000);
}

void TFTDisplay::clearScreen() {
    tft.fillScreen(ST7735_BLACK);
}

void TFTDisplay::setLanguage(String lang) {
    currentLanguage = lang;
}

uint16_t TFTDisplay::riskToColor(String risk) {
    if (risk == "critical" || risk == "high") {
        return ST7735_RED;
    } else if (risk == "medium") {
        return 0xFD80; // Orange
    } else if (risk == "warning") {
        return ST7735_YELLOW;
    } else {
        return ST7735_BLUE;
    }
}

void TFTDisplay::drawHeader(String title) {
    tft.fillRect(0, 0, 160, 15, ST7735_BLUE);
    tft.setTextSize(1);
    tft.setTextColor(ST7735_WHITE);
    tft.setCursor(5, 4);
    tft.print(title);
}

void TFTDisplay::drawBatteryIcon(int percent) {
    int x = 130;
    int y = 5;
    int width = 25;
    int height = 12;
    
    // Battery outline
    tft.drawRect(x, y, width, height, ST7735_WHITE);
    tft.fillRect(x + width, y + 3, 2, 6, ST7735_WHITE);
    
    // Fill based on percentage
    int fillWidth = map(percent, 0, 100, 0, width - 2);
    uint16_t color = ST7735_GREEN;
    if (percent < 20) {
        color = ST7735_RED;
    } else if (percent < 50) {
        color = ST7735_YELLOW;
    }
    tft.fillRect(x + 1, y + 1, fillWidth, height - 2, color);
}

void TFTDisplay::drawBLEIcon(bool connected) {
    int x = 5;
    int y = 5;
    
    if (connected) {
        tft.setTextColor(ST7735_GREEN);
    } else {
        tft.setTextColor(ST7735_RED);
    }
    tft.setTextSize(1);
    tft.setCursor(x, y);
    tft.print("BLE");
}

void TFTDisplay::drawProgressBar(int x, int y, int width, int height, int percent, uint16_t color) {
    int fillWidth = map(percent, 0, 100, 0, width);
    tft.fillRect(x, y, width, height, ST7735_BLACK);
    tft.drawRect(x, y, width, height, color);
    tft.fillRect(x + 1, y + 1, fillWidth - 2, height - 2, color);
}
