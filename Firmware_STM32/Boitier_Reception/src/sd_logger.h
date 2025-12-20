/************************************************************
 * Fichier : sd_logger.h
 * Description : Déclaration des fonctions de gestion de la
 * carte SD et du fichier CSV de log.
 * 
 * Auteur : Lopes David
 ************************************************************/

#ifndef SD_LOGGER_H
#define SD_LOGGER_H

#include <Arduino.h>
#include <SdFat.h>
#include <STM32RTC.h>

// Initialise la carte SD (retourne true si OK)
bool SDLogger_init();

// Démarre une nouvelle session de log avec le fichier donné
bool SDLogger_startSession(const char *filename, uint8_t capteurCount);

// Enregistre une ligne de mesures dans le fichier CSV
void SDLogger_log(STM32RTC &rtc, const float *values, uint8_t count);

// Ferme proprement le fichier
void SDLogger_endSession();

// Vérifie si la carte SD est toujours présente et fonctionnelle
bool SDLogger_checkCard();

#endif
