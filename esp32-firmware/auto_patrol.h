#ifndef AUTO_PATROL_H
#define AUTO_PATROL_H

#include <Arduino.h>
#include <Preferences.h>

class AutoPatrol {
public:
    void init();
    void enable();
    void disable();
    bool isEnabled();
    void update();
    String getCurrentMode();
    int getCurrentModeIndex();
    void savePreference();
    void loadPreference();

private:
    bool enabled;
    int currentModeIndex;
    unsigned long lastRotation;
    const char* modes[6] = {
        "WiFi Scan",
        "Evil Twin Check",
        "Deauth Monitor",
        "BLE Scan",
        "Tracker Check",
        "BLE Spam Check"
    };
    int modeCount = 6;
    Preferences prefs;
};

#endif // AUTO_PATROL_H
