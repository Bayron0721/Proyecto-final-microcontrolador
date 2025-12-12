#include "Sonidos.h"

Sonidos::Sonidos(int pinBuzzer) : pin(pinBuzzer) {}

void Sonidos::init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    ledcSetup(0, 5000, 8);  
    ledcAttachPin(pin, 0);  
    Serial.println("Buzzer inicializado en pin 25");
}

void Sonidos::sonarSalto() {
    ledcWriteTone(0, 1000);  
    delay(100);
    ledcWriteTone(0, 0);    
}

void Sonidos::sonarGolpe() {
    ledcWriteTone(0, 200); 
    delay(200);
    ledcWriteTone(0, 0);
}

void Sonidos::sonarVictoria() {
    ledcWriteTone(0, 1500);  
    delay(150);
    ledcWriteTone(0, 1800);  
    delay(150);
    ledcWriteTone(0, 2000); 
    delay(200);
    ledcWriteTone(0, 0);
}

void Sonidos::sonarGameOver() {
    ledcWriteTone(0, 400);  
    delay(250);
    ledcWriteTone(0, 300);  
    delay(250);
    ledcWriteTone(0, 200);   
    delay(300);
    ledcWriteTone(0, 0);
}
