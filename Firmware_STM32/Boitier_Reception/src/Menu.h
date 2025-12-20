/*******************************************************
 * Fichier : Menu.h
 * Description : Permet
 * de gérer l’interface utilisateur physique pour le choix
 * du mode de test et le démarrage.
 * 
 * Auteur : Lopes David
 *******************************************************/

#ifndef MENU_H
#define MENU_H

#include <Arduino.h>

class Menu {
public:
    void begin();                    // Initialise les broches
    void update();                   // Met à jour l’état du bouton test
    bool startAutonomousTest();      // Lance un test en mode autonome si conditions remplies
    bool startConnectedTest();       // Lance un test en mode connecté si conditions remplies
    bool isAutonomousMode() const;   // Retourne le mode sélectionné (true = autonome)

private:
    const uint8_t modeSwitchPin = D9;  // Interrupteur de mode
    const uint8_t testButtonPin = D3;  // Bouton test

    bool previousButtonState = HIGH;
    bool testRequested = false;
    unsigned long cooldownUntil = 0;   // Anti-rebond logiciel étendu
};

#endif
