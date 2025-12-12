#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <TFT_eSPI.h>

class Graficos {
private:
    TFT_eSPI* tft;
    int cameraX;
    
    // Métodos privados para dibujo
    void dibujarFondoCompleto();
    void dibujarNubes();
    void dibujarNube(int x, int y);
    void dibujarMontanas();
    void dibujarEstrella(int x, int y, int size, uint16_t color);
    void dibujarCorazon(int x, int y, uint16_t color);

public:
    Graficos(TFT_eSPI* pantalla);
    void init();
    void limpiarPantalla();
    void actualizarCamara(float jugadorX);
    
    // Dibujar objetos
    void dibujarJugador(float x, float y, int vidas, unsigned long now);
    void dibujarEnemigo(float x, float y);
    void dibujarPlataforma(int x, int y, int w, int h);
    void dibujarMeta(int x, int y);
    
    // Pantallas
    void dibujarHUD(int vidas, int nivel);
    void dibujarPantallaInicio(bool bleConectado);
    void dibujarGameOver();
    void dibujarGanaste();
};

#endif


