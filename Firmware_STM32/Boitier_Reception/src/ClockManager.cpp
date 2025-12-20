/*******************************************************
 * Fichier : ClockManager.cpp
 * Description : Gère l'initialisation et la lecture/écriture
 * de l’horloge temps réel RTC intégrée au STM32.
 * 
 * Auteur : Lopes David
 *******************************************************/

#include "ClockManager.h"

STM32RTC& ClockManager::rtc = STM32RTC::getInstance();

void ClockManager::begin() {
    rtc.setClockSource(STM32RTC::LSE_CLOCK);  // Utilisation de l'oscillateur LSE si dispo
    rtc.begin();

    // Initialisation de l'heure si jamais non configurée
    if (rtc.getHours() == 0 && rtc.getMinutes() == 0 && rtc.getSeconds() == 0) {
        rtc.setTime(12, 0, 0);          // Valeur par défaut : 12:00:00
        rtc.setDate(29, 5, 25);         // Valeur par défaut : 29/05/2025
    }
}

// === Fonctions de lecture ===
uint8_t ClockManager::getHour()   { return rtc.getHours(); }
uint8_t ClockManager::getMinute() { return rtc.getMinutes(); }
uint8_t ClockManager::getSecond() { return rtc.getSeconds(); }
uint8_t ClockManager::getDay()    { return rtc.getDay(); }
uint8_t ClockManager::getMonth()  { return rtc.getMonth(); }
uint8_t ClockManager::getYear()   { return rtc.getYear(); }

// === Mise à jour complète date + heure ===
void ClockManager::setTimeDate(uint8_t h, uint8_t m, uint8_t s, uint8_t d, uint8_t mo, uint8_t y) {
    rtc.setTime(h, m, s);
    rtc.setDate(d, mo, y);
}
