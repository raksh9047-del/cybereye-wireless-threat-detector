#ifndef SOS_BUTTON_H
#define SOS_BUTTON_H

#include <Arduino.h>

class SOSButton {
public:
    void init();
    bool isPressed();
    bool isLongPressed();
    void update();
    bool isSOSActive();
    void activateSOS();
    void deactivateSOS();

private:
    int buttonPin;
    bool sosActive;
    unsigned long pressStartTime;
    bool lastState;
    unsigned long debounceTime;
};

#endif // SOS_BUTTON_H
