#include "device_fingerprint.h"
#include "config.h"
#include <ArduinoJson.h>

String DeviceFingerprint::identifyDevice(String macAddress) {
    String vendor = getVendor(macAddress);
    return vendor;
}

String DeviceFingerprint::getVendor(String macAddress) {
    return lookupVendor(macAddress);
}

String DeviceFingerprint::getDeviceType(String macAddress, String name, int rssi) {
    name.toUpperCase();
    macAddress.toUpperCase();
    
    // Check name for known device types
    if (name.indexOf("IPHONE") >= 0 || name.indexOf("ANDROID") >= 0) {
        return "Smartphone";
    }
    if (name.indexOf("MACBOOK") >= 0 || name.indexOf("LAPTOP") >= 0) {
        return "Laptop";
    }
    if (name.indexOf("WATCH") >= 0) {
        return "Smartwatch";
    }
    if (name.indexOf("AIRTAG") >= 0 || name.indexOf("TILE") >= 0) {
        return "Tracker";
    }
    if (name.indexOf("HOMEKIT") >= 0 || name.indexOf("SMART HOME") >= 0) {
        return "Smart Home";
    }
    if (name.indexOf("PRINTER") >= 0) {
        return "Printer";
    }
    if (name.indexOf("CAMERA") >= 0 || name.indexOf("NEST") >= 0) {
        return "Camera";
    }
    if (name.indexOf("SPEAKER") >= 0 || name.indexOf("HOME POD") >= 0 || name.indexOf("ECHO") >= 0) {
        return "Speaker";
    }
    if (name.indexOf("TV") >= 0 || name.indexOf("ROKU") >= 0 || name.indexOf("FIRETV") >= 0) {
        return "Smart TV";
    }
    
    // Check vendor for common device types
    String vendor = getVendor(macAddress);
    
    if (vendor.indexOf("Apple") >= 0) {
        return "Apple Device";
    }
    if (vendor.indexOf("Samsung") >= 0) {
        return "Samsung Device";
    }
    if (vendor.indexOf("Google") >= 0) {
        return "Google Device";
    }
    if (vendor.indexOf("Amazon") >= 0) {
        return "Amazon Device";
    }
    if (vendor.indexOf("Raspberry") >= 0) {
        return "Raspberry Pi";
    }
    if (vendor.indexOf("Cisco") >= 0 || vendor.indexOf("TP-Link") >= 0) {
        return "Network Device";
    }
    if (vendor.indexOf("Intel") >= 0 || vendor.indexOf("Dell") >= 0 || vendor.indexOf("HP") >= 0) {
        return "Computer";
    }
    
    // Check MAC prefix patterns
    if (macAddress.startsWith("F4:F5:D8") || macAddress.startsWith("3C:22:FB")) {
        return "Google Device";
    }
    if (macAddress.startsWith("A4:83:E7") || macAddress.startsWith("88:66:A5")) {
        return "Apple Device";
    }
    
    return "Unknown Device";
}

String DeviceFingerprint::getFingerprintJSON(String macAddress, String name, int rssi) {
    StaticJsonDocument<512> doc;
    doc["type"] = "fingerprint";
    doc["mac"] = macAddress;
    doc["name"] = name;
    doc["vendor"] = getVendor(macAddress);
    doc["device_type"] = getDeviceType(macAddress, name, rssi);
    doc["rssi"] = rssi;
    
    String output;
    serializeJson(doc, output);
    return output;
}

String DeviceFingerprint::lookupOUI(String macPrefix) {
    return lookupVendor(macPrefix);
}
