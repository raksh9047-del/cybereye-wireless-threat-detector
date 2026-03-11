#include "auto_patrol.h"
#include "config.h"

void AutoPatrol::init() {
    enabled = false;
    currentModeIndex = 0;
    lastRotation = millis();
    Serial.println("Auto Patrol initialized");
}

void AutoPatrol::enable() {
    enabled = true;
    currentModeIndex = 0;
    lastRotation = millis();
    Serial.println("Auto Patrol enabled");
}

void AutoPatrol::disable() {
    enabled = false;
    Serial.println("Auto Patrol disabled");
}

bool AutoPatrol::isEnabled() {
    return enabled;
}

void AutoPatrol::update() {
    if (!enabled) return;
    
    unsigned long currentTime = millis();
    
    // Check if it's time to rotate
    if (currentTime - lastRotation >= PATROL_ROTATION_INTERVAL) {
        lastRotation = currentTime;
        currentModeIndex++;
        
        if (currentModeIndex >= modeCount) {
            currentModeIndex = 0;
        }
        
        Serial.print("Patrol mode: ");
        Serial.println(getCurrentMode());
    }
}

String AutoPatrol::getCurrentMode() {
    if (currentModeIndex >= 0 && currentModeIndex < modeCount) {
        return String(modes[currentModeIndex]);
    }
    return "Unknown";
}

int AutoPatrol::getCurrentModeIndex() {
    return currentModeIndex;
}

void AutoPatrol::savePreference() {
    prefs.begin("cybereye", false);
    prefs.putBool("patrol_enabled", enabled);
    prefs.end();
}

void AutoPatrol::loadPreference() {
    prefs.begin("cybereye", true);
    enabled = prefs.getBool("patrol_enabled", false);
    prefs.end();
}
