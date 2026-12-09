#include <Arduino.h>
#include <ConectividadeESP32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>
#include "Led.h"
#include <Botao.h>

//!============botao============
Botao btn(0);
int valor = 0;

//! ====== LEDS =============

Led ledVermelho1(17);
Led ledAmarelo(7);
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

// Tópicos MQTT da aplicação
#define TOPICO_COMANDO "senai134/TomadaInteligente/comando"
#define TOPICO_RESPOSTA "senai134/TomadaInteligente/resposta"

// Tópicos AWS IoT Device Shadow
#define SHADOW_GET "$aws/things/ESP32_Tomada_Inteligente/shadow/get"

#define SHADOW_GET_ACCEPTED "$aws/things/ESP32_Tomada_Inteligente/shadow/get/accepted"

#define SHADOW_UPDATE_ACCEPTED "$aws/things/ESP32_Tomada_Inteligente/shadow/update/accepted"
#define SHADOW_UPDATE_DELTA "$aws/things/ESP32_Tomada_Inteligente/shadow/update/delta"
#define SHADOW_UPDATE "$aws/things/ESP32_Tomada_Inteligente/shadow/update"

// Tópicos de publicação
const char *TOPICOS_PUB[] = {
    TOPICO_RESPOSTA};

// Tópicos de inscrição
const char *TOPICOS_SUB[] = {
    TOPICO_COMANDO,
    SHADOW_GET_ACCEPTED,
    SHADOW_UPDATE_ACCEPTED,
    SHADOW_UPDATE_DELTA};

ConfigTopicos topicos = {
    TOPICOS_PUB, 1,
    TOPICOS_SUB, 4};

// Instacias
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Pinons
const int pinPotenciometro = 4;
const int pinRele = 11;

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

void atualizarEstadoShadow(const char *estado);

// Estado Tomada
bool estadoTomada = false;

void setup()
{
  Serial.begin(115200);
  Wire.begin(8, 9);
  initLCD();
  initConectividade();

  btn.iniciar();

  pinMode(pinRele, OUTPUT);
}

void loop()
{
  conectividade.update();
  btn.atualizar();
  int valorPotenciometro = analogRead(pinPotenciometro);
  if (valorPotenciometro > 3000 && !estadoTomada)
  {
    estadoTomada = true;
    ledVerde.apagar();
    atualizarEstadoShadow("desligada");

    ledVermelho1.acender();
  }

  if (btn.clicou())
  {
    if (valorPotenciometro < 3000 && estadoTomada)
    {
      ledVermelho1.apagar();
      ledVerde.acender();
      estadoTomada = false;
      atualizarEstadoShadow("ligada");
    }
  }

  digitalWrite(pinRele, estadoTomada);
}

void initConectividade()
{
  initWiFi();
  initMqtt();

  conectividade.beginAWS(
      WIFI_SALVO,
      {AWS_ENDPOINT,
       AWS_PORTA,
       AWS_CLIENT_ID,
       AWS_CA,
       AWS_CERT,
       AWS_PRIVATE_KEY},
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

  conectividade.publicar(SHADOW_GET, "{}");
  conectividade.publicar(TOPICO_RESPOSTA, "MQTT Conectado");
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

void atualizarEstadoShadow(const char *estado)
{
  JsonDocument documento;

  documento["state"]["desired"]["tomada"] = estado;
  

  String mensagem;
  serializeJson(documento, mensagem);

  bool publicado = conectividade.publicar(
      SHADOW_UPDATE,
      mensagem.c_str());

  Serial.println(publicado
                     ? "Estado reported enviado!"
                     : "Falha ao enviar estado reported!");

  Serial.println(mensagem);
}

void aoReceberMensagem(const char *topico, const String &mensagem)
{
  Serial.println("==============================");
  Serial.println("CALLBACK MQTT EXECUTADO");
  Serial.printf("Topico: %s\n", topico);
  Serial.printf("Mensagem: %s\n", mensagem.c_str());
  Serial.println("==============================");

  if (strcmp(topico, SHADOW_GET_ACCEPTED) == 0)
  {
    JsonDocument documento;
    DeserializationError erro = deserializeJson(documento, mensagem);

    const char *estado = documento["state"]["desired"]["tomada"];

    if (estado == nullptr)
    {
      estado = documento["state"]["reported"]["tomada"];
    }
    Serial.print("Estado recuperado da AWS: ");
    Serial.println(estado);

    if (strcmp(estado, "ligada") == 0)
    {
      estadoTomada = false;
    }
    else if (strcmp(estado, "desligada") == 0)
    {
      estadoTomada = true;
    }
    else
    {
      Serial.println("Estado desconhecido!");
      return;
    }

    digitalWrite(pinRele, estadoTomada);

    if (!estadoTomada)
    {
      ledVermelho1.acender();
      ledVerde.apagar();
    }
    else
    {
      ledVermelho1.apagar();
      ledVerde.acender();
    }

    Serial.println("Estado inicial sincronizado!");
  }
  if (strcmp(topico, SHADOW_UPDATE_DELTA) == 0)
  {
    JsonDocument documento;

    DeserializationError erro = deserializeJson(documento, mensagem);

    if (erro)
    {
      Serial.println("Erro ao interpretar JSON!");
      return;
    }

    const char *estado = documento["state"]["tomada"];

    if (estado == nullptr)
    {
      Serial.println("Estado nao encontrado!");
      return;
    }

    JsonDocument resposta;

    if (strcmp(estado, "ligada") == 0)
    {
      Serial.println("Comando recebido: LIGAR TOMADA");

      estadoTomada = true;

      ledVermelho1.acender();
      ledVerde.apagar();
    }
    else if (strcmp(estado, "desligada") == 0)
    {
      Serial.println("Comando recebido: DESLIGAR TOMADA");

      estadoTomada = false;

      ledVermelho1.apagar();
      ledVerde.acender();
    }
    else
    {
      Serial.println("Estado desconhecido!");
      return;
    }

    digitalWrite(pinRele, estadoTomada);

    resposta["state"]["reported"]["tomada"] = estado;

    String payload;
    serializeJson(resposta, payload);

    bool publicado = conectividade.publicar(
        SHADOW_UPDATE,
        payload.c_str());

    Serial.println(publicado
                       ? "Estado reported publicado!"
                       : "Falha ao publicar estado reported!");

    Serial.println(payload);
  }
}

void initLCD()
{

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LCD conectado!");
}
