# ESP.IoT.Display — Manual do Utilizador (Português)

[← Voltar ao README do repositório](../../README.md)

## Índice

1. [Instalação](installation.md) — placas suportadas, compilação, gravação, primeiro arranque
2. [Guia da Interface Web](webui.md) — descrição completa de todos os ecrãs e controlos
3. [Referência da API](api.md) — protocolo REST + WebSocket com exemplos
4. [Referência de Elementos](elements.md) — todas as propriedades de cada tipo de elemento
5. [Guia de Integração](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Resolução de Problemas](faq.md)

## O que é o ESP.IoT.Display?

Um controlador de ecrã monocromático configurável para microcontroladores ESP32 /
ESP32-S3 / ESP32-C3 / ESP8266 com OLED ou LCD integrado. Configure o que o ecrã
apresenta inteiramente a partir de um navegador web — sem necessidade de regravar
o firmware para alterar o conteúdo. Envie actualizações em tempo real de qualquer
sistema externo através de uma API REST ou WebSocket.

Funcionalidades principais:

- Ecrãs suportados: SSD1306, SH1106, SH1107, SSD1309 (I2C) e PCD8544 / Nokia
  5110 (SPI)
- 14 perfis de compilação PlatformIO prontos a usar, cobrindo as placas de
  desenvolvimento mais populares
- Disposição baseada em elementos: texto, gráfico de barras, rectângulo, linha
  e ícone de sinal WiFi
- Cinco elementos de sistema com actualização automática (IP, RSSI, tempo de
  funcionamento, data/hora, ícone WiFi)
- Configuração persistente armazenada em LittleFS — sobrevive a reinícios e
  cortes de energia
- Configuração WiFi no primeiro arranque via portal cativo — sem credenciais
  definidas no código
- API REST com suporte a CORS para integração com ioBroker, Home Assistant,
  Node-RED, scripts Python e qualquer sistema capaz de enviar pedidos HTTP
- Endpoint WebSocket para envio de valores com baixa latência e alta frequência
- Canvas de pré-visualização em tempo real com precisão ao pixel na interface web

## Idiomas disponíveis

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
🇵🇹 **Português** (este documento) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Início rápido (30 segundos)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Apenas para placas ESP8266 — formata o LittleFS para que a configuração persista:
# pio run -e ttgo-lora32 -t uploadfs
```

Após a primeira gravação, ligue-se ao ponto de acesso WiFi `ESP32-Display` e
siga as instruções do portal cativo para entrar na sua rede. O endereço IP do
dispositivo será então apresentado no OLED; abra `http://<ip>/` num navegador
para começar a configurar o seu ecrã.

Consulte [Instalação](installation.md) para o guia de configuração completo,
incluindo as placas suportadas e a ligação elétrica do ecrã.
