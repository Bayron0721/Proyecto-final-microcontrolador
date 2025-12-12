#include "Graficos.h"

// Constantes de pantalla
#define ANCHO 480
#define ALTO 320

// Constantes de objetos
#define JUG_W 32
#define JUG_H 48
#define ENEMIGO_W 32
#define ENEMIGO_H 32
#define META_W 24
#define META_H 64

// Colores personalizados
#define COLOR_CIELO_CLARO  0x6D9E
#define COLOR_CIELO_OSCURO 0x3C5F
#define COLOR_PASTO        0x2DE4
#define COLOR_TIERRA       0x8C51
#define COLOR_MARIO_ROJO   0xF800
#define COLOR_MARIO_AZUL   0x001F
#define COLOR_GOOMBA       0xCA60
#define COLOR_SOMBRA       0x4208

Graficos::Graficos(TFT_eSPI* pantalla) : tft(pantalla), cameraX(0) {}

void Graficos::init() {
    tft->init();
    tft->setRotation(1);
    tft->fillScreen(TFT_BLACK);
    Serial.println("Pantalla inicializada");
}

void Graficos::dibujarFondoCompleto() {
    // Degradado de cielo optimizado (dibuja solo cada 2 líneas)
    for (int y = 0; y < 220; y += 2) {
        uint16_t color = tft->color565(
            135 - (y / 3),
            206 - (y / 2),
            235 - (y / 2)
        );
        tft->drawFastHLine(0, y, ANCHO, color);
        tft->drawFastHLine(0, y + 1, ANCHO, color);
    }
    
    // Suelo
    tft->fillRect(0, 220, ANCHO, 20, COLOR_PASTO);
    tft->fillRect(0, 240, ANCHO, 80, COLOR_TIERRA);
}

void Graficos::limpiarPantalla() {
    dibujarFondoCompleto();
    dibujarNubes();
    dibujarMontanas();
}

void Graficos::dibujarNubes() {
    int nube1X = ((millis() / 50) % (ANCHO + 200)) - 100;
    int nube2X = ((millis() / 80) % (ANCHO + 300)) - 150;
    int nube3X = ((millis() / 60) % (ANCHO + 250)) - 125;
    
    dibujarNube(nube1X, 30);
    dibujarNube(nube2X, 80);
    dibujarNube(nube3X, 130);
}

void Graficos::dibujarNube(int x, int y) {
    tft->fillCircle(x, y, 18, TFT_WHITE);
    tft->fillCircle(x + 20, y, 22, TFT_WHITE);
    tft->fillCircle(x + 40, y, 18, TFT_WHITE);
    tft->fillCircle(x + 10, y + 10, 18, TFT_WHITE);
    tft->fillCircle(x + 30, y + 10, 18, TFT_WHITE);
}

void Graficos::dibujarMontanas() {
    int offset = (cameraX / 4) % 200;
    
    tft->fillTriangle(50 - offset, 220, 150 - offset, 100, 250 - offset, 220, 0x2589);
    tft->fillTriangle(250 - offset, 220, 350 - offset, 120, 450 - offset, 220, 0x1CE7);
    tft->fillTriangle(400 - offset, 220, 500 - offset, 110, 600 - offset, 220, 0x2589);
}

void Graficos::actualizarCamara(float jugadorX) {
    cameraX = (int)jugadorX - ANCHO / 2;
    if (cameraX < 0) cameraX = 0;
    if (cameraX > 4000 - ANCHO) cameraX = 4000 - ANCHO;
}

void Graficos::dibujarJugador(float x, float y, int vidas, unsigned long now) {
    int sx = (int)x - cameraX;
    int sy = (int)y;
    
    // Sombra
    tft->fillEllipse(sx + 16, sy + JUG_H + 2, 14, 4, COLOR_SOMBRA);
    
    // Pies
    tft->fillRect(sx + 6, sy + 40, 8, 8, 0x8C51);
    tft->fillRect(sx + 18, sy + 40, 8, 8, 0x8C51);
    
    // Piernas
    tft->fillRect(sx + 8, sy + 28, 6, 12, COLOR_MARIO_AZUL);
    tft->fillRect(sx + 18, sy + 28, 6, 12, COLOR_MARIO_AZUL);
    
    // Cuerpo
    tft->fillRect(sx + 6, sy + 18, 20, 14, COLOR_MARIO_AZUL);
    tft->fillCircle(sx + 12, sy + 22, 1, TFT_YELLOW);
    tft->fillCircle(sx + 20, sy + 22, 1, TFT_YELLOW);
    
    // Brazos
    tft->fillRect(sx + 2, sy + 20, 6, 10, 0xFEC0);
    tft->fillRect(sx + 24, sy + 20, 6, 10, 0xFEC0);
    
    // Manos
    tft->fillCircle(sx + 5, sy + 30, 3, TFT_WHITE);
    tft->fillCircle(sx + 27, sy + 30, 3, TFT_WHITE);
    
    // Cabeza
    tft->fillRect(sx + 8, sy + 8, 16, 12, 0xFEC0);
    tft->fillCircle(sx + 12, sy + 8, 6, 0xFEC0);
    tft->fillCircle(sx + 20, sy + 8, 6, 0xFEC0);
    
    // Gorra
    tft->fillRect(sx + 6, sy + 4, 20, 6, COLOR_MARIO_ROJO);
    tft->fillCircle(sx + 10, sy + 4, 4, COLOR_MARIO_ROJO);
    tft->fillCircle(sx + 16, sy + 2, 5, COLOR_MARIO_ROJO);
    tft->fillCircle(sx + 22, sy + 4, 4, COLOR_MARIO_ROJO);
    
    // M en gorra
    tft->fillCircle(sx + 16, sy + 6, 2, TFT_WHITE);
    tft->drawChar(sx + 14, sy + 3, 'M', TFT_RED, TFT_WHITE, 1);
    
    // Ojos
    tft->fillCircle(sx + 12, sy + 12, 2, TFT_BLACK);
    tft->fillCircle(sx + 20, sy + 12, 2, TFT_BLACK);
    tft->fillCircle(sx + 12, sy + 12, 1, TFT_WHITE);
    tft->fillCircle(sx + 20, sy + 12, 1, TFT_WHITE);
    
    // Bigote
    tft->drawFastHLine(sx + 10, sy + 16, 4, TFT_BLACK);
    tft->drawFastHLine(sx + 18, sy + 16, 4, TFT_BLACK);
    tft->drawPixel(sx + 9, sy + 15, TFT_BLACK);
    tft->drawPixel(sx + 22, sy + 15, TFT_BLACK);
    
    tft->drawRect(sx + 8, sy + 8, 16, 12, TFT_BLACK);
}

void Graficos::dibujarEnemigo(float x, float y) {
    int sx = (int)x - cameraX;
    if (sx > -ENEMIGO_W && sx < ANCHO) {
        int sy = (int)y;
        
        tft->fillEllipse(sx + 16, sy + ENEMIGO_H + 2, 12, 3, COLOR_SOMBRA);
        tft->fillEllipse(sx + 16, sy + 20, 14, 12, COLOR_GOOMBA);
        tft->fillRect(sx + 4, sy + 18, 24, 10, COLOR_GOOMBA);
        tft->fillRect(sx + 8, sy + 28, 6, 4, 0x5280);
        tft->fillRect(sx + 18, sy + 28, 6, 4, 0x5280);
        
        tft->fillTriangle(sx + 8, sy + 10, sx + 12, sy + 12, sx + 8, sy + 14, TFT_BLACK);
        tft->fillTriangle(sx + 24, sy + 10, sx + 20, sy + 12, sx + 24, sy + 14, TFT_BLACK);
        
        tft->fillCircle(sx + 10, sy + 14, 4, TFT_WHITE);
        tft->fillCircle(sx + 22, sy + 14, 4, TFT_WHITE);
        tft->fillCircle(sx + 11, sy + 14, 2, TFT_BLACK);
        tft->fillCircle(sx + 21, sy + 14, 2, TFT_BLACK);
        tft->drawPixel(sx + 12, sy + 13, TFT_WHITE);
        tft->drawPixel(sx + 22, sy + 13, TFT_WHITE);
        
        tft->drawFastHLine(sx + 12, sy + 20, 8, TFT_BLACK);
        tft->drawPixel(sx + 11, sy + 21, TFT_BLACK);
        tft->drawPixel(sx + 20, sy + 21, TFT_BLACK);
        tft->fillRect(sx + 13, sy + 19, 2, 2, TFT_WHITE);
        tft->fillRect(sx + 17, sy + 19, 2, 2, TFT_WHITE);
        
        tft->drawCircle(sx + 16, sy + 20, 14, TFT_BLACK);
    }
}

void Graficos::dibujarPlataforma(int x, int y, int w, int h) {
    int sx = x - cameraX;
    if (sx > -w && sx < ANCHO) {
        for (int bx = 0; bx < w; bx += 32) {
            int blockW = (bx + 32 > w) ? (w - bx) : 32;
            
            tft->fillRect(sx + bx, y, blockW, h, 0xCA60);
            tft->drawFastHLine(sx + bx, y, blockW, 0xFC20);
            tft->drawFastHLine(sx + bx, y + 1, blockW, 0xFBE0);
            tft->drawFastHLine(sx + bx, y + h - 1, blockW, 0x6280);
            tft->drawFastHLine(sx + bx, y + h - 2, blockW, 0x8300);
            
            if (bx > 0) {
                tft->drawFastVLine(sx + bx, y, h, TFT_BLACK);
            }
            
            if (blockW >= 32) {
                tft->fillCircle(sx + bx + 8, y + h/2, 2, 0x8300);
                tft->fillCircle(sx + bx + 16, y + h/2, 2, 0x8300);
                tft->fillCircle(sx + bx + 24, y + h/2, 2, 0x8300);
            }
        }
        
        tft->drawRect(sx, y, w, h, TFT_BLACK);
        
        if (h >= 30) {
            for (int gx = 0; gx < w; gx += 8) {
                tft->drawFastVLine(sx + gx, y - 4, 4, COLOR_PASTO);
                tft->drawFastVLine(sx + gx + 2, y - 3, 3, COLOR_PASTO);
                tft->drawFastVLine(sx + gx + 4, y - 5, 5, COLOR_PASTO);
            }
        }
    }
}

void Graficos::dibujarMeta(int x, int y) {
    int sx = x - cameraX;
    if (sx > -META_W && sx < ANCHO) {
        for (int py = 0; py < META_H; py += 8) {
            uint16_t color = (py / 8 % 2 == 0) ? TFT_BLUE : TFT_CYAN;
            tft->fillRect(sx + 8, y + py, 8, 8, color);
        }
        
        tft->drawFastVLine(sx + 8, y, META_H, TFT_BLACK);
        tft->drawFastVLine(sx + 15, y, META_H, TFT_BLACK);
        tft->fillRect(sx + 4, y + META_H, 16, 4, 0x8C51);
        tft->drawRect(sx + 4, y + META_H, 16, 4, TFT_BLACK);
        
        uint16_t banderaColor = ((millis() / 200) % 2 == 0) ? TFT_YELLOW : TFT_ORANGE;
        tft->fillTriangle(sx, y, sx + 24, y + 10, sx, y + 20, banderaColor);
        tft->drawLine(sx + 2, y + 5, sx + 20, y + 10, TFT_RED);
        tft->drawLine(sx + 2, y + 10, sx + 20, y + 10, TFT_RED);
        tft->drawLine(sx + 2, y + 15, sx + 20, y + 10, TFT_RED);
        tft->drawLine(sx, y, sx + 24, y + 10, TFT_BLACK);
        tft->drawLine(sx + 24, y + 10, sx, y + 20, TFT_BLACK);
        tft->drawLine(sx, y, sx, y + 20, TFT_BLACK);
        
        dibujarEstrella(sx + 8, y + 10, 4, TFT_WHITE);
    }
}

void Graficos::dibujarEstrella(int x, int y, int size, uint16_t color) {
    tft->fillTriangle(x, y - size, x - 2, y + 1, x + 2, y + 1, color);
    tft->fillTriangle(x, y + size, x - 2, y - 1, x + 2, y - 1, color);
    tft->fillTriangle(x - size, y, x + 1, y - 2, x + 1, y + 2, color);
    tft->fillTriangle(x + size, y, x - 1, y - 2, x - 1, y + 2, color);
}

void Graficos::dibujarHUD(int vidas, int nivel) {
    tft->fillRect(0, 0, 200, 30, 0x0000);
    tft->drawRect(0, 0, 200, 30, TFT_WHITE);
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->setTextSize(2);
    tft->setCursor(10, 8);
    tft->print("VIDAS:");
    
    for (int i = 0; i < vidas; i++) {
        dibujarCorazon(100 + (i * 20), 10, TFT_RED);
    }
    
    tft->fillRect(ANCHO - 120, 0, 120, 30, 0x0000);
    tft->drawRect(ANCHO - 120, 0, 120, 30, TFT_WHITE);
    tft->setCursor(ANCHO - 110, 8);
    tft->printf("NIVEL %d", nivel);
}

void Graficos::dibujarCorazon(int x, int y, uint16_t color) {
    tft->fillCircle(x - 3, y, 3, color);
    tft->fillCircle(x + 3, y, 3, color);
    tft->fillTriangle(x - 6, y, x, y + 8, x + 6, y, color);
}

void Graficos::dibujarPantallaInicio(bool bleConectado) {
    dibujarFondoCompleto();
    dibujarNubes();
    
    tft->setTextColor(TFT_BLACK);
    tft->setTextSize(6);
    tft->setCursor(52, 82);
    tft->println("MARIO");
    tft->setCursor(42, 142);
    tft->println("RUNNER");
    
    tft->setTextColor(TFT_YELLOW);
    tft->setCursor(50, 80);
    tft->println("MARIO");
    tft->setCursor(40, 140);
    tft->println("RUNNER");
    
    if ((millis() / 500) % 2 == 0) {
        tft->setTextSize(2);
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(80, 220);
        tft->println("Presiona para jugar");
    }
    
    int bleX = ANCHO - 150;
    int bleY = ALTO - 30;
    
    if (bleConectado) {
        tft->fillCircle(bleX, bleY, 8, TFT_GREEN);
        tft->setTextColor(TFT_GREEN);
        tft->setCursor(bleX + 15, bleY - 7);
        tft->println("BLE OK");
    } else {
        tft->fillCircle(bleX, bleY, 8, TFT_RED);
        tft->setTextColor(TFT_RED);
        tft->setCursor(bleX + 15, bleY - 7);
        tft->println("Sin BLE");
    }
}

void Graficos::dibujarGameOver() {
    tft->fillRoundRect(80, 100, 320, 120, 10, TFT_BLACK);
    tft->drawRoundRect(80, 100, 320, 120, 10, TFT_RED);
    tft->drawRoundRect(82, 102, 316, 116, 10, TFT_RED);
    
    tft->setTextColor(TFT_RED, TFT_BLACK);
    tft->setTextSize(5);
    tft->setCursor(95, 130);
    tft->println("GAME OVER");
    
    tft->setTextSize(2);
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->setCursor(120, 180);
    tft->println("Presiona SALTO");
}

void Graficos::dibujarGanaste() {
    tft->fillRoundRect(80, 100, 320, 120, 10, TFT_DARKGREEN);
    tft->drawRoundRect(80, 100, 320, 120, 10, TFT_YELLOW);
    tft->drawRoundRect(82, 102, 316, 116, 10, TFT_YELLOW);
    
    dibujarEstrella(100, 120, 6, TFT_YELLOW);
    dibujarEstrella(380, 120, 6, TFT_YELLOW);
    dibujarEstrella(100, 200, 6, TFT_YELLOW);
    dibujarEstrella(380, 200, 6, TFT_YELLOW);
    
    tft->setTextColor(TFT_YELLOW, TFT_DARKGREEN);
    tft->setTextSize(5);
    tft->setCursor(110, 130);
    tft->println("GANASTE!");
    
    tft->setTextSize(2);
    tft->setTextColor(TFT_WHITE, TFT_DARKGREEN);
    tft->setCursor(140, 180);
    tft->println("FELICIDADES!");
}
