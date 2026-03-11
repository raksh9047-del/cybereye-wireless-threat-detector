#ifndef SCAM_AWARENESS_H
#define SCAM_AWARENESS_H

#include <Arduino.h>

class ScamAwareness {
public:
    String getRandomScamAlert();
    String getScamAlertByIndex(int index);
    int getTotalAlerts();

private:
    static const char* scamAlertsEn[];
    static const char* scamAlertsHi[];
    static const int alertCount;
};

#endif // SCAM_AWARENESS_H
