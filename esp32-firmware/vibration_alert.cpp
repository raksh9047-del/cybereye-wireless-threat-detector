#include "vibration_alert.h"
#include "config.h"

void VibrationAlert::init() {
    motorPin = VIBRATION_PIN;
    pinMode(motorPin, OUTPUT);
    digitalWrite(motorPin, LOW);
    Serial.println("Vibration Alert initialized");
}

void VibrationAlert::shortBuzz() {
    buzz(200);
}

void VibrationAlert::doubleBuzz() {
    int durations[] = {200, 100, 200};
    pattern(durations, 3);
}

void VibrationAlert::longBuzz() {
    buzz(1000);
}

void VibrationAlert::sosBuzz() {
    // SOS Morse code: ... --- ...
    int durations[] = {100, 100, 100, 100, 100, 300, 300, 100, 300, 100, 300, 100, 100, 100, 100};
    pattern(durations, 15);
}

void VibrationAlert::threatBuzz(String riskLevel) {
    riskLevel.toLowerCase();
    
    if (riskLevel == "critical") {
        longBuzz();
    } else if (riskLevel == "high") {
        int durations[] = {200, 100, 200, 100, 200};
        pattern(durations, 5);
    } else if (riskLevel == "medium") {
        doubleBuzz();
    } else if (riskLevel == "warning") {
        int durations[] = {200, 100, 200, 100, 200};
        pattern(durations, 5);
    } else {
        shortBuzz();
    }
}

void VibrationAlert::stop() {
    digitalWrite(motorPin, LOW);
}

void VibrationAlert::buzz(int duration) {
    digitalWrite(motorPin, HIGH);
    delay(duration);
    digitalWrite(motorPin, LOW);
}

void VibrationAlert::pattern(int* durations, int count) {
    for (int i = 0; i < count; i++) {
        if (i % 2 == 0) {
            digitalWrite(motorPin, HIGH);
        } else {
            digitalWrite(motorPin, LOW);
        }
        delay(durations[i]);
    }
    digitalWrite(motorPin, LOW);
}
