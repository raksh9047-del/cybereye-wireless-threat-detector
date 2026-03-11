#include "cyber_tips.h"
#include <avr/pgmspace.h>

const char* CyberTips::tipsEn[] PROGMEM = {
    "Use a different password for each account.",
    "Enable WiFi encryption WPA3 on your router.",
    "Turn off Bluetooth when not in use.",
    "Regularly update your device firmware.",
    "Use a VPN on public networks.",
    "Check app permissions before installing.",
    "Back up your data regularly.",
    "Use a password manager.",
    "Enable Find My Device feature.",
    "Review connected devices on your router.",
    "Use strong passwords with letters, numbers, and symbols.",
    "Don't use public charging stations.",
    "Enable two-factor authentication.",
    "Be careful with social media privacy settings.",
    "Don't click on suspicious links.",
    "Use secure DNS services.",
    "Keep your operating system updated.",
    "Use encrypted messaging apps.",
    "Regularly review app permissions.",
    "Don't share personal information online.",
    "Use biometric authentication when available.",
    "Check website SSL certificates.",
    "Disable auto-connect to WiFi networks.",
    "Use a firewall on your computer.",
    "Be cautious with email attachments.",
    "Monitor your accounts for suspicious activity.",
    "Use secure payment methods online.",
    "Don't use the same security questions.",
    "Shred documents with personal information.",
    "Educate yourself about phishing attacks."
};

const char* CyberTips::tipsHi[] PROGMEM = {
    "Har account ke liye alag password use karo.",
    "Router par WPA3 encryption enable karo.",
    "Bluetooth band rakho jab use na ho.",
    "Device firmware regularly update karo.",
    "Public networks par VPN use karo.",
    "App install karne se pehle permissions check karo.",
    "Data regularly backup karo.",
    "Password manager use karo.",
    "Find My Device feature enable karo.",
    "Router par connected devices review karo.",
    "Strong passwords use karo with letters, numbers, symbols.",
    "Public charging stations use mat karo.",
    "Two-factor authentication enable karo.",
    "Social media privacy settings ke saath careful raho.",
    "Suspicious links par mat click karo.",
    "Secure DNS services use karo.",
    "Operating system updated rakho.",
    "Encrypted messaging apps use karo.",
    "App permissions regularly review karo.",
    "Personal information online mat share karo.",
    "Biometric authentication use karo jab available ho.",
    "Website SSL certificates check karo.",
    "WiFi networks mein auto-connect disable karo.",
    "Computer par firewall use karo.",
    "Email attachments ke saath cautious raho.",
    "Accounts mein suspicious activity monitor karo.",
    "Online secure payment methods use karo.",
    "Same security questions mat use karo.",
    "Personal information wale documents shred karo.",
    "Phishing attacks ke baare mein jaano."
};

const int CyberTips::tipCount = 30;

String CyberTips::getRandomTip() {
    int index = random(tipCount);
    return getTipByIndex(index);
}

String CyberTips::getTipByIndex(int index) {
    if (index < 0 || index >= tipCount) {
        index = 0;
    }
    
    char buffer[128];
    strcpy_P(buffer, (char*)pgm_read_word(&(tipsEn[index])));
    return String(buffer);
}

int CyberTips::getTotalTips() {
    return tipCount;
}
