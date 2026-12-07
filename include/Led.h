#ifndef LED_H

#define LED_H

#include <Arduino.h> // Necessário para reconhecer funções como pinMode e digitalWrite

class Led 
{
private:
    int pino; // Guarda o número do pino onde o LED está ligado

public:
    Led(int pinoEscolhido); // Construtor: configura o pino
    void Conectando();         // Declara a ação de conectar
    void piscar();            
    void acender();
    void apagar();
};

#endif