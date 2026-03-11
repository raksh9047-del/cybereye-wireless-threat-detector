#ifndef VIBRATION_ALERT_H
#define VIBRATION_ALERT_H

#include <Arduino.h>

class VibrationAlert {
public:
    void init();
    void shortBuzz();
    void doubleBuzz();
    void longBuzz();
    void sosBuzz();
    void threatBuzz(String riskLevel);
    void stop();

private:
    int motorPin;
    void buzz(int duration);
    void pattern(int* durations, int count);
};

#endif // VIBRATION_ALERT_H
