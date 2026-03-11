#ifndef WIFI_SAFETY_SCORE_H
#define WIFI_SAFETY_SCORE_H

#include <Arduino.h>
#include "wifi_scanner.h"
#include "evil_twin_detector.h"

class WiFiSafetyScore {
public:
    int calculateScore(WiFiScanner& scanner);
    String getScoreJSON();
    String getRating();
    
    struct ScoreBreakdown {
        int encryptionScore;
        int evilTwinScore;
        int openNetworkScore;
        int signalAnomalyScore;
        int overallScore;
        String rating;
    };
    
    ScoreBreakdown getBreakdown();

private:
    ScoreBreakdown breakdown;
    int scoreEncryption(WiFiScanner& scanner);
    int scoreEvilTwins(EvilTwinDetector& detector);
    int scoreOpenNetworks(WiFiScanner& scanner);
    int scoreSignalAnomalies(WiFiScanner& scanner);
};

#endif // WIFI_SAFETY_SCORE_H
