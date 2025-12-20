/*******************************************************
 * Fichier : Menu.cpp
 * Description : Gère l'interface utilisateur physique pour
 * sélectionner un mode de test (autonome ou connecté)
 * et déclencher le début du test via un bouton.
 * 
 * Auteur : Lopes David
 *******************************************************/

#include "Menu.h"
//Initialise les broches d'entrée du sélecteur de mode et du bouton de test
void Menu::begin() {
    pinMode(modeSwitchPin, INPUT);  // Sélecteur de mode
    pinMode(testButtonPin, INPUT);
}
//Surveille l'état du bouton de test. En cas de front descendant (appui), 
//active une requête de démarrage de test, sauf si un délai de cooldown est actif
void Menu::update() {
    if (millis() < cooldownUntil) {
        testRequested = false;
        return;
    }

    bool currentButtonState = digitalRead(testButtonPin);

    // Détection front descendant : HIGH (repos) → LOW (appui)
    if (previousButtonState == HIGH && currentButtonState == LOW) {
        testRequested = true;
    }

    previousButtonState = currentButtonState;
}



bool Menu::startAutonomousTest() {
    if (testRequested && digitalRead(modeSwitchPin) == HIGH) {
        Serial.println("Mode autonome activé");
        testRequested = false;
        cooldownUntil = millis() + 1500;  // Empêche double appui immédiat
        return true;
    }
    return false;
}

bool Menu::startConnectedTest() {
    if (testRequested && digitalRead(modeSwitchPin) == LOW) {
        Serial.println("Mode connecté (câble) activé");
        testRequested = false;
        cooldownUntil = millis() + 1500;
        return true;
    }
    return false;
}

bool Menu::isAutonomousMode() const {
    return digitalRead(modeSwitchPin) == HIGH;
}
