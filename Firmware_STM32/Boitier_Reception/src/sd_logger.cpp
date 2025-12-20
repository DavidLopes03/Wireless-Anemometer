/************************************************************
 * Fichier : sd_logger.cpp
 * Description : Gestion de l’enregistrement des données sur
 * carte SD (initialisation, création de fichier, log CSV).
 * Utilise la librairie SdFat.
 * 
 * Auteur : Lopes David
 ************************************************************/

#include "sd_logger.h"

SdFat sd;
File file;

bool SDLogger_init() {
    // Initialisation carte SD (SPI @ 25 MHz)
    return sd.begin(10, SD_SCK_MHZ(25));  // CS sur D10
}

bool SDLogger_startSession(const char *filename, uint8_t capteurCount) {
    file = sd.open(filename, O_CREAT | O_WRITE | O_TRUNC);
    if (!file) return false;

    // En-tête CSV
    file.print("Date,Heure");
    for (uint8_t i = 1; i <= capteurCount; i++) {
        file.print(",Capteur_");
        file.print(i);
    }
    file.println();
    file.flush();
    return true;
}

void SDLogger_log(STM32RTC &rtc, const float *values, uint8_t count) {
    // Formatage de la date et heure
    char timeStr[32];
    sprintf(timeStr, "%04d-%02d-%02d,%02d:%02d:%02d",
            2000 + rtc.getYear(), rtc.getMonth(), rtc.getDay(),
            rtc.getHours(), rtc.getMinutes(), rtc.getSeconds());

    // Écriture ligne CSV
    file.print(timeStr);
    for (uint8_t i = 0; i < count; i++) {
        file.print(",");
        if (values[i] >= 0) {
            file.print(values[i], 2);  // 2 décimales
        } else {
            file.print("NA");
        }
    }
    file.println();
    file.flush();  // Sécurité en cas de reset
}

void SDLogger_endSession() {
    if (file) {
        file.close();
    }
}

bool SDLogger_checkCard() {
    static uint32_t lastCheck = 0;

    // Fréquence de vérification limitée à 1 Hz
    if (millis() - lastCheck < 1000) return sd.card();
    lastCheck = millis();

    // Vérifie que la carte est toujours présente
    if (!sd.card() || sd.card()->type() == 0) {
        // Tentative de reconnexion
        if (sd.begin(10, SD_SCK_MHZ(25))) {
            Serial.println("Carte SD réinitialisée !");
            return true;
        } else {
            return false;
        }
    }

    return true;
}
