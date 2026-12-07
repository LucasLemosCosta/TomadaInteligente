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

// AWS IoT Core
#define AWS_ENDPOINT "akkl5mbw5wlog-ats.iot.us-east-1.amazonaws.com"
#define AWS_PORTA 8883
#define AWS_CLIENT_ID "ESP32_Tomada_Inteligente"

// Certificados no LittleFS
#define AWS_CA "/certs/AmazonRootCA1.pem"
#define AWS_CERT "/certs/device.crt"
#define AWS_PRIVATE_KEY "/certs/private.key"

// Tópicos do MQTT
#define TOPICO_COMANDO "senai134/TomadaInteligente/comando"
#define TOPICO_RESPOSTA "senai134/TomadaInteligente/resposta"

const char *TOPICOS_PUB[] = {TOPICO_RESPOSTA};
const char *TOPICOS_SUB[] = {TOPICO_COMANDO};
ConfigTopicos topicos = {TOPICOS_PUB, 1, TOPICOS_SUB, 1};

// Instacias
LiquidCrystal_I2C lcd(0x27, 20, 4);

//Pinons
const int pinPotenciometro = 4;

// Eventos WiFi
void aoConectarWiFi();
void aoDesconectarWiFi();
// Eventos Mqtt
void aoReceberMensagem(const char *topico, const String &mensagem);
void aoConectarMQTT();
void aoDesconectarMQTT();

// Inicialização de processos
void initMqtt();
void initConectividade();
void initWiFi();
void initLCD();

void setup()
{
  Serial.begin(115200);
  Wire.begin(8, 9);
  initLCD();
  initConectividade();
}

void loop()
{
  int valorPotenciometro = analogRead(pinPotenciometro);
  conectividade.update();
}

void initConectividade()
{
  initWiFi();
  initMqtt();

  conectividade.beginAWS(
    WIFI_SALVO,
    {
        AWS_ENDPOINT,
        AWS_PORTA,
        AWS_CLIENT_ID,
        AWS_CA,
        AWS_CERT,
        AWS_PRIVATE_KEY
    },
    topicos);
}

void initWiFi()
{
  conectividade.registrarCallbackWiFiConectado(aoConectarWiFi);
  conectividade.registrarCallbackWiFiDesconectado(aoDesconectarWiFi);

  conectividade.definirPortalAutomatico(
      PORTAL_AUTOMATICO,
      PORTAL_NOME,
      PORTAL_SENHA,
      PORTAL_TENTATIVAS);
}
void aoConectarWiFi()
{
  Serial.println("Wi-Fi conectado!");
  // LCD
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
  conectividade.registrarCallbackMQTTConectado(aoConectarMQTT);
  conectividade.registrarCallbackMQTTDesconectado(aoDesconectarMQTT);
}

void aoConectarMQTT()
{
  Serial.println("MQTT conectado!");
  conectividade.publicar(TOPICO_RESPOSTA,"MQTT Conectado");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("MQTT Conectado");
}

void aoDesconectarMQTT()
{
  Serial.println("MQTT desconectado!");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("MQTT Desconectado");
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
  

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LCD conectado!");
}

