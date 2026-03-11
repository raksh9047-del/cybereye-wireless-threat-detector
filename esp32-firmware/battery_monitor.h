#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include <Arduino.h>

class BatteryMonitor {
public:
    void init();
    int getPercentage();
    float getVoltage();
    bool isCharging();
    bool isLow();
    bool isCritical();
    String getStatusJSON();

private:
    int adcPin;
    float readVoltage();
    int voltageToPercent(float voltage);
};

#endif // BATTERY_MONITOR_H
