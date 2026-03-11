#include "threat_logger.h"
#include "config.h"
#include <ArduinoJson.h>

void ThreatLogger::init() {
    history.clear();
    loadFromSPIFFS();
    Serial.println("Threat Logger initialized");
}

void ThreatLogger::logThreat(String type, String details, String risk, int rssi) {
    ThreatEntry entry;
    entry.timestamp = millis();
    entry.type = type;
    entry.details = details;
    entry.risk = risk;
    entry.rssi = rssi;
    
    history.insert(history.begin(), entry);
    
    // Keep only MAX_THREAT_HISTORY entries
    if (history.size() > MAX_THREAT_HISTORY) {
        history.pop_back();
    }
    
    saveToSPIFFS();
    
    Serial.print("Threat logged: ");
    Serial.println(type);
}

String ThreatLogger::getHistoryJSON(int count) {
    int size = history.size();
    if (count > size) count = size;
    
    StaticJsonDocument<4096> doc;
    doc["type"] = "threat_history";
    doc["count"] = count;
    doc["total"] = history.size();
    
    JsonArray threatArray = doc.createNestedArray("threats");
    
    for (int i = 0; i < count; i++) {
        JsonObject threat = threatArray.createNestedObject();
        threat["timestamp"] = history[i].timestamp;
        threat["type"] = history[i].type;
        threat["details"] = history[i].details;
        threat["risk"] = history[i].risk;
        threat["rssi"] = history[i].rssi;
    }
    
    String output;
    serializeJson(doc, output);
    return output;
}

int ThreatLogger::getTotalThreats() {
    return history.size();
}

void ThreatLogger::clearHistory() {
    history.clear();
    
    // Delete the file
    if (SPIFFS.exists(HISTORY_FILE)) {
        SPIFFS.remove(HISTORY_FILE);
    }
    
    Serial.println("Threat history cleared");
}

std::vector<ThreatLogger::ThreatEntry> ThreatLogger::getRecentThreats(int count) {
    std::vector<ThreatEntry> recent;
    int size = history.size();
    if (count > size) count = size;
    
    for (int i = 0; i < count; i++) {
        recent.push_back(history[i]);
    }
    
    return recent;
}

void ThreatLogger::saveToSPIFFS() {
    File file = SPIFFS.open(HISTORY_FILE, FILE_WRITE);
    if (!file) {
        Serial.println("Failed to open file for writing");
        return;
    }
    
    StaticJsonDocument<4096> doc;
    JsonArray array = doc.createNestedArray("threats");
    
    for (size_t i = 0; i < history.size(); i++) {
        JsonObject entry = array.createNestedObject();
        entry["timestamp"] = history[i].timestamp;
        entry["type"] = history[i].type;
        entry["details"] = history[i].details;
        entry["risk"] = history[i].risk;
        entry["rssi"] = history[i].rssi;
    }
    
    serializeJson(doc, file);
    file.close();
}

void ThreatLogger::loadFromSPIFFS() {
    if (!SPIFFS.exists(HISTORY_FILE)) {
        return;
    }
    
    File file = SPIFFS.open(HISTORY_FILE, FILE_READ);
    if (!file) {
        Serial.println("Failed to open file for reading");
        return;
    }
    
    StaticJsonDocument<4096> doc;
    DeserializationError error = deserializeJson(doc, file);
    file.close();
    
    if (error) {
        Serial.println("Failed to parse JSON");
        return;
    }
    
    JsonArray array = doc["threats"];
    if (array.isNull()) {
        return;
    }
    
    history.clear();
    
    for (JsonObject entry : array) {
        ThreatEntry threat;
        threat.timestamp = entry["timestamp"];
        threat.type = entry["type"].as<String>();
        threat.details = entry["details"].as<String>();
        threat.risk = entry["risk"].as<String>();
        threat.rssi = entry["rssi"];
        
        history.push_back(threat);
    }
    
    Serial.print("Loaded ");
    Serial.print(history.size());
    Serial.println(" threats from history");
}
