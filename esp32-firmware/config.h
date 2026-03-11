// =====================================================================
// CyberEye - Offline IoT Cybersecurity System
// Configuration File - Pin Definitions, UUIDs, and Constants
// =====================================================================

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// =====================================================================
// HARDWARE PIN DEFINITIONS
// =====================================================================

// TFT Display (ST7735 1.8" 128x160)
#define TFT_CS       5    // Chip Select
#define TFT_RST      4    // Reset
#define TFT_DC       2    // Data/Command
#define TFT_MOSI     23   // Serial Data
#define TFT_SCK      18   // Serial Clock
#define TFT_LED      15   // Backlight

// Vibration Motor
#define VIBRATION_PIN 13  // Active HIGH through transistor

// SOS Button
#define SOS_BUTTON_PIN 27 // INPUT_PULLUP, active LOW

// Battery Monitor
#define BATTERY_ADC_PIN 34 // ADC pin for voltage divider
#define LED_INDICATOR   12 // Status LED

// =====================================================================
// BLE UUIDs
// =====================================================================

#define CYBEREYE_SERVICE_UUID        "12345678-1234-1234-1234-123456789abc"
#define DEVICE_STATUS_UUID           "12345678-1234-1234-1234-123456789ab1"
#define SCAN_RESULTS_UUID            "12345678-1234-1234-1234-123456789ab2"
#define THREAT_ALERT_UUID            "12345678-1234-1234-1234-123456789ab3"
#define COMMAND_INPUT_UUID           "12345678-1234-1234-1234-123456789ab4"
#define WIFI_RADAR_UUID              "12345678-1234-1234-1234-123456789ab5"
#define SAFETY_SCORE_UUID            "12345678-1234-1234-1234-123456789ab6"
#define THREAT_HISTORY_UUID          "12345678-1234-1234-1234-123456789ab7"
#define DEVICE_FINGERPRINT_UUID      "12345678-1234-1234-1234-123456789ab8"

// =====================================================================
// TIMING CONSTANTS (in milliseconds)
// =====================================================================

#define SCAN_INTERVAL_NORMAL         10000   // 10 seconds
#define SCAN_INTERVAL_BATTERY_SAVER   30000   // 30 seconds
#define PATROL_ROTATION_INTERVAL     15000   // 15 seconds
#define DEAUTH_WINDOW                 5000    // 5 seconds
#define BLE_SCAN_DURATION             5       // 5 seconds
#define DISPLAY_UPDATE_INTERVAL      2000    // 2 seconds
#define TIP_DISPLAY_INTERVAL         60000   // 60 seconds

// =====================================================================
// THRESHOLD VALUES
// =====================================================================

#define DEAUTH_THRESHOLD             10       // Packets per second
#define BLE_SPAM_THRESHOLD           50       // Advertisements per scan
#define EVIL_TWIN_RSSI_THRESHOLD     -70      // dBm
#define MAX_THREAT_HISTORY           100
#define BATTERY_LOW_THRESHOLD        15       // Percentage
#define BATTERY_CRITICAL_THRESHOLD   5        // Percentage

// =====================================================================
// BATTERY VOLTAGE DIVIDER CONFIGURATION
// =====================================================================

#define BATTERY_DIVIDER_R1           100000   // 100K ohms
#define BATTERY_DIVIDER_R2           100000   // 100K ohms
#define BATTERY_MAX_VOLTAGE          4.2f     // Fully charged 18650
#define BATTERY_MIN_VOLTAGE          3.0f     // Empty 18650
#define ADC_MAX                      4095     // 12-bit ADC
#define ADC_REFERENCE                3.3f     // ESP32 ADC reference

// =====================================================================
// WIFI CONFIGURATION
// =====================================================================

#define WIFI_CHANNEL_MAX             14       // 2.4GHz channels
#define WIFI_SCAN_MAX_NETWORKS       50       // Max networks to store

// =====================================================================
// BLE CONFIGURATION
// =====================================================================

#define BLE_DEVICE_NAME              "CyberEye"
#define BLE_ADVERTISING_NAME         "CyberEye"
#define BLE_SCAN_WINDOW              0x30     // Scan window
#define BLE_SCAN_INTERVAL            0x30     // Scan interval

// =====================================================================
// STORAGE CONFIGURATION
// =====================================================================

#define SPIFFS_THREAT_FILE           "/threat_history.json"
#define SPIFFS_WHITELIST_FILE        "/whitelist.json"
#define SPIFFS_SETTINGS_FILE         "/settings.json"
#define PREFERENCES_NAMESPACE        "cybereye"

// =====================================================================
// ENCRYPTION TYPES (from WiFi.h)
// =====================================================================

#define ENC_OPEN          0
#define ENC_WEP           1
#define ENC_WPA           2
#define ENC_WPA2          3
#define ENC_WPA_WPA2      4
#define ENC_WPA3          5
#define ENC_WPA2_ENTERPRISE 6
#define ENC_UNKNOWN       7

// =====================================================================
// DEVICE INFO
// =====================================================================

#define DEVICE_NAME        "CyberEye"
#define DEVICE_VERSION     "1.0.0"
#define DEVICE_FIRMWARE    "CyberEye v1.0.0 - Offline IoT Cybersecurity System"

// =====================================================================
// LANGUAGE SETTINGS
// =====================================================================

#define LANG_ENGLISH       "en"
#define LANG_HINDI         "hi"
#define DEFAULT_LANGUAGE   LANG_ENGLISH

#endif // CONFIG_H
