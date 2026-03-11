// =====================================================================
// CyberEye - Offline IoT Cybersecurity System
// Main Firmware Entry Point
// =====================================================================

#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <SPIFFS.h>

#include "config.h"

// =====================================================================
// INCLUDE ALL MODULE HEADERS
// =====================================================================

#include "wifi_scanner.h"
#include "ble_scanner.h"
#include "evil_twin_detector.h"
#include "deauth_detector.h"
#include "rogue_device_detector.h"
#include "ble_tracker_detector.h"
#include "open_wifi_checker.h"
#include "ble_spam_detector.h"
#include "wifi_safety_score.h"
#include "device_fingerprint.h"
#include "mac_vendor_lookup.h"
#include "threat_logger.h"
#include "auto_patrol.h"
#include "signal_radar.h"
#include "ble_server.h"
#include "tft_display.h"
#include "vibration_alert.h"
#include "sos_button.h"
#include "battery_monitor.h"
#include "battery_saver.h"
#include "scam_awareness.h"
#include "cyber_tips.h"
#include "language_manager.h"

// =====================================================================
// GLOBAL OBJECTS
// =====================================================================

WiFiScanner wifiScanner;
BLEScanner bleScanner;
EvilTwinDetector evilTwinDetector;
DeauthDetector deauthDetector;
RogueDeviceDetector rogueDetector;
BLETrackerDetector trackerDetector;
OpenWiFiChecker openWifiChecker;
BLESpamDetector bleSpamDetector;
WiFiSafetyScore safetyScore;
DeviceFingerprint fingerprint;
ThreatLogger logger;
AutoPatrol patrol;
SignalRadar radar;
CyberEyeBLEServer bleServer;
TFTDisplay display;
VibrationAlert vibration;
SOSButton sosButton;
BatteryMonitor battery;
BatterySaver batterySaver;
ScamAwareness scamAwareness;
CyberTips cyberTips;
LanguageManager langManager;

// =====================================================================
// GLOBAL VARIABLES
// =====================================================================

unsigned long lastScanTime = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastTipTime = 0;
unsigned long lastStatusSendTime = 0;
int displayPage = 0;
bool initialized = false;

// =====================================================================
// FUNCTION PROTOTYPES
// =====================================================================

void runFullScan();
void runPatrolScan(int modeIndex);
void handleThreat(String type, String alertJSON, String risk);
void handleCommand(String cmd);
String buildStatusJSON();
void updateDisplay();
void sendPeriodicStatus();

// =====================================================================
// SETUP FUNCTION
// =====================================================================

void setup() {
    // Initialize Serial
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println("========================================");
    Serial.println("  CyberEye v1.0 - Starting Up...");
    Serial.println("========================================");
    
    // Initialize SPIFFS
    if (!SPIFFS.begin(true)) {
        Serial.println("SPIFFS Mount Failed!");
    } else {
        Serial.println("SPIFFS Initialized");
    }
    
    // Initialize TFT Display - Show boot splash
    display.init();
    display.showBootScreen();
    delay(2000);
    
    // Initialize Language Manager
    langManager.init();
    
    // Initialize Hardware
    vibration.init();
    sosButton.init();
    battery.init();
    
    // Initialize BLE Server
    bleServer.init();
    
    // Initialize Scanners
    wifiScanner.init();
    bleScanner.init();
    
    // Initialize Detectors
    evilTwinDetector.init();
    deauthDetector.init();
    rogueDetector.init();
    trackerDetector.init();
    bleSpamDetector.init();
    
    // Initialize Logger
    logger.init();
    
    // Initialize Patrol Mode
    patrol.init();
    
    // Initialize Battery Saver
    batterySaver.init();
    
    // Load saved settings
    batterySaver.loadPreference();
    patrol.loadPreference();
    langManager.loadPreference();
    
    // Show ready screen
    display.showDashboard(0, 0, 0, "SAFE", battery.getPercentage(), false);
    vibration.shortBuzz();
    
    // Start initial scan
    lastScanTime = millis();
    
    initialized = true;
    Serial.println("CyberEye Ready!");
    Serial.println("========================================");
}

// =====================================================================
// MAIN LOOP
// =====================================================================

void loop() {
    if (!initialized) return;
    
    // Update SOS Button
    sosButton.update();
    
    // Check for SOS activation
    if (sosButton.isSOSActive()) {
        display.showSOSActive();
        vibration.sosBuzz();
        String sosAlert = "{\"type\":\"sos\",\"risk\":\"critical\",\"timestamp\":" + String(millis()) + "}";
        bleServer.sendThreatAlert(sosAlert);
        delay(100);
        return;
    }
    
    unsigned long currentTime = millis();
    unsigned long scanInterval = batterySaver.isEnabled() ? SCAN_INTERVAL_BATTERY_SAVER : SCAN_INTERVAL_NORMAL;
    
    // Handle BLE commands
    if (bleServer.hasNewCommand()) {
        String cmd = bleServer.getReceivedCommand();
        Serial.print("Command received: ");
        Serial.println(cmd);
        handleCommand(cmd);
        bleServer.clearCommand();
    }
    
    // Scan cycle
    if (currentTime - lastScanTime >= scanInterval) {
        lastScanTime = currentTime;
        
        if (patrol.isEnabled()) {
            patrol.update();
            runPatrolScan(patrol.getCurrentModeIndex());
        } else {
            runFullScan();
        }
    }
    
    // Update display
    if (currentTime - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL) {
        lastDisplayUpdate = currentTime;
        updateDisplay();
    }
    
    // Show tip/scam alert every 60 seconds
    if (currentTime - lastTipTime >= TIP_DISPLAY_INTERVAL) {
        lastTipTime = currentTime;
        if (random(2) == 0) {
            display.showCyberTip(cyberTips.getRandomTip());
        } else {
            display.showScamAlert(scamAwareness.getRandomScamAlert());
        }
        delay(5000);
    }
    
    // Deauth monitoring (if not in battery saver mode)
    if (!batterySaver.isEnabled()) {
        if (deauthDetector.isAttackDetected()) {
            String alert = deauthDetector.getAlertJSON();
            display.showThreatAlert("Deauth Attack", alert, "critical");
            vibration.threatBuzz("critical");
            bleServer.sendThreatAlert(alert);
            logger.logThreat("deauth_attack", alert, "critical", 0);
            deauthDetector.resetCounter();
        }
    }
    
    // Send periodic status
    sendPeriodicStatus();
    
    // Battery check
    if (battery.isLow()) {
        display.showBatteryWarning(battery.getPercentage());
    }
    
    delay(50);
}

// =====================================================================
// FULL SCAN FUNCTION
// =====================================================================

void runFullScan() {
    Serial.println("Running full scan...");
    
    // WiFi scan
    wifiScanner.startScan();
    while (wifiScanner.isScanning()) {
        delay(100);
    }
    
    Serial.print("WiFi networks found: ");
    Serial.println(wifiScanner.getNetworkCount());
    
    // Process WiFi threats
    if (evilTwinDetector.detect(wifiScanner)) {
        String alert = evilTwinDetector.getAlertJSON();
        handleThreat("evil_twin", alert, "high");
    }
    
    // Check open networks
    openWifiChecker.check(wifiScanner);
    if (openWifiChecker.getOpenNetworkCount() > 0) {
        String alert = openWifiChecker.getAlertJSON();
        bleServer.sendThreatAlert(alert);
        logger.logThreat("open_wifi", alert, "medium", 0);
    }
    
    // Safety score
    int score = safetyScore.calculateScore(wifiScanner);
    String scoreJSON = safetyScore.getScoreJSON();
    bleServer.sendSafetyScore(scoreJSON);
    
    // Radar update
    radar.update(wifiScanner);
    bleServer.sendRadarData(radar.getRadarJSON());
    
    // Send WiFi scan results
    bleServer.sendScanResults(wifiScanner.getScanResultsJSON());
    
    // BLE scan
    bleScanner.startScan(BLE_SCAN_DURATION);
    
    // Check BLE threats
    if (trackerDetector.detect(bleScanner)) {
        String alert = trackerDetector.getAlertJSON();
        handleThreat("ble_tracker", alert, "warning");
    }
    
    if (bleSpamDetector.detect(bleScanner)) {
        String alert = bleSpamDetector.getAlertJSON();
        handleThreat("ble_spam", alert, "high");
    }
    
    if (rogueDetector.detectRogueDevices(bleScanner, wifiScanner)) {
        String alert = rogueDetector.getAlertJSON();
        bleServer.sendThreatAlert(alert);
        logger.logThreat("rogue_device", alert, "medium", 0);
    }
    
    // Send device status
    String status = buildStatusJSON();
    bleServer.sendDeviceStatus(status);
    
    Serial.println("Full scan complete");
}

// =====================================================================
// PATROL SCAN FUNCTION
// =====================================================================

void runPatrolScan(int modeIndex) {
    display.showPatrolMode(patrol.getCurrentMode());
    
    switch (modeIndex) {
        case 0: // WiFi Scan
            wifiScanner.startScan();
            while (wifiScanner.isScanning()) { delay(100); }
            bleServer.sendScanResults(wifiScanner.getScanResultsJSON());
            radar.update(wifiScanner);
            bleServer.sendRadarData(radar.getRadarJSON());
            break;
            
        case 1: // Evil Twin Check
            wifiScanner.startScan();
            while (wifiScanner.isScanning()) { delay(100); }
            if (evilTwinDetector.detect(wifiScanner)) {
                handleThreat("evil_twin", evilTwinDetector.getAlertJSON(), "high");
            }
            break;
            
        case 2: // Deauth Monitor
            deauthDetector.startMonitoring();
            delay(5000);
            deauthDetector.stopMonitoring();
            if (deauthDetector.isAttackDetected()) {
                handleThreat("deauth_attack", deauthDetector.getAlertJSON(), "critical");
            }
            break;
            
        case 3: // BLE Scan
            bleScanner.startScan(BLE_SCAN_DURATION);
            break;
            
        case 4: // Tracker Check
            bleScanner.startScan(BLE_SCAN_DURATION);
            if (trackerDetector.detect(bleScanner)) {
                handleThreat("ble_tracker", trackerDetector.getAlertJSON(), "warning");
            }
            break;
            
        case 5: // BLE Spam Check
            bleScanner.startScan(3);
            if (bleSpamDetector.detect(bleScanner)) {
                handleThreat("ble_spam", bleSpamDetector.getAlertJSON(), "high");
            }
            break;
    }
}

// =====================================================================
// HANDLE THREAT FUNCTION
// =====================================================================

void handleThreat(String type, String alertJSON, String risk) {
    display.showThreatAlert(type, alertJSON, risk);
    vibration.threatBuzz(risk);
    bleServer.sendThreatAlert(alertJSON);
    logger.logThreat(type, alertJSON, risk, 0);
}

// =====================================================================
// HANDLE COMMAND FUNCTION
// =====================================================================

void handleCommand(String cmd) {
    Serial.print("Processing command: ");
    Serial.println(cmd);
    
    if (cmd == "CMD:SCAN_WIFI") {
        runFullScan();
    }
    else if (cmd == "CMD:SCAN_BLE") {
        bleScanner.startScan(BLE_SCAN_DURATION);
    }
    else if (cmd == "CMD:PATROL_ON") {
        patrol.enable();
        patrol.savePreference();
    }
    else if (cmd == "CMD:PATROL_OFF") {
        patrol.disable();
        patrol.savePreference();
    }
    else if (cmd == "CMD:BATTERY_SAVER_ON") {
        batterySaver.enable();
        batterySaver.savePreference();
    }
    else if (cmd == "CMD:BATTERY_SAVER_OFF") {
        batterySaver.disable();
        batterySaver.savePreference();
    }
    else if (cmd == "CMD:GET_HISTORY") {
        bleServer.sendThreatHistory(logger.getHistoryJSON());
    }
    else if (cmd == "CMD:CLEAR_HISTORY") {
        logger.clearHistory();
    }
    else if (cmd.startsWith("CMD:WHITELIST_ADD:")) {
        String mac = cmd.substring(18);
        rogueDetector.addToWhitelist(mac);
    }
    else if (cmd.startsWith("CMD:WHITELIST_REMOVE:")) {
        String mac = cmd.substring(21);
        rogueDetector.removeFromWhitelist(mac);
    }
    else if (cmd == "CMD:SOS") {
        sosButton.activateSOS();
    }
    else if (cmd == "CMD:LANG_EN") {
        langManager.setLanguage("en");
        display.setLanguage("en");
        langManager.savePreference();
    }
    else if (cmd == "CMD:LANG_HI") {
        langManager.setLanguage("hi");
        display.setLanguage("hi");
        langManager.savePreference();
    }
    else if (cmd.startsWith("CMD:GET_FINGERPRINT:")) {
        String mac = cmd.substring(19);
        String fingerprintJSON = fingerprint.getFingerprintJSON(mac, "", 0);
        bleServer.sendDeviceFingerprint(fingerprintJSON);
    }
    else {
        Serial.print("Unknown command: ");
        Serial.println(cmd);
    }
}

// =====================================================================
// BUILD STATUS JSON
// =====================================================================

String buildStatusJSON() {
    StaticJsonDocument<512> doc;
    
    doc["device"] = DEVICE_NAME;
    doc["version"] = DEVICE_VERSION;
    doc["battery"] = battery.getPercentage();
    doc["battery_voltage"] = battery.getVoltage();
    doc["charging"] = battery.isCharging();
    doc["ble_connected"] = bleServer.isConnected();
    doc["patrol_mode"] = patrol.isEnabled();
    doc["battery_saver"] = batterySaver.isEnabled();
    doc["language"] = langManager.getLanguage();
    doc["wifi_count"] = wifiScanner.getNetworkCount();
    doc["ble_count"] = bleScanner.getDeviceCount();
    doc["threat_count"] = logger.getTotalThreats();
    doc["uptime"] = millis() / 1000;
    
    String output;
    serializeJson(doc, output);
    return output;
}

// =====================================================================
// UPDATE DISPLAY FUNCTION
// =====================================================================

void updateDisplay() {
    String rating = safetyScore.getRating();
    int wifiCount = wifiScanner.getNetworkCount();
    int bleCount = bleScanner.getDeviceCount();
    int threatCount = logger.getTotalThreats();
    int batteryPercent = battery.getPercentage();
    bool bleConnected = bleServer.isConnected();
    
    display.showDashboard(wifiCount, bleCount, threatCount, rating, batteryPercent, bleConnected);
}

// =====================================================================
// SEND PERIODIC STATUS
// =====================================================================

void sendPeriodicStatus() {
    unsigned long currentTime = millis();
    if (currentTime - lastStatusSendTime >= 5000) {
        lastStatusSendTime = currentTime;
        String status = buildStatusJSON();
        bleServer.sendDeviceStatus(status);
    }
}
