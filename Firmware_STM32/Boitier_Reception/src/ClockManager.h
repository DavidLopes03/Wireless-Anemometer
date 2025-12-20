/*******************************************************
 * Fichier : ClockManager.h
 * Description : Déclaration de la classe ClockManager
 * pour gérer l’horloge RTC sur STM32.
 * 
 * Auteur : Lopes David
 *******************************************************/

#ifndef CLOCK_MANAGER_H
#define CLOCK_MANAGER_H

#include <Arduino.h>
#include <STM32RTC.h>

class ClockManager {
public:
    static void begin();

    // Accesseurs (lecture)
    static uint8_t getHour();
    static uint8_t getMinute();
    static uint8_t getSecond();
    static uint8_t getDay();
    static uint8_t getMonth();
    static uint8_t getYear();

    // Mutateur (écriture)
    static void setTimeDate(uint8_t h, uint8_t m, uint8_t s, uint8_t d, uint8_t mo, uint8_t y);

    static STM32RTC& rtc;  // Accès RTC global si nécessaire
};

#endif
