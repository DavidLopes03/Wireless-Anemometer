/************************************************************
 * Fichier : TestController.cpp
 * Description : Gère le lancement et l’arrêt des tests en 
 * fonction d’un bouton poussoir. Un appui court démarre 
 * un test, un appui long (>2s) l’arrête. Une LED signale 
 * l’état du test. Le mode autonome/connecté est aussi lu ici.
 * 
 * Auteur : Lopes David
 ************************************************************/

#include "TestController.h"

void TestController::begin() {
    pinMode(testButtonPin, INPUT);         // Bouton sans pullup car externe
    pinMode(modeSwitchPin, INPUT);         // Sélecteur physique
    pinMode(testLedPin, OUTPUT);           // LED indicatrice de test
}

void TestController::update() {
    unsigned long now = millis();
    bool currentState = digitalRead(testButtonPin);

    // Détection front descendant : LOW → HIGH
    if (previousButtonState == HIGH && currentState == LOW) {
        // Si test en cours → rien (arrêt = appui long)
        // Si pas de test, pas en cooldown → démarrage
        if (!testRunning && now > testCooldownUntil) {
            startTest();
        }
    }

    // Gestion appui long pour arrêt
    if (testRunning) {
        if (currentState == LOW) {
            if (!buttonHeld) {
                buttonHeld = true;
                buttonPressedTime = now;
            } else if (now - buttonPressedTime >= 2000) {
                stopTest();
            }
        } else {
            buttonHeld = false;
        }
    }

    previousButtonState = currentState;
}

void TestController::startTest() {
    testRunning = true;
    digitalWrite(testLedPin, HIGH);
    testCooldownUntil = millis() + 1000;  // Anti double-start
    Serial.println("Test DEMARRE");
}

void TestController::stopTest() {
    testRunning = false;
    buttonHeld = false;
    digitalWrite(testLedPin, LOW);
    testCooldownUntil = millis() + 1000;
    Serial.println("Test ARRETE");
}

bool TestController::isRunning() const {
    return testRunning;
}

bool TestController::isAutonomousMode() const {
    return digitalRead(modeSwitchPin) == HIGH;
}
