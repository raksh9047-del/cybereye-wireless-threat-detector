#include "scam_awareness.h"
#include <avr/pgmspace.h>

const char* ScamAwareness::scamAlertsEn[] PROGMEM = {
    "Never share OTP with anyone. Banks never ask for OTP.",
    "Verify UPI payment requests before accepting.",
    "Free WiFi can be a trap. Avoid entering passwords on public WiFi.",
    "Lottery scams: You can't win a lottery you didn't enter.",
    "Check URL carefully. Phishing sites look similar to real ones.",
    "Don't install APK files from unknown sources.",
    "Government agencies never ask for money over phone.",
    "If a deal looks too good to be true, it probably is.",
    "Always verify the sender before clicking email links.",
    "Use 2-Factor Authentication on all important accounts.",
    "Never give remote access to strangers claiming to be tech support.",
    "KYC update scams: Banks never ask to update KYC via SMS link.",
    "Job offer scams: Real companies don't ask for money upfront.",
    "Investment scams: Guaranteed high returns are always fake.",
    "SIM swap fraud: Contact carrier if phone loses signal suddenly.",
    "Never click on links in suspicious text messages.",
    "Bank officials will never ask for your card PIN or password.",
    "Verify online sellers before making payments.",
    "Don't share personal info on social media quizzes.",
    "Check app permissions before installing.",
    "Use official app stores for downloading apps.",
    "Never share your Aadhaar number with strangers.",
    "Beware of romance scams on dating apps.",
    "Cryptocurrency scams are common. Be very careful.",
    "Public charging stations can steal your data.",
    "Always log out from banking apps after use.",
    "Don't save credit card details in browsers.",
    "Use strong, unique passwords for each account.",
    "Regularly check your bank statements.",
    "Enable transaction alerts on your bank account."
};

const char* ScamAwareness::scamAlertsHi[] PROGMEM = {
    "OTP kisi ko mat batao. Bank kabhi OTP nahi mangta.",
    "UPI payment request verify karo accept karne se pehle.",
    "Free WiFi trap ho sakta hai. Public WiFi par password na daalein.",
    "Lottery scam: Jisme participate nahi kiya, woh nahi jeet sakte.",
    "URL carefully check karo. Phishing sites real jaisi dikh sakti hain.",
    "Unknown sources se APK files install mat karo.",
    "Government agencies phone par paisa nahi mangte.",
    "Agar deal bohot accha lage, toh shayad fraud hai.",
    "Email links click karne se pehle sender verify karo.",
    "Important accounts par 2-Factor Authentication use karo.",
    "Tech supportke naam par strangers ko remote access mat do.",
    "KYC scam: Bank SMS link se KYC update nahi mangta.",
    "Job scam: Real companies pehle paisa nahi mangte.",
    "Investment scam: Guaranteed high returns hamesha fake hote hain.",
    "SIM swap: Phone signal gayab ho toh carrier se contact karo.",
    "Suspicious text messages ke links mat click karo.",
    "Bank wale kabhi card PIN ya password nahi mangte.",
    "Online sellers ko payment se pehle verify karo.",
    "Social media quizzes par personal info mat share karo.",
    "App install karne se pehle permissions check karo.",
    "Apps download ke liye official app stores use karo.",
    "Apna Aadhaar number strangers ke saath mat share karo.",
    "Dating apps par romance scams se beware karo.",
    "Cryptocurrency scams common hain. Bohot careful raho.",
    "Public charging stations se data chura sakte hain.",
    "Banking apps se hamesha logout karo.",
    "Browsers me credit card details save mat karo.",
    "Har account ke liye strong, unique password use karo.",
    "Bank statements regularly check karo.",
    "Bank account par transaction alerts enable karo."
};

const int ScamAwareness::alertCount = 30;

String ScamAwareness::getRandomScamAlert() {
    int index = random(alertCount);
    return getScamAlertByIndex(index);
}

String ScamAwareness::getScamAlertByIndex(int index) {
    if (index < 0 || index >= alertCount) {
        index = 0;
    }
    
    char buffer[128];
    strcpy_P(buffer, (char*)pgm_read_word(&(scamAlertsEn[index])));
    return String(buffer);
}

int ScamAwareness::getTotalAlerts() {
    return alertCount;
}
