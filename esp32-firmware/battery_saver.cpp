#include "battery_saver.h"
#include "config.h"

void BatterySaver::init() {
    enabled = false;
    loadPreference();
    Serial.println("Battery Saver initialized");
}

void BatterySaver::enable() {
    enabled = true;
    Serial.println("Battery Saver enabled");
}

void BatterySaver::disable() {
    enabled = false;
    Serial.println("Battery Saver disabled");
}

bool BatterySaver::isEnabled() {
    return enabled;
}

unsigned long BatterySaver::getScanInterval() {
    if (enabled) {
        return SCAN_INTERVAL_BATTERY_SAVER;
    }
    return SCAN_INTERVAL_NORMAL;
}

void BatterySaver::adjustBrightness(Adafruit_ST7735& tft) {
    if (enabled) {
        // Reduce brightness
        analogWrite(TFT_LED, 50);
    } else {
        // Full brightness
        analogWrite(TFT_LED, 255);
    }
}

void BatterySaver::savePreference() {
    prefs.begin("cybereye", false);
    prefs.putBool("battery_saver", enabled);
    prefs.end();
}

void BatterySaver::loadPreference() {
    prefs.begin("cybereye", true);
    enabled = prefs.getBool("battery_saver", false);
    prefs.end();
}
