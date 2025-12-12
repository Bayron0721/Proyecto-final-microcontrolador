#ifndef ENTRADADATOS_H
#define ENTRADADATOS_H

#include <NimBLEDevice.h>

class EntradaDatos;  // Forward declaration

// Callback para recibir datos BLE
class MyCallbacks : public NimBLECharacteristicCallbacks {
private:
    EntradaDatos* entrada;

public:
    MyCallbacks(EntradaDatos* e) : entrada(e) {}
    void onWrite(NimBLECharacteristic* pCharacteristic);
};

// Callback para el servidor
class ServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer);
    void onDisconnect(NimBLEServer* pServer);
};

class EntradaDatos {
private:
    NimBLEServer* pServer;
    NimBLECharacteristic* pRxChar;
    NimBLECharacteristic* pTxChar;  // ← AGREGAR TX
    
    bool leftPressed, rightPressed, jumpPressed;
    unsigned long lastLeftTime, lastRightTime, lastJumpTime;
    bool deviceConnected;  // ← Estado de conexión

public:
    EntradaDatos();
    void init();
    void procesarComando(String comando, unsigned long now);
    void actualizarTimeouts(unsigned long now);
    
    bool isLeftPressed() const { return leftPressed; }
    bool isRightPressed() const { return rightPressed; }
    bool isJumpPressed() const { return jumpPressed; }
    bool estaConectado() const { return deviceConnected; }
    
    void setLeftPressed(bool val) { leftPressed = val; }
    void setRightPressed(bool val) { rightPressed = val; }
    void setJumpPressed(bool val) { jumpPressed = val; }
    void setConnected(bool val) { deviceConnected = val; }
};

#endif
