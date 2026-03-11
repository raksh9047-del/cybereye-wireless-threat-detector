#ifndef CYBER_TIPS_H
#define CYBER_TIPS_H

#include <Arduino.h>

class CyberTips {
public:
    String getRandomTip();
    String getTipByIndex(int index);
    int getTotalTips();

private:
    static const char* tipsEn[];
    static const char* tipsHi[];
    static const int tipCount;
};

#endif // CYBER_TIPS_H
