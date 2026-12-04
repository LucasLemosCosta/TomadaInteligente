#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//WiFI
const char *SSID = "SENAI EDUCACIONAL";
const char *password = "info@134";

//BROKER
const char *BROKER = "broker.emqx.io";
const int PORTA = 1883;
const char *TOPICO = "senai134/TomadaInteligente";

//LCD
LiquidCrystal_I2C lcd(0x27,20,4);

WiFiClient wifeClient;
PubSubClient mqtt(wifeClient);

void aoReceber(char *, byte *, unsigned int);

void initMqtt();
void initWiFi();
void initLCD();

void setup()
{
  Serial.begin(115200);
  initLCD();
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
    lcd.setCursor(1,0);
    lcd.print(".");
    delay(500);
  }
  lcd.clear();
  lcd.print("Wife Conectado");
  Serial.print(" Wife Conectado");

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
    lcd.clear();
    lcd.print("Mqtt Conectado");
  }
  else
  {
    Serial.printf("Falha: %d", mqtt.state());
  }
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
