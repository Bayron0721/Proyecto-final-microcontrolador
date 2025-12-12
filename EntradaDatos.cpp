#include "EntradaDatos.h"

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_RX_UUID "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_TX_UUID "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
#define INPUT_TIMEOUT 500

// Implementación del callback de escritura
void MyCallbacks::onWrite(NimBLECharacteristic* pCharacteristic) {
    std::string value = pCharacteristic->getValue();
    if (value.length() > 0) {
        String comando = String(value.c_str());
        unsigned long now = millis();
        entrada->procesarComando(comando, now);
        
        Serial.print("BLE Recibido: ");
        Serial.println(comando);
    }
}

// Implementación del callback del servidor
void ServerCallbacks::onConnect(NimBLEServer* pServer) {
    Serial.println("Cliente BLE conectado!");
}

void ServerCallbacks::onDisconnect(NimBLEServer* pServer) {
    Serial.println("Cliente BLE desconectado!");
    Serial.println("Reiniciando advertising...");
    NimBLEDevice::getAdvertising()->start();
}

EntradaDatos::EntradaDatos() 
    : pServer(nullptr), pRxChar(nullptr), pTxChar(nullptr),
      leftPressed(false), rightPressed(false), jumpPressed(false),
      lastLeftTime(0), lastRightTime(0), lastJumpTime(0),
      deviceConnected(false) {}

void EntradaDatos::init() {
    Serial.println("Iniciando BLE UART...");
    
    NimBLEDevice::init("MarioRunner_ESP32");
    NimBLEDevice::setPower(ESP_PWR_LVL_P9);
    
    // Crear servidor
    pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks());
    
    // Crear servicio UART
    NimBLEService* pService = pServer->createService(SERVICE_UUID);
    
    // Característica TX (ESP32 -> Celular) - NOTIFY
    pTxChar = pService->createCharacteristic(
        CHARACTERISTIC_TX_UUID,
        NIMBLE_PROPERTY::NOTIFY
    );
    
    // Característica RX (Celular -> ESP32) - WRITE
    pRxChar = pService->createCharacteristic(
        CHARACTERISTIC_RX_UUID, 
        NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
    );
    
    // Asignar callback a RX
    pRxChar->setCallbacks(new MyCallbacks(this));
    
    // Iniciar servicio
    pService->start();
    
    // Configurar advertising
    NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  // Ayuda con conexiones iOS
    pAdvertising->setMaxPreferred(0x12);
    pAdvertising->start();
    
    Serial.println("BLE UART iniciado!");
    Serial.println("Nombre: MarioRunner");
    Serial.println("Servicio UUID: 6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
    Serial.println("Esperando conexion...");
}

void EntradaDatos::procesarComando(String comando, unsigned long now) {
    comando.trim();
    comando.toLowerCase();
    
    Serial.print("Procesando: '");
    Serial.print(comando);
    Serial.println("'");
    
    // Detectar conexión
    deviceConnected = (pServer->getConnectedCount() > 0);
    
    // Comandos de movimiento izquierda
    if (comando == "a" || comando == "left" || comando == "izquierda" || comando == "l") {
        leftPressed = true;
        lastLeftTime = now;
        Serial.println("-> Izquierda ON");
    }
    else if (comando == "A" || comando == "stopleft") {
        leftPressed = false;
        Serial.println("-> Izquierda OFF");
    }
    
    // Comandos de movimiento derecha
    if (comando == "d" || comando == "right" || comando == "derecha" || comando == "r") {
        rightPressed = true;
        lastRightTime = now;
        Serial.println("-> Derecha ON");
    }
    else if (comando == "D" || comando == "stopright") {
        rightPressed = false;
        Serial.println("-> Derecha OFF");
    }
    
    // Comandos de salto
    if (comando == "w" || comando == "jump" || comando == "salto" || comando == "up" || comando == "j") {
        jumpPressed = true;
        lastJumpTime = now;
        Serial.println("-> Salto ON");
    }
    else if (comando == "W" || comando == "stopjump") {
        jumpPressed = false;
        Serial.println("-> Salto OFF");
    }
    
    // Comandos especiales
    if (comando == "start" || comando == "iniciar" || comando == "s") {
        jumpPressed = true;
        lastJumpTime = now;
        Serial.println("-> INICIAR JUEGO");
    }
    
    // Botones numéricos (para apps con botones 1,2,3)
    if (comando == "1") {
        leftPressed = true;
        lastLeftTime = now;
    }
    if (comando == "2") {
        jumpPressed = true;
        lastJumpTime = now;
    }
    if (comando == "3") {
        rightPressed = true;
        lastRightTime = now;
    }
}

void EntradaDatos::actualizarTimeouts(unsigned long now) {
    // Actualizar estado de conexión
    deviceConnected = (pServer && pServer->getConnectedCount() > 0);
    
    // Timeouts
    if (leftPressed && (now - lastLeftTime > INPUT_TIMEOUT)) {
        leftPressed = false;
        Serial.println("Timeout: Izquierda OFF");
    }
    if (rightPressed && (now - lastRightTime > INPUT_TIMEOUT)) {
        rightPressed = false;
        Serial.println("Timeout: Derecha OFF");
    }
    if (jumpPressed && (now - lastJumpTime > INPUT_TIMEOUT)) {
        jumpPressed = false;
        Serial.println("Timeout: Salto OFF");
    }
}
