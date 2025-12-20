/************************************************************
 * Fichier : XBeeAPI.h
 * Description : Interface de lecture des trames XBee.
 * Fournit l’ID du capteur et la vitesse en m/s.
 * 
 * Auteur : Lopes David
 ************************************************************/

#ifndef XBEE_API_H
#define XBEE_API_H

#include <Arduino.h>
#include <HardwareSerial.h>

class XBeeAPI {
public:
    XBeeAPI(HardwareSerial& serial, uint16_t frameSize = 64);
    bool readFrame();          // Lit une trame complète et l’analyse
    uint8_t getSensorID() const;
    float getSpeed() const;    // Renvoie la vitesse convertie (en m/s)

private:
    HardwareSerial& serial;
    uint8_t* frameBuffer;
    uint16_t maxFrameSize;
    uint8_t sensorID;
    float frequency;           // Fréquence brute en Hz
};

#endif
