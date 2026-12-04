#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "Led.hpp"
const char *SSID = "SENAI EDUCACIONAL";
const char *password = "info@134";

//! ====== LEDS =============

Led ledVermelho1(6);
Led ledVermelho2(7);
Led ledVerde(5);
Led ledAmarelo(4);

//! =============================



const char *BROKER = "broker.emqx.io";
const int PORTA = 1883;
const char *TOPICO = "senai134/TomadaInteligente";

WiFiClient wifeClient;
PubSubClient mqtt(wifeClient);

void aoReceber(char *, byte *, unsigned int);

void initMqtt();
void initWiFi();

void setup()
{
  Serial.begin(115200);
  initWiFi();
  initMqtt();
}

void loop()
{
  mqtt.loop();
}

void initWiFi()
{
  Serial.println("Conectando Wife");

  WiFi.begin(SSID, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
    ledAmarelo.Conectando();
  }

  Serial.print(" Wife Conectado");
 ledAmarelo.apagar();
 ledVerde.acender();
  delay(1000);
}

void initMqtt()
{
  Serial.printf("Conectado ao Broker %s \n\r", BROKER);

  mqtt.setServer(BROKER, PORTA);
  mqtt.setCallback(aoReceber);

  String id = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  bool isConnected = mqtt.connect(id.c_str());

  if (isConnected)
  {
    Serial.printf("Conectado ao broker %s com sucesso \n\r", BROKER);
    mqtt.subscribe(TOPICO);
  }
  else
  {
    Serial.printf("Falha: %d", mqtt.state());
  }
}

void aoReceber(char *topico, byte *payload, unsigned int size)
{
  String mensagem;
  mensagem.reserve(size);
  for (unsigned int i = 0; i < size; i++)
  {
    mensagem += (char)payload[i];
  }

  Serial.printf("Mensagem Recebida no tópico: %s \n\r mensagem: %s", topico, mensagem.c_str());
}
