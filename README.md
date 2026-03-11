# CyberEye - Offline IoT Cybersecurity System

A complete offline IoT cybersecurity system with ESP32 firmware and Android Kotlin app. Communication via BLE only - NO internet, NO cloud, NO backend servers.

## Project Structure

```
CyberEye/
├── esp32-firmware/          # ESP32 Firmware (Arduino)
│   ├── CyberEye.ino        # Main entry point
│   ├── config.h            # Pin definitions, UUIDs, constants
│   ├── wifi_scanner.h/cpp # WiFi scanning
│   ├── ble_scanner.h/cpp  # BLE scanning
│   ├── evil_twin_detector.h/cpp
│   ├── deauth_detector.h/cpp
│   ├── rogue_device_detector.h/cpp
│   ├── ble_tracker_detector.h/cpp
│   ├── open_wifi_checker.h/cpp
│   ├── ble_spam_detector.h/cpp
│   ├── wifi_safety_score.h/cpp
│   ├── device_fingerprint.h/cpp
│   ├── mac_vendor_lookup.h  # 200+ MAC vendor entries
│   ├── threat_logger.h/cpp
│   ├── auto_patrol.h/cpp
│   ├── signal_radar.h/cpp
│   ├── ble_server.h/cpp
│   ├── tft_display.h/cpp
│   ├── vibration_alert.h/cpp
│   ├── sos_button.h/cpp
│   ├── battery_monitor.h/cpp
│   ├── battery_saver.h/cpp
│   ├── scam_awareness.h/cpp
│   ├── cyber_tips.h/cpp
│   └── language_manager.h/cpp
│
├── android-app/            # Android Kotlin App (Jetpack Compose)
│   └── app/
│       ├── build.gradle.kts
│       └── src/main/
│           ├── AndroidManifest.xml
│           ├── java/com/cybereye/app/
│           │   ├── CyberEyeApp.kt
│           │   ├── MainActivity.kt
│           │   ├── ble/               # BLE communication
│           │   ├── data/              # Models, Database, Repository
│           │   ├── navigation/         # Navigation
│           │   ├── ui/                # Theme, Screens, Components
│           │   └── utils/             # Utilities
│           └── res/                   # Resources
│
└── README.md
```

## Features

### ESP32 Firmware
- WiFi network scanning with detailed information
- BLE device scanning
- Evil Twin WiFi detection
- Deauthentication attack detection
- Rogue device detection
- BLE tracker detection (AirTag, Tile, SmartTag)
- BLE spam detection
- Open WiFi network warnings
- Safety score calculation
- Device fingerprinting with MAC vendor lookup (200+ vendors)
- Threat logging to SPIFFS
- Auto patrol mode
- Signal radar visualization
- TFT display with bilingual support (English/Hindi)
- SOS button with emergency alerts
- Battery monitoring
- Battery saver mode
- Scam awareness alerts
- Cyber security tips

### Android App
- BLE connection to CyberEye device
- Real-time threat notifications
- Dashboard with safety score
- Threat alerts screen
- Signal radar visualization
- Threat history
- Settings (patrol mode, battery saver, language)
- Dark cybersecurity theme

## Hardware Setup

### ESP32 DevKit V1 (38 pin)
- 1.8" ST7735 TFT Display (128x160)
- Vibration Motor on GPIO 13
- SOS Button on GPIO 27
- Battery voltage on GPIO 34
- LED indicator on GPIO 12

## Build Instructions

### ESP32 Firmware
1. Install Arduino IDE or PlatformIO
2. Install ESP32 board support
3. Install required libraries:
   - Adafruit GFX Library
   - Adafruit ST7735 Library
   - ArduinoJson
   - ESP32 BLE Arduino
4. Open CyberEye.ino
5. Upload to ESP32

### Android App
1. Open in Android Studio
2. Sync Gradle
3. Build and run on Android 8.0+ device

## Communication Protocol

BLE characteristics:
- Device Status (notify)
- WiFi Scan Results (notify)
- Threat Alerts (notify)
- Command Input (write)
- WiFi Radar (notify)
- Safety Score (notify)
- Threat History (notify)
- Device Fingerprint (notify)

Commands from Android to ESP32:
- `CMD:SCAN_WIFI` - Trigger WiFi scan
- `CMD:SCAN_BLE` - Trigger BLE scan
- `CMD:PATROL_ON/OFF` - Toggle patrol mode
- `CMD:BATTERY_SAVER_ON/OFF` - Toggle battery saver
- `CMD:SOS` - Trigger SOS
- `CMD:LANG_EN/HI` - Switch language

## Project Status
This Project is currently under development.
The coding and software modules are being implemented and  under testing phase.
Hardware prototype development and real-world testing have not yet been comlpleted.

The project is presently in the development stage, focusing on building and refining the core functionality.

