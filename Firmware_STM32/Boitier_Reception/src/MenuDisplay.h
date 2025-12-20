/************************************************************
 * Fichier : MenuDisplay.h
 * Description : Déclaration de la classe MenuDisplay,
 * gérant l’écran OLED et le menu de réglage de l’horloge.
 * 
 * Auteur : Lopes David
 ************************************************************/

#ifndef MENU_DISPLAY_H
#define MENU_DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

// Dimensions écran OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Pins encodeur
#define ENCODER_PIN_A D6
#define ENCODER_PIN_B D5
#define ENCODER_BUTTON_PIN D7

// Enumération pour les champs réglables
enum TimeField {
    HOUR, MINUTE, SECOND,
    DAY, MONTH, YEAR,
    DONE
};

class MenuDisplay {
public:
    void begin(bool sdOk);
    void update();

    void showStatus(bool testEnCours, bool sdOK, bool modeSD);

    void enterTimeSettingMode();
    bool isInTimeSettingMode() const;

private:
    void showTimeSetting();
    void adjustTimeField(int delta);
    void nextTimeField();

    bool inTimeSetting = false;

    int tempHour = 12, tempMinute = 0, tempSecond = 0;
    int tempDay = 1, tempMonth = 1, tempYear = 24;
    TimeField currentField = HOUR;

    Adafruit_SSD1306 display = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
};

#endif
