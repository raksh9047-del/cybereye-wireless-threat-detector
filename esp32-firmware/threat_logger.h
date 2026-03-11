#ifndef THREAT_LOGGER_H
#define THREAT_LOGGER_H

#include <Arduino.h>
#include <vector>
#include <SPIFFS.h>

class ThreatLogger {
public:
    void init();
    void logThreat(String type, String details, String risk, int rssi);
    String getHistoryJSON(int count = 20);
    int getTotalThreats();
    void clearHistory();
    
    struct ThreatEntry {
        unsigned long timestamp;
        String type;
        String details;
        String risk;
        int rssi;
    };
    
    std::vector<ThreatEntry> getRecentThreats(int count);

private:
    void saveToSPIFFS();
    void loadFromSPIFFS();
    std::vector<ThreatEntry> history;
    const char* HISTORY_FILE = "/threat_history.json";
};

#endif // THREAT_LOGGER_H
