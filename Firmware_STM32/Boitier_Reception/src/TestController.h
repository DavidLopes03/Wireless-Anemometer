#ifndef TEST_CONTROLLER_H
#define TEST_CONTROLLER_H

#include <Arduino.h>

class TestController {
public:
    void begin();            // Initialisation des pins
    void update();           // À appeler dans loop()
    void startTest();        // Lancement manuel possible
    void stopTest();         // Arrêt manuel possible

    bool isRunning() const;          // Renvoie si test en cours
    bool isAutonomousMode() const;   // Renvoie le mode sélectionné

private:
    const uint8_t testButtonPin = D3;  // Bouton test
    const uint8_t testLedPin = D4;     // LED test
    const uint8_t modeSwitchPin = D9;  // Sélecteur de mode

    bool testRunning = false;
    bool buttonHeld = false;
    bool previousButtonState = false;

    unsigned long buttonPressedTime = 0;
    unsigned long testCooldownUntil = 0;
};

#endif
