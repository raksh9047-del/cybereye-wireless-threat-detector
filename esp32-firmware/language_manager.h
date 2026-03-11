#ifndef LANGUAGE_MANAGER_H
#define LANGUAGE_MANAGER_H

#include <Arduino.h>
#include <map>
#include <Preferences.h>

class LanguageManager {
public:
    void init();
    void setLanguage(String lang);
    String getLanguage();
    String getText(String key);
    void savePreference();
    void loadPreference();

private:
    String currentLang;
    std::map<String, String> englishTexts;
    std::map<String, String> hindiTexts;
    void loadTexts();
    Preferences prefs;
};

#endif // LANGUAGE_MANAGER_H
