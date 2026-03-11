#ifndef BATTERY_SAVER_H
#define BATTERY_SAVER_H

#include <Arduino.h>
#include <Preferences.h>

class BatterySaver {
public:
    void init();
    void enable();
    void disable();
    bool isEnabled();
    unsigned long getScanInterval();
    void adjustBrightness(Adafruit_ST7735& tft);
    void savePreference();
    void loadPreference();

private:
    bool enabled;
    Preferences prefs;
};

#endif // BATTERY_SAVER_H
