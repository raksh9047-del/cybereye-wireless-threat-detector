#include "deauth_detector.h"
#include "config.h"
#include <ArduinoJson.h>

// Static member initialization
int DeauthDetector::deauthPacketCount = 0;
unsigned long DeauthDetector::windowStart = 0;
String DeauthDetector::attackerMAC = "";
String DeauthDetector::targetMAC = "";
bool DeauthDetector::monitoring = false;

void DeauthDetector::init() {
    deauthPacketCount = 0;
    windowStart = millis();
    attackerMAC = "";
    targetMAC = "";
    monitoring = false;
    Serial.println("Deauth Detector initialized");
}

void DeauthDetector::startMonitoring() {
    if (monitoring) return;
    
    monitoring = true;
    deauthPacketCount = 0;
    windowStart = millis();
    attackerMAC = "";
    targetMAC = "";
    
    // Put WiFi in promiscuous mode
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_promiscuous(true);
    esp_wifi_set_promiscuous_rx_cb(&promiscuousCallback);
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
    
    Serial.println("Deauth monitoring started");
}

void DeauthDetector::stopMonitoring() {
    if (!monitoring) return;
    
    monitoring = false;
    esp_wifi_set_promiscuous(false);
    
    Serial.print("Deauth monitoring stopped. Packets captured: ");
    Serial.println(deauthPacketCount);
}

bool DeauthDetector::isAttackDetected() {
    if (!monitoring) {
        // Check if we're past the window
        if (millis() - windowStart >= DEAUTH_WINDOW) {
            return deauthPacketCount > DEAUTH_THRESHOLD;
        }
        return false;
    }
    
    // Check current window
    if (millis() - windowStart >= DEAUTH_WINDOW) {
        bool attack = deauthPacketCount > DEAUTH_THRESHOLD;
        
        // Reset for next window
        deauthPacketCount = 0;
        windowStart = millis();
        
        return attack;
    }
    
    return false;
}

int DeauthDetector::getDeauthCount() {
    return deauthPacketCount;
}

String DeauthDetector::getAlertJSON() {
    StaticJsonDocument<512> doc;
    doc["type"] = "deauth_attack";
    doc["attacker"] = attackerMAC;
    doc["target"] = targetMAC;
    doc["count"] = deauthPacketCount;
    doc["risk"] = "critical";
    doc["timestamp"] = millis();
    
    String output;
    serializeJson(doc, output);
    return output;
}

void DeauthDetector::resetCounter() {
    deauthPacketCount = 0;
    attackerMAC = "";
    targetMAC = "";
}

String DeauthDetector::macToString(const uint8_t* mac) {
    char buffer[18];
    snprintf(buffer, sizeof(buffer), "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return String(buffer);
}

void DeauthDetector::promiscuousCallback(void* buf, wifi_promiscuous_pkt_type_t type) {
    if (!monitoring) return;
    
    wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
    
    // Check if it's a management frame
    if (type != WIFI_PKT_MGMT) return;
    
    // Parse frame control
    // Frame control is first 2 bytes
    uint16_t frameControl = pkt->payload[0] | (pkt->payload[1] << 8);
    
    // Get subtype (bits 8-12)
    uint8_t subtype = (frameControl >> 4) & 0xFF;
    
    // Check for deauthentication (0x0C) or disassociation (0x0A)
    if (subtype == 0x0C || subtype == 0x0A) {
        deauthPacketCount++;
        
        // Extract MAC addresses from payload
        // Destination MAC is at bytes 4-9
        // Source MAC is at bytes 10-15
        // BSSID is at bytes 16-21
        
        if (pkt->payload_len >= 24) {
            attackerMAC = macToString((const uint8_t*)&pkt->payload[10]);
            targetMAC = macToString((const uint8_t*)&pkt->payload[4]);
            
            Serial.print("Deauth packet detected! Src: ");
            Serial.print(attackerMAC);
            Serial.print(" Dst: ");
            Serial.println(targetMAC);
        }
    }
}
