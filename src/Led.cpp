#include "Led.hpp" // Conecta com o arquivo da pasta include

// Configura o pino como saída assim que o LED é criado
Led::Led(int pinoEscolhido) {
    pino = pinoEscolhido;
    pinMode(pino, OUTPUT);
}

// Lógica para acender
void Led::Conectando() {
    digitalWrite(pino, HIGH);
    delay(250);
    digitalWrite(pino, LOW);
}

void Led::piscar()
{
    digitalWrite(pino, LOW);
    delay(500);
    digitalWrite(pino, HIGH);
    delay(500);
}

// Lógica para acender
void Led::acender() 
{
    digitalWrite(pino, HIGH);
}

// Lógica para apagar
void Led::apagar()
 {
    digitalWrite(pino, LOW);
}