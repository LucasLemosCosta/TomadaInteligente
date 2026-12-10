# 🔌 Tomada Inteligente com ESP32 e AWS IoT Core

Firmware desenvolvido em C++ (Arduino Framework) para o controle e monitoramento de uma tomada inteligente utilizando **ESP32**, comunicação segura via **MQTT/TLS** com a **AWS IoT Core** (incluindo *Device Shadow*), feedback visual em **display LCD I2C** e sistema local de proteção/corte baseado em leitura analógica (simulação de sobrecarga via potenciômetro).

---

## 📋 Funcionalidades

* **Conectividade Wi-Fi & Portal Cativo:** Conexão automática com credenciais salvas ou
abertura de portal de configuração (`PORTAL_TOMADA_INTELIGENTE`) após 3 tentativas falhas.
* **Integração AWS IoT Core:** Comunicação criptografada (porta `8883`) utilizando certificados armazenados no sistema de arquivos **LittleFS**.
* **Sincronização via Device Shadow:** Escuta alterações de estado desejado (`delta`) na nuvem e reporta o estado atual (`reported`) da tomada (`ligada` / `desligada`).
* **Proteção Local Automática:** Monitoramento contínuo via potenciômetro; ao ultrapassar o limite crítico (`> 3000`), o relé é acionado/cortado automaticamente e um alerta visual é exibido nos LEDs.
* **Rearme Manual:** Botão físico para resetar alertas e restabelecer o estado normal de operação conforme o nível de leitura atual.
* **Sincronização de Horário (NTP) :** Ajuste automático do relógio interno via `pool.ntp.org` (Fuso horário `GMT-3` - Brasília).
* **Interface Visual:** Display LCD 20x4 I2C para exibição de status de rede e MQTT em tempo real, acompanhado de LEDs indicativos (Verde, Amarelo e Vermelho).

---

## 🛠️ Hardware e Pinagem

| Componente | Pino (GPIO) | Descrição |
| :--- | :---: | :--- |
| **Relé** | `11` | Acionamento da carga da tomada |
| **Potenciômetro** | `4` | Entrada analógica (simulação de sensor de corrente/tensão) |
| **Botão Físico** | `0` | Botão de rearme / interação local |
| **LED Vermelho** | `17` | Indica estado de alerta / acionamento de proteção |
| **LED Amarelo** | `10` | Indica estado de atenção (faixa intermediária) |
| **LED Verde** | `5` | Indica operação normal / Wi-Fi conectado |
| **LCD I2C (SDA)** | `8` | Comunicação de dados I2C (Endereço `0x27`, 20x4) |
| **LCD I2C (SCL)** | `9` | Clock de comunicação I2C |

---

## ⚙️ Lógica de Operação Local (Potenciômetro e Botão)

1. **Faixa Normal (`< 2500`):** Operação regular com LED Verde aceso (após pressionar o botão de rearme caso tenha saído de um alerta).
2. **Faixa de Atenção (`2500` a `2999`):** Acende o LED Amarelo indicando proximidade do limite.
3. **Faixa Crítica (`> 3000`):** Ativa a proteção (`pinRele = HIGH`), apaga o LED Verde e acende o LED Vermelho.
4. **Botão de Rearme (`GPIO 0`):** Quando pressionado abaixo do nível crítico (`< 3000`), desativa o relé (`LOW`), limpa o alerta vermelho e atualiza os LEDs para Amarelo (`2001` a `2999`) ou Verde (`< 2000`).

---

## ☁️ Configuração AWS IoT & MQTT

### Certificados (LittleFS)
Antes de compilar e enviar o firmware, certifique-se de fazer o upload da pasta `data` contendo os seguintes arquivos para o **LittleFS** do ESP32:
* `/certs/AmazonRootCA1.pem`
* `/certs/device.crt`
* `/certs/private.key`

### Tópicos Utilizados
* **Publicação (Aplicação):** `senai134/TomadaInteligente/resposta`
* **Inscrição (Aplicação):** `senai134/TomadaInteligente/comando`
* **Device Shadow:**
  * `$aws/things/ESP32_Tomada_Inteligente/shadow/get`
  * `$aws/things/ESP32_Tomada_Inteligente/shadow/update`
  * `$aws/things/ESP32_Tomada_Inteligente/shadow/update/delta`

### Exemplo de Payload JSON (Shadow Delta)
Para alterar o estado da tomada pela nuvem, atualize o estado `desired` no AWS IoT Shadow:
```json
{
  "state": {
    "desired": {
      "tomada": "ligada"
    }
  }
}
```

---

## 📚 Dependências e Bibliotecas

Certifique-se de ter as seguintes bibliotecas instaladas no seu ambiente (PlatformIO ou Arduino IDE):
* `ArduinoJson` (v7+)
* `LiquidCrystal_I2C`
* `ConectividadeESP32` (Biblioteca customizada para gestão de Wi-Fi Portal e AWS MQTT)
* `Led` e `Botao` (Bibliotecas auxiliares de controle de periféricos)

---

## 🚀 Como Executar

1. Clone este repositório e abra o projeto no **VS Code (PlatformIO)** ou **Arduino IDE**.
2. Insira os certificados da sua *Thing* da AWS na pasta `data/certs/`.
3. Realize o **Upload Filesystem Image** para gravar os certificados no ESP32.
4. Ajuste o `AWS_ENDPOINT` e o `AWS_CLIENT_ID` no código-fonte, caso necessário.
5. Compile e faça o upload do firmware para a placa.
6. Acompanhe os logs e a sincronização NTP pelo Monitor Serial a **115200 baud**.
