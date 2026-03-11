#include "sos_button.h"
#include "config.h"

void SOSButton::init() {
    buttonPin = SOS_BUTTON_PIN;
    pinMode(buttonPin, INPUT_PULLUP);
    
    sosActive = false;
    pressStartTime = 0;
    lastState = HIGH;
    debounceTime = 50;
    
    Serial.println("SOS Button initialized");
}

bool SOSButton::isPressed() {
    bool currentState = digitalRead(buttonPin);
    return (currentState == LOW);
}

bool SOSButton::isLongPressed() {
    if (isPressed() && pressStartTime > 0) {
        unsigned long pressDuration = millis() - pressStartTime;
        return (pressDuration > 2000); // 2 seconds
    }
    return false;
}

void SOSButton::update() {
    bool currentState = digitalRead(buttonPin);
    
    // Button pressed (LOW)
    if (currentState == LOW && lastState == HIGH) {
        pressStartTime = millis();
    }
    
    // Button released
    if (currentState == HIGH && lastState == LOW) {
        unsigned long pressDuration = millis() - pressStartTime;
        
        // Long press (>2 seconds) toggles SOS
        if (pressDuration > 2000) {
            if (sosActive) {
                deactivateSOS();
            } else {
                activateSOS();
            }
        }
        
        pressStartTime = 0;
    }
    
    lastState = currentState;
}

bool SOSButton::isSOSActive() {
    return sosActive;
}

void SOSButton::activateSOS() {
    sosActive = true;
    Serial.println("SOS ACTIVATED!");
}

void SOSButton::deactivateSOS() {
    sosActive = false;
    Serial.println("SOS deactivated");
}
