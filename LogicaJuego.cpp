#include "LogicaJuego.h"
#include <cmath>

LogicaJuego::LogicaJuego(Graficos* gfx, EntradaDatos* input, Sonidos* snd)
    : estado(INICIO), nivel(1), jugX(100), jugY(200), velY(0), vidas(3),
      enSuelo(false), lastHitTime(0), numEnemigos(0), numPlataformas(0),
      graficos(gfx), entrada(input), sonidos(snd), lastFrame(0) {}

void LogicaJuego::init() {
    crearNivel();
}

void LogicaJuego::crearNivel() {
    // Reiniciar jugador
    jugX = 100;
    jugY = 200;
    velY = 0;
    enSuelo = false;
    
    // Crear plataformas
    numPlataformas = 0;
    plataformas[numPlataformas++] = {0, 280, WORLD_LENGTH, 40};
    plataformas[numPlataformas++] = {200, 160, 150, 22};
    plataformas[numPlataformas++] = {480, 100, 140, 22};
    plataformas[numPlataformas++] = {760, 160, 160, 22};
    plataformas[numPlataformas++] = {1100, 120, 180, 22};
    plataformas[numPlataformas++] = {1500, 140, 220, 22};
    plataformas[numPlataformas++] = {1900, 100, 160, 22};
    plataformas[numPlataformas++] = {2300, 160, 200, 22};
    plataformas[numPlataformas++] = {2700, 120, 180, 22};
    plataformas[numPlataformas++] = {3100, 160, 220, 22};
    plataformas[numPlataformas++] = {3500, 120, 300, 22};
    
    // Crear enemigos
    numEnemigos = 0;
    enemigos[numEnemigos].x = 500;
    enemigos[numEnemigos].y = 248;
    enemigos[numEnemigos].vel = ENEMIGO_VEL;
    enemigos[numEnemigos].minX = 380;
    enemigos[numEnemigos].maxX = 620;
    numEnemigos++;
    
    enemigos[numEnemigos].x = 1600;
    enemigos[numEnemigos].y = 248;
    enemigos[numEnemigos].vel = ENEMIGO_VEL;
    enemigos[numEnemigos].minX = 1480;
    enemigos[numEnemigos].maxX = 1720;
    numEnemigos++;
    
    enemigos[numEnemigos].x = 2800;
    enemigos[numEnemigos].y = 248;
    enemigos[numEnemigos].vel = ENEMIGO_VEL;
    enemigos[numEnemigos].minX = 2680;
    enemigos[numEnemigos].maxX = 2920;
    numEnemigos++;
    
    // Meta
    metaX = WORLD_LENGTH - 80;
    metaY = 120;
}

void LogicaJuego::actualizar() {
    unsigned long now = millis();
    
    if (now - lastFrame < 8) return;
    lastFrame = now;
    
    entrada->actualizarTimeouts(now);
    
    switch (estado) {
        case INICIO:
            procesarEstadoInicio();
            break;
        case JUGANDO:
            procesarEstadoJugando();
            break;
        case GAME_OVER:
        case GANASTE:
            if (entrada->isJumpPressed()) {
                estado = INICIO;
                vidas = 3;
            }
            break;
    }
}

void LogicaJuego::procesarEstadoInicio() {
    if (entrada->isLeftPressed() || entrada->isRightPressed() || entrada->isJumpPressed()) {
        estado = JUGANDO;
        reiniciarJuego();
    }
}

void LogicaJuego::procesarEstadoJugando() {
    unsigned long now = millis();
    
    if (vidas <= 0) {
        estado = GAME_OVER;
        sonidos->sonarGameOver();
        return;
    }
    
    // Movimiento horizontal
    if (entrada->isLeftPressed()) jugX -= MOVE_SPEED;
    if (entrada->isRightPressed()) jugX += MOVE_SPEED;
    
    // Límites horizontales
    if (jugX < 0) jugX = 0;
    if (jugX > WORLD_LENGTH - JUG_W) jugX = WORLD_LENGTH - JUG_W;
    
    // Gravedad
    if (!enSuelo) velY += GRAVITY;
    jugY += velY;
    
    // Salto mejorado
    static bool lastJumpState = false;
    bool currentJump = entrada->isJumpPressed();
    
    if (currentJump && !lastJumpState && enSuelo) {
        velY = JUMP_VEL;
        enSuelo = false;
        sonidos->sonarSalto();
    }
    
    lastJumpState = currentJump;
    
    // Actualizar enemigos
    for (int i = 0; i < numEnemigos; i++) {
        enemigos[i].x += enemigos[i].vel;
        if (enemigos[i].x < enemigos[i].minX) enemigos[i].vel = fabs(enemigos[i].vel);
        if (enemigos[i].x > enemigos[i].maxX) enemigos[i].vel = -fabs(enemigos[i].vel);
    }
    
    // Colisiones
    detectarColisionesPlataformas();
    detectarColisionesEnemigos();
    detectarColisionMeta();
}

void LogicaJuego::detectarColisionesPlataformas() {
    enSuelo = false;
    
    for (int i = 0; i < numPlataformas; i++) {
        Plataforma& p = plataformas[i];
        
        if (jugX + JUG_W > p.x && jugX < p.x + p.w) {
            // Colisión desde arriba
            if (jugY + JUG_H > p.y && jugY + JUG_H < p.y + p.h + 12 && velY > 0) {
                jugY = p.y - JUG_H;
                velY = 0;
                enSuelo = true;
            }
            // Colisión desde abajo
            if (jugY < p.y + p.h && jugY > p.y && velY < 0) {
                jugY = p.y + p.h;
                velY = 0;
            }
        }
    }
}

void LogicaJuego::detectarColisionesEnemigos() {
    unsigned long now = millis();
    
    if (now - lastHitTime < INVULNERABLE_MS) return;
    
    for (int i = 0; i < numEnemigos; i++) {
        Enemigo& e = enemigos[i];
        if (jugX < e.x + ENEMIGO_W && jugX + JUG_W > e.x &&
            jugY < e.y + ENEMIGO_H && jugY + JUG_H > e.y) {
            vidas--;
            lastHitTime = now;
            sonidos->sonarGolpe();
            break;
        }
    }
}

void LogicaJuego::detectarColisionMeta() {
    if (jugX < metaX + META_W && jugX + JUG_W > metaX &&
        jugY < metaY + META_H && jugY + JUG_H > metaY) {
        estado = GANASTE;
        sonidos->sonarVictoria();
    }
}

void LogicaJuego::reiniciarJuego() {
    vidas = 3;
    nivel = 1;
    crearNivel();
}

void LogicaJuego::renderizar() {
    graficos->limpiarPantalla();
    graficos->actualizarCamara(jugX);
    
    switch (estado) {
        case INICIO:
            graficos->dibujarPantallaInicio(entrada->estaConectado());
            break;
            
        case JUGANDO:
        case GAME_OVER:
        case GANASTE:
            // Dibujar plataformas
            for (int i = 0; i < numPlataformas; i++) {
                Plataforma& p = plataformas[i];
                graficos->dibujarPlataforma(p.x, p.y, p.w, p.h);
            }
            
            // Dibujar enemigos
            for (int i = 0; i < numEnemigos; i++) {
                graficos->dibujarEnemigo(enemigos[i].x, enemigos[i].y);
            }
            
            // Dibujar meta
            graficos->dibujarMeta(metaX, metaY);
            
            // Dibujar jugador
            graficos->dibujarJugador(jugX, jugY, vidas, millis());
            
            // HUD
            graficos->dibujarHUD(vidas, nivel);
            
            // Pantallas especiales
            if (estado == GAME_OVER) graficos->dibujarGameOver();
            else if (estado == GANASTE) graficos->dibujarGanaste();
            break;
    }
}
