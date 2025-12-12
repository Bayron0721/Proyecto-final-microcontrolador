#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Graficos.h"
#include "LogicaJuego.h"
#include "EntradaDatos.h"
#include "Sonidos.h"

TFT_eSPI tft = TFT_eSPI();
Graficos graficos(&tft);
EntradaDatos entrada;
Sonidos sonidos(25);
LogicaJuego juego(&graficos, &entrada, &sonidos);

void setup() {
    Serial.begin(115200);
    
    graficos.init();
    entrada.init();
    sonidos.init();
    juego.init();
    
    Serial.println("Juego iniciado!");
}

void loop() {
    juego.actualizar();
    juego.renderizar();
}
