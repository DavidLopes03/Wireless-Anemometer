/************************************************************
 * Fichier : MenuDisplay.cpp
 * Description : Gère l’affichage sur écran OLED ainsi que
 * l’interface de réglage de l’heure à l’aide d’un encodeur.
 * 
 * Auteur : Lopes David
 ************************************************************/

#include "MenuDisplay.h"
#include <Wire.h>
#include "ClockManager.h"
#include "sd_logger.h"

// --- Variables globales liées à l’encodeur ---
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
volatile int8_t encoderDelta = 0;

// --- Interruption pour détecter les changements de l’encodeur ---
//volatile int8_t encoderDelta = 0;

// Nouvelle version robuste du handleEncoder()

void handleEncoder() {
    static uint8_t lastA = HIGH;
    static unsigned long lastInterruptTime = 0;
    const unsigned long debounceDelay = 100; // en millisecondes

    unsigned long currentTime = millis();
    uint8_t currentA = digitalRead(ENCODER_PIN_A);

    // Front descendant sur A
    if (lastA == HIGH && currentA == LOW) {
        if (currentTime - lastInterruptTime > debounceDelay) {
            if (digitalRead(ENCODER_PIN_B) == HIGH) {
                encoderDelta++;
            } else {
                encoderDelta--;
            }
            lastInterruptTime = currentTime;
        }
    }

    lastA = currentA;
}





void MenuDisplay::begin(bool sdOK) {
    pinMode(ENCODER_PIN_A, INPUT);
    pinMode(ENCODER_PIN_B, INPUT);
    pinMode(ENCODER_BUTTON_PIN, INPUT);

    attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A), handleEncoder, CHANGE);

    //attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_B), handleEncoder, CHANGE);


    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(0, 0);

    showStatus(false, sdOK, false);
}

void MenuDisplay::showStatus(bool testEnCours, bool sdOK, bool modeSD) {
    display.clearDisplay();
    display.setCursor(0, 0);

    display.println(testEnCours ? "TEST" : "En attente");
    display.println("Mode:");
    display.println(modeSD ? "Autonome" : "Cable");
    display.println(sdOK ? "SD OK" : "SD ABSENTE");

    display.display();
}

void MenuDisplay::update() {
    if (!inTimeSetting) return;

    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate < 100) return;
    lastUpdate = millis();

    int delta = encoderDelta;
    encoderDelta = 0;

    if (delta != 0) {
        adjustTimeField(delta);
        showTimeSetting();
    }

    bool pressed = digitalRead(ENCODER_BUTTON_PIN) == LOW;
    static bool lastPressed = false;

    // ➜ Détection front descendant
    if (pressed && !lastPressed) {
        if (currentField == DONE) {
            // Validation du réglage → mise à jour de l'heure
            ClockManager::setTimeDate(tempHour, tempMinute, tempSecond,
                                      tempDay, tempMonth, tempYear);
            inTimeSetting = false;

            // Affichage retour menu principal
            showStatus(false, SDLogger_checkCard(), false);
        } else {
            nextTimeField();
        }
    }

    lastPressed = pressed;
}

void MenuDisplay::enterTimeSettingMode() {
    inTimeSetting = true;
    currentField = HOUR;

    tempHour   = ClockManager::getHour();
    tempMinute = ClockManager::getMinute();
    tempSecond = ClockManager::getSecond();
    tempDay    = ClockManager::getDay();
    tempMonth  = ClockManager::getMonth();
    tempYear   = ClockManager::getYear();

    showTimeSetting();
}

bool MenuDisplay::isInTimeSettingMode() const {
    return inTimeSetting;
}

void MenuDisplay::adjustTimeField(int delta) {
    switch (currentField) {
        case HOUR:   tempHour   = (tempHour   + delta + 24) % 24; break;
        case MINUTE: tempMinute = (tempMinute + delta + 60) % 60; break;
        case SECOND: tempSecond = (tempSecond + delta + 60) % 60; break;
        case DAY:    tempDay    = constrain(tempDay + delta, 1, 31); break;
        case MONTH:  tempMonth  = constrain(tempMonth + delta, 1, 12); break;
        case YEAR:   tempYear   = constrain(tempYear + delta, 0, 99); break;
        default: break;
    }
}

void MenuDisplay::nextTimeField() {
    if (currentField == DONE) {
        ClockManager::setTimeDate(tempHour, tempMinute, tempSecond, tempDay, tempMonth, tempYear);
        inTimeSetting = false;
        return;
    }

    currentField = static_cast<TimeField>(currentField + 1);
    showTimeSetting();
}

void MenuDisplay::showTimeSetting() {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Regler:");

    char buf[22];
    sprintf(buf, "%02d:%02d:%02d", tempHour, tempMinute, tempSecond);
    display.println(buf);
    sprintf(buf, "%02d/%02d/20%02d", tempDay, tempMonth, tempYear);
    display.println(buf);

    display.print(">> ");
    switch (currentField) {
        case HOUR: display.println("Heure"); break;
        case MINUTE: display.println("Minute"); break;
        case SECOND: display.println("Seconde"); break;
        case DAY: display.println("Jour"); break;
        case MONTH: display.println("Mois"); break;
        case YEAR: display.println("Annee"); break;
        case DONE: display.println("Valider"); break;
    }

    display.display();
}
