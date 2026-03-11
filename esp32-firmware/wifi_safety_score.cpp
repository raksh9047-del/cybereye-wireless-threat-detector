#include "wifi_safety_score.h"
#include "config.h"
#include <ArduinoJson.h>

int WiFiSafetyScore::calculateScore(WiFiScanner& scanner) {
    // Start with 100 points
    int score = 100;
    
    // Calculate individual scores
    breakdown.encryptionScore = scoreEncryption(scanner);
    breakdown.evilTwinScore = scoreEvilTwins(EvilTwinDetector()); // Would need actual detector
    breakdown.openNetworkScore = scoreOpenNetworks(scanner);
    breakdown.signalAnomalyScore = scoreSignalAnomalies(scanner);
    
    // Apply deductions
    score -= (100 - breakdown.encryptionScore);
    score -= (100 - breakdown.evilTwinScore);
    score -= (100 - breakdown.openNetworkScore);
    score -= (100 - breakdown.signalAnomalyScore);
    
    // Ensure score is between 0 and 100
    if (score < 0) score = 0;
    if (score > 100) score = 100;
    
    breakdown.overallScore = score;
    breakdown.rating = getRating();
    
    return score;
}

String WiFiSafetyScore::getScoreJSON() {
    StaticJsonDocument<512> doc;
    doc["type"] = "safety_score";
    doc["overall"] = breakdown.overallScore;
    doc["rating"] = breakdown.rating;
    doc["encryption"] = breakdown.encryptionScore;
    doc["evil_twin"] = breakdown.evilTwinScore;
    doc["open_net"] = breakdown.openNetworkScore;
    doc["signal"] = breakdown.signalAnomalyScore;
    
    String output;
    serializeJson(doc, output);
    return output;
}

String WiFiSafetyScore::getRating() {
    int score = breakdown.overallScore;
    if (score >= 80) return "SAFE";
    if (score >= 60) return "MODERATE";
    if (score >= 40) return "RISKY";
    return "DANGEROUS";
}

WiFiSafetyScore::ScoreBreakdown WiFiSafetyScore::getBreakdown() {
    return breakdown;
}

int WiFiSafetyScore::scoreEncryption(WiFiScanner& scanner) {
    int networkCount = scanner.getNetworkCount();
    if (networkCount == 0) return 100;
    
    int totalScore = 0;
    
    for (int i = 0; i < networkCount; i++) {
        int encType = scanner.getEncryptionType(i);
        
        switch (encType) {
            case WIFI_AUTH_OPEN:
                totalScore += 0;
                break;
            case WIFI_AUTH_WEP:
                totalScore += 10;
                break;
            case WIFI_AUTH_WPA_PSK:
                totalScore += 50;
                break;
            case WIFI_AUTH_WPA2_PSK:
            case WIFI_AUTH_WPA_WPA2_PSK:
                totalScore += 80;
                break;
            case WIFI_AUTH_WPA3_PSK:
                totalScore += 100;
                break;
            default:
                totalScore += 50;
        }
    }
    
    return totalScore / networkCount;
}

int WiFiSafetyScore::scoreEvilTwins(EvilTwinDetector& detector) {
    // This would need the actual detector
    // For now, return 100 if no evil twins
    int threatCount = detector.getThreatCount();
    if (threatCount == 0) return 100;
    if (threatCount == 1) return 60;
    if (threatCount == 2) return 40;
    return 20;
}

int WiFiSafetyScore::scoreOpenNetworks(WiFiScanner& scanner) {
    int networkCount = scanner.getNetworkCount();
    if (networkCount == 0) return 100;
    
    int openCount = 0;
    for (int i = 0; i < networkCount; i++) {
        if (scanner.getEncryptionType(i) == WIFI_AUTH_OPEN) {
            openCount++;
        }
    }
    
    // More open networks = lower score
    int percentOpen = (openCount * 100) / networkCount;
    return 100 - percentOpen;
}

int WiFiSafetyScore::scoreSignalAnomalies(WiFiScanner& scanner) {
    // Check for suspicious signal patterns
    int networkCount = scanner.getNetworkCount();
    if (networkCount < 2) return 100;
    
    // Check for very strong signals (possible honeypot)
    int suspiciousCount = 0;
    for (int i = 0; i < networkCount; i++) {
        int rssi = scanner.getRSSI(i);
        int encType = scanner.getEncryptionType(i);
        
        // Strong signal + open network = suspicious
        if (rssi > -40 && encType == WIFI_AUTH_OPEN) {
            suspiciousCount++;
        }
    }
    
    if (suspiciousCount == 0) return 100;
    if (suspiciousCount == 1) return 70;
    return 50;
}
