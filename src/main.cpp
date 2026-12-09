#include <Arduino.h>
#include <ConectividadeESP32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>
#include "Led.h"

//! ====== LEDS =============

Led ledVermelho1(6);
Led ledVermelho2(7);
Led ledVerde(5);

//! =============================

// WiFI Portal
#define PORTAL_AUTOMATICO true
#define PORTAL_NOME "PORTAL_TOMADA_INTELIGENTE"
#define PORTAL_SENHA nullptr
#define PORTAL_TENTATIVAS 3

// BROKER
#define BROKER "broker.emqx.io"
#define PORTA 1883
#define CLIENT_ID "tomada-inteligente-esp32"

// Tópicos do MQTT
#define TOPICO_COMANDO "senai134/TomadaInteligente/comando"
#define TOPICO_RESPOSTA "senai134/TomadaInteligente/resposta"

const char *TOPICOS_PUB[] = {TOPICO_RESPOSTA};
const char *TOPICOS_SUB[] = {TOPICO_COMANDO};
ConfigTopicos topicos = {TOPICOS_PUB, 1,TOPICOS_SUB, 1};

// Instacias
LiquidCrystal_I2C lcd(0x27, 20, 4);

//Pinons
const int pinPotenciometro = 4;

int valorPotenciometro = 0;

const int ywifi = 0;

// Eventos WiFi
void aoConectarWiFi();
void aoDesconectarWiFi();
//Eventos Mqtt
void aoReceberMensagem(const char *topico, const String &mensagem);

// Inicialização de processos
void initMqtt();
void initConectividade();
void initWiFi();
void initLCD();
void CortarEnergia();

void setup()
{
  Serial.begin(115200);
  initLCD();
  initConectividade();

  lcd.setCursor(0,0);
  lcd.print("wifi: off");
  lcd.setCursor(0,1);
  lcd.print("mqtt: off");
  lcd.setCursor(0, 2);
  lcd.print("tomada: off");
  lcd.setCursor(0, 3);
  lcd.print("valorP: off");
}


void loop()
{
  valorPotenciometro = analogRead(pinPotenciometro);
  conectividade.update();
}

void initConectividade()
{
  initWiFi();
  initMqtt();

  conectividade.beginSimples(
      WIFI_SALVO,
      {BROKER, PORTA, CLIENT_ID, "", ""},
      topicos
    );
}

void initWiFi()
{
  conectividade.registrarCallbackWiFiConectado(aoConectarWiFi);
  conectividade.registrarCallbackWiFiDesconectado(aoDesconectarWiFi);

  conectividade.definirPortalAutomatico(
      PORTAL_AUTOMATICO,
      PORTAL_NOME,
      PORTAL_SENHA,
      PORTAL_TENTATIVAS
    );
}
void aoConectarWiFi()
{
  Serial.println("Wi-Fi conectado!");
  lcd.setCursor(6, 0);
  lcd.print("on ");
  initMqtt();
  ledVerde.acender();
}
void aoDesconectarWiFi()
{
  Serial.println("Wi-Fi desconectado!");
  
  lcd.setCursor(6, 0);
  lcd.print("off");
}

void initMqtt()
{
  lcd.setCursor(6, 1);
  lcd.print("on ");
  conectividade.registrarCallbackMensagem(aoReceberMensagem);
}

void aoReceberMensagem(const char *topico, const String &mensagem)
{
  Serial.println("Mensagem recebida!");
  Serial.printf("Topico: %s\n", topico);
  Serial.printf("Mensagem: %s\n", mensagem.c_str());
  
  // TODO Ação da Tomada
}


void initLCD()
{
  Wire.begin(8, 9);

  lcd.init();
  lcd.backlight();

  //! -------------------------------
}

void CortarEnergia()
{
  ledVerde.apagar();
  lcd.setCursor(8, 2);
  lcd.print("on ");
unsigned long Tempoatual= millis();
  static unsigned long passado = 0;
  static int contador = 0;

if (Tempoatual >= passado + 500 )
  {
   contador = contador +1;

  if (contador >= 3) {
  contador=0;
  passado = Tempoatual;
  }

 if(contador < 1)
    {
     ledVermelho1.acender();
     ledVermelho2.apagar();
    }
  else if(contador < 2)
    {
      ledVermelho1.apagar();
      ledVermelho2.acender();
    }
    passado = Tempoatual;
  }
    

lcd.print("! Sobrecarga na Rede !");
}