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

//Controle 
bool isMqttConnected = false;

//Pinons
const int pinPotenciometro = 4;

// Eventos WiFi
void aoConectarWiFi();
void aoDesconectarWiFi();
//Eventos Mqtt
void aoReceberMensagem(const char *topico, const String &mensagem);
void aoConectarMqtt();

// Inicialização de processos
void initMqtt();
void initConectividade();
void initWiFi();
void initLCD();

void setup()
{
  Serial.begin(115200);
  initLCD();
  initConectividade();
}

void loop()
{
  int valorPotenciometro = analogRead(pinPotenciometro);
  conectividade.update();
  static bool Flagpotenciometro = false;
  if (valorPotenciometro > 3000 && !Flagpotenciometro && isMqttConnected)
  {
    Flagpotenciometro = true;
    conectividade.publicar("senai134/TomadaInteligente/resposta", "SOBRECARGA");
  }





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
  initMqtt();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wi-Fi Conectado");
  ledVerde.acender();
}
void aoDesconectarWiFi()
{
  Serial.println("Wi-Fi desconectado!");
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wi-Fi desconectado");
}

void initMqtt()
{
  conectividade.registrarCallbackMensagem(aoReceberMensagem);
  conectividade.registrarCallbackMQTTConectado(aoConectarMqtt);
}

void aoConectarMqtt()
{
  isMqttConnected = true;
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

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LCD conectado!");
}

