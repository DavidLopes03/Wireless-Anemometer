/*******************************************************
 * Fichier : main.cpp
 * Description : Programme principal pour système de test 
 * anémométrique utilisant une Nucleo F411RE. 
 * Gère l’affichage, les tests autonomes ou connectés,
 * l'enregistrement sur carte SD, la lecture via XBee,
 * et la conversion analogique via DAC.
 * 
 * Auteur : Lopes David
 *******************************************************/

#include <Arduino.h>
#include "XBeeAPI.h"
#include "sd_logger.h"
#include "ClockManager.h"
#include "TestController.h"
#include "MenuDisplay.h"
#include <Adafruit_DACX578.h>

// === État global du système ===
enum class State {
    Idle,
    AutonomeTest,
    ConnectedTest
};

// === Objets globaux ===
HardwareSerial xbeeSerial(PA10, PA9);  // UART pour XBee
XBeeAPI xbee(xbeeSerial);
ClockManager clockManager;
TestController testController;
MenuDisplay menuDisplay;
Adafruit_DACX578 dac(12); // DAC 12 bits (MCP4728 ou DACX578)

// === Variables système ===
State currentState = State::Idle;
float valeurs[8] = {-1};

void setup() {
    Serial.begin(9600);
    while (!Serial);
    Serial.println(">>> Test Serial OK");

    xbeeSerial.begin(9600);
    dac.begin(0x48);

    bool sdOK = SDLogger_init();
    clockManager.begin();
    testController.begin();

    pinMode(ENCODER_BUTTON_PIN, INPUT_PULLUP);
    menuDisplay.begin(sdOK);

    Serial.println("Système prêt.");
    menuDisplay.showStatus(false, sdOK, testController.isAutonomousMode());

    dac.writeAndUpdateChannelValue(0, 1000);  // Valeur de base
}

void loop() {
    testController.update();
    menuDisplay.update();

    // === Entrée dans le menu de réglage de l’horloge ===
    static bool lastButton = HIGH;
    bool currentButton = digitalRead(ENCODER_BUTTON_PIN);
    if (!menuDisplay.isInTimeSettingMode()) {
        if (lastButton == HIGH && currentButton == LOW) {
            delay(300); // Anti-rebond
            menuDisplay.enterTimeSettingMode();
        }
    }
    lastButton = currentButton;

    // === Vérification de l’état de la carte SD ===
    static bool lastSdOk = true;
    bool currentSdOk = SDLogger_checkCard();
    if (!menuDisplay.isInTimeSettingMode() && currentSdOk != lastSdOk) {
        Serial.println(currentSdOk ? "Carte SD remise" : "Carte SD retirée");
        menuDisplay.showStatus(currentState != State::Idle, currentSdOk, testController.isAutonomousMode());
        lastSdOk = currentSdOk;
    }

    // === Vérification du changement de mode autonome/fil ===
    static bool lastMode = testController.isAutonomousMode();
    bool currentMode = testController.isAutonomousMode();
    if (!menuDisplay.isInTimeSettingMode() && currentMode != lastMode) {
        Serial.println(currentMode ? "Mode: Autonome" : "Mode: Câble");
        menuDisplay.showStatus(currentState != State::Idle, currentSdOk, currentMode);
        lastMode = currentMode;
    }

    // === Gestion des états ===
    switch (currentState) {
        case State::Idle:
            if (testController.isRunning()) {
                if (testController.isAutonomousMode()) {
                    bool sdOK = SDLogger_init();
                    currentSdOk = SDLogger_checkCard();

                    if (!sdOK || !currentSdOk) {
                        Serial.println("Erreur : carte SD absente ou illisible");
                        menuDisplay.showStatus(false, false, true);
                        lastSdOk = false;
                        break;
                    }

                    char filename[32];
                    sprintf(filename, "test_%04d_%02d_%02d_%02d_%02d.csv",
                            2000 + ClockManager::rtc.getYear(),
                            ClockManager::rtc.getMonth(),
                            ClockManager::rtc.getDay(),
                            ClockManager::rtc.getHours(),
                            ClockManager::rtc.getMinutes());

                    if (!SDLogger_startSession(filename, 8)) {
                        Serial.println("Erreur : ouverture fichier log");
                        menuDisplay.showStatus(false, false, true);
                        lastSdOk = false;
                    } else {
                        menuDisplay.showStatus(true, true, true);
                        currentState = State::AutonomeTest;
                        lastSdOk = true;
                    }

                } else {
                    menuDisplay.showStatus(true, currentSdOk, false);
                    currentState = State::ConnectedTest;
                }
            }
            break;

        case State::AutonomeTest:
            if (xbee.readFrame()) {
                uint8_t id = xbee.getSensorID();
                float freq = xbee.getSpeed();
                if (id < 8) valeurs[id] = freq;

                SDLogger_log(ClockManager::rtc, valeurs, 8);
            }

            if (!testController.isRunning()) {
                SDLogger_endSession();
                menuDisplay.showStatus(false, SDLogger_checkCard(), true);
                currentState = State::Idle;
            }
            break;

        case State::ConnectedTest:
            if (xbee.readFrame()) {
                Serial.print(xbee.getSensorID());
                Serial.print(" ");
                Serial.println(xbee.getSpeed(), 2);

                float vitesse = xbee.getSpeed(); // m/s
                float dacvitesse = vitesse * (4095.0 / 80.0); // conversion m/s → DAC
                char ID = xbee.getSensorID();
                dac.writeAndUpdateChannelValue((ID-1), (uint16_t)(dacvitesse));
            }

            if (!testController.isRunning()) {
                menuDisplay.showStatus(false, SDLogger_checkCard(), false);
                currentState = State::Idle;
            }
            break;
    }

    delay(10);
}
