#include "language_manager.h"
#include "config.h"

void LanguageManager::init() {
    currentLang = DEFAULT_LANGUAGE;
    loadPreference();
    loadTexts();
    Serial.println("Language Manager initialized");
}

void LanguageManager::setLanguage(String lang) {
    if (lang == "en" || lang == "hi") {
        currentLang = lang;
        Serial.print("Language set to: ");
        Serial.println(lang);
    }
}

String LanguageManager::getLanguage() {
    return currentLang;
}

String LanguageManager::getText(String key) {
    if (currentLang == "hi") {
        if (hindiTexts.count(key) > 0) {
            return hindiTexts[key];
        }
    } else {
        if (englishTexts.count(key) > 0) {
            return englishTexts[key];
        }
    }
    return key;
}

void LanguageManager::savePreference() {
    prefs.begin("cybereye", false);
    prefs.putString("language", currentLang);
    prefs.end();
}

void LanguageManager::loadPreference() {
    prefs.begin("cybereye", true);
    currentLang = prefs.getString("language", DEFAULT_LANGUAGE);
    prefs.end();
}

void LanguageManager::loadTexts() {
    // English texts
    englishTexts["app_name"] = "CyberEye";
    englishTexts["scanning"] = "Scanning...";
    englishTexts["threat_detected"] = "Threat Detected!";
    englishTexts["safe"] = "Safe";
    englishTexts["dangerous"] = "Dangerous";
    englishTexts["wifi_networks"] = "WiFi Networks";
    englishTexts["ble_devices"] = "BLE Devices";
    englishTexts["battery"] = "Battery";
    englishTexts["connected"] = "Connected";
    englishTexts["disconnected"] = "Disconnected";
    englishTexts["sos_active"] = "SOS ACTIVE";
    englishTexts["patrol_mode"] = "Patrol Mode";
    englishTexts["evil_twin"] = "Evil Twin WiFi";
    englishTexts["deauth_attack"] = "Deauth Attack";
    englishTexts["rogue_device"] = "Rogue Device";
    englishTexts["tracker_found"] = "Tracker Found";
    englishTexts["open_wifi"] = "Open WiFi";
    englishTexts["ble_spam"] = "BLE Spam";
    englishTexts["safety_score"] = "Safety Score";
    englishTexts["battery_low"] = "Battery Low";
    englishTexts["dashboard"] = "Dashboard";
    englishTexts["threats"] = "Threats";
    englishTexts["radar"] = "Radar";
    englishTexts["settings"] = "Settings";
    englishTexts["scan_now"] = "Scan Now";
    englishTexts["moderate"] = "Moderate Risk";
    englishTexts["risky"] = "Risky";
    
    // Hindi texts (romanized)
    hindiTexts["app_name"] = "CyberEye";
    hindiTexts["scanning"] = "Scan ho raha hai...";
    hindiTexts["threat_detected"] = "Khatra Mila!";
    hindiTexts["safe"] = "Surakshit";
    hindiTexts["dangerous"] = "Khatarnak";
    hindiTexts["wifi_networks"] = "WiFi Network";
    hindiTexts["ble_devices"] = "BLE Upkaran";
    hindiTexts["battery"] = "Battery";
    hindiTexts["connected"] = "Juda Hua";
    hindiTexts["disconnected"] = "Alag Hua";
    hindiTexts["sos_active"] = "SOS CHALU";
    hindiTexts["patrol_mode"] = "Patrol Mode";
    hindiTexts["evil_twin"] = "Nakli WiFi";
    hindiTexts["deauth_attack"] = "Deauth Hamla";
    hindiTexts["rogue_device"] = "Anjaana Upkaran";
    hindiTexts["tracker_found"] = "Tracker Mila";
    hindiTexts["open_wifi"] = "Khula WiFi";
    hindiTexts["ble_spam"] = "BLE Spam";
    hindiTexts["safety_score"] = "Suraksha Score";
    hindiTexts["battery_low"] = "Battery Kam";
    hindiTexts["dashboard"] = "Dashboard";
    hindiTexts["threats"] = "Khatre";
    hindiTexts["radar"] = "Radar";
    hindiTexts["settings"] = "Settings";
    hindiTexts["scan_now"] = "Abhi Scan Karein";
    hindiTexts["moderate"] = "Madhyam Jokhim";
    hindiTexts["risky"] = "Jokhim Wala";
}
