#ifndef SONIDOS_H
#define SONIDOS_H

#include <Arduino.h>

class Sonidos {
private:
    int pin;

public:
    Sonidos(int pinBuzzer = 25);
    void init();
    void sonarSalto();
    void sonarGolpe();
    void sonarVictoria();
    void sonarGameOver();
};

#endif
