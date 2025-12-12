#ifndef LOGICAJUEGO_H
#define LOGICAJUEGO_H

#include "Graficos.h"
#include "EntradaDatos.h"
#include "Sonidos.h"

// ===== CONSTANTES DE FÍSICA =====
#define GRAVITY 2.5f
#define JUMP_VEL -28.0f
#define MOVE_SPEED 15.0f
#define ENEMIGO_VEL 6.0f
#define JUG_W 32
#define JUG_H 48
#define ENEMIGO_W 32
#define ENEMIGO_H 32
#define META_W 24
#define META_H 64
#define WORLD_LENGTH 4000
#define ALTO 320
#define FPS_TARGET 120
#define INVULNERABLE_MS 1200

enum EstadoJuego {
    INICIO,
    JUGANDO,
    GAME_OVER,
    GANASTE
};

// Estructuras simples
struct Enemigo {
    float x, y, vel;
    int minX, maxX;
};

struct Plataforma {
    int x, y, w, h;
};

class LogicaJuego {
private:
    EstadoJuego estado;
    int nivel;
    
    // Jugador
    float jugX, jugY, velY;
    int vidas;
    bool enSuelo;
    unsigned long lastHitTime;
    
    // Enemigos y plataformas
    Enemigo enemigos[10];
    int numEnemigos;
    Plataforma plataformas[20];
    int numPlataformas;
    int metaX, metaY;
    
    // Referencias
    Graficos* graficos;
    EntradaDatos* entrada;
    Sonidos* sonidos;
    
    unsigned long lastFrame;

public:
    LogicaJuego(Graficos* gfx, EntradaDatos* input, Sonidos* snd);
    void init();
    void actualizar();
    void renderizar();

private:
    void crearNivel();
    void procesarEstadoInicio();
    void procesarEstadoJugando();
    void detectarColisionesPlataformas();
    void detectarColisionesEnemigos();
    void detectarColisionMeta();
    void reiniciarJuego();
};

#endif

