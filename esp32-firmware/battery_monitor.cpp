#include "battery_monitor.h"
#include "config.h"
#include <ArduinoJson.h>

void BatteryMonitor::init() {
    adcPin = BATTERY_ADC_PIN;
    pinMode(adcPin, INPUT);
    Serial.println("Battery Monitor initialized");
}

int BatteryMonitor::getPercentage() {
    float voltage = readVoltage();
    return voltageToPercent(voltage);
}

float BatteryMonitor::getVoltage() {
    return readVoltage();
}

bool BatteryMonitor::isCharging() {
    // This would need a charging detection pin
    // For now, return false
    return false;
}

bool BatteryMonitor::isLow() {
    return (getPercentage() < BATTERY_LOW_THRESHOLD);
}

bool BatteryMonitor::isCritical() {
    return (getPercentage() < BATTERY_CRITICAL_THRESHOLD);
}

String BatteryMonitor::getStatusJSON() {
    StaticJsonDocument<256> doc;
    doc["percentage"] = getPercentage();
    doc["voltage"] = getVoltage();
    doc["charging"] = isCharging();
    doc["low"] = isLow();
    
    String output;
    serializeJson(doc, output);
    return output;
}

float BatteryMonitor::readVoltage() {
    // Read ADC
    int adcValue = analogRead(adcPin);
    
    // Calculate voltage from voltage divider
    // Vout = Vin * R2 / (R1 + R2)
    // Vin = Vout * (R1 + R2) / R2
    float vout = (adcValue * ADC_REFERENCE) / ADC_MAX;
    float vin = vout * (BATTERY_DIVIDER_R1 + BATTERY_DIVIDER_R2) / BATTERY_DIVIDER_R2;
    
    return vin;
}

int BatteryMonitor::voltageToPercent(float voltage) {
    // Map voltage to percentage
    // 4.2V = 100%, 3.0V = 0%
    if (voltage >= BATTERY_MAX_VOLTAGE) return 100;
    if (voltage <= BATTERY_MIN_VOLTAGE) return 0;
    
    int percent = map(voltage * 1000, BATTERY_MIN_VOLTAGE * 1000, BATTERY_MAX_VOLTAGE * 1000, 0, 100);
    return percent;
}
