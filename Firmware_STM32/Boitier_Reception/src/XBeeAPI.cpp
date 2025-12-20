/************************************************************
 * Fichier : XBeeAPI.cpp
 * Description : Gère la réception et le décodage des trames 
 * Zigbee envoyées par les capteurs via le module XBee.
 * Récupère l’ID du capteur et la fréquence mesurée, puis 
 * la convertit en vitesse (m/s).
 * 
 * Auteur : Lopes David
 ************************************************************/

#include "XBeeAPI.h"

XBeeAPI::XBeeAPI(HardwareSerial& serial, uint16_t frameSize)
    : serial(serial), maxFrameSize(frameSize), sensorID(0), frequency(0.0f) {
    frameBuffer = new uint8_t[maxFrameSize];
}

bool XBeeAPI::readFrame() {
    // Attente du début de trame (0x7E)
    if (serial.available() && serial.read() == 0x7E) {
        while (serial.available() < 2); // Longueur
        uint8_t lenMSB = serial.read();
        uint8_t lenLSB = serial.read();
        uint16_t length = (lenMSB << 8) | lenLSB;

        if (length > maxFrameSize - 4) return false;

        while (serial.available() < length); // Attente fin de trame
        for (uint16_t i = 0; i < length; i++) {
            frameBuffer[i] = serial.read();
        }

        // Analyse uniquement trame type 0x90 (RX Packet)
        if (frameBuffer[0] == 0x90) {
            uint8_t* payload = &frameBuffer[12];  // Données utiles après l’adresse source
            sensorID = payload[0];
            uint16_t freqX100 = (payload[1] << 8) | payload[2];
            frequency = (freqX100 / 100.0f);
            return true;
        }
    }

    return false;
}

uint8_t XBeeAPI::getSensorID() const {
    return sensorID;
}

float XBeeAPI::getSpeed() const {
    // Conversion fréquence en vitesse (m/s) — calibration spécifique
    return (frequency / 1050.0f) * 80.0f;
}
