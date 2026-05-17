# ESP.IoT.Display — Gebruikershandleiding (Nederlands)

[← Terug naar de repository-README](../../README.md)

## Inhoudsopgave

1. [Installatie](installation.md) — ondersteunde boards, bouwen, flashen, eerste opstart
2. [Web UI-handleiding](webui.md) — volledig overzicht van elk scherm en elke bediening
3. [API-referentie](api.md) — REST- en WebSocket-protocol met voorbeelden
4. [Elementreferentie](elements.md) — alle eigenschappen van elk elementtype
5. [Integratiegids](integration.md) — ioBroker, Home Assistant, Node-RED
6. [Veelgestelde vragen / Probleemoplossing](faq.md)

## Wat is ESP.IoT.Display?

Een configureerbare monochrome display-controller voor ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266-microcontrollers met een aangesloten OLED of LCD. Configureer wat het scherm
toont volledig vanuit een webbrowser — geen nieuwe firmware nodig om inhoud te wijzigen.
Stuur live updates vanuit elk extern systeem via een REST API of WebSocket.

Belangrijkste functies:

- Ondersteunde schermen: SSD1306, SH1106, SH1107, SSD1309 (I2C) en PCD8544 / Nokia
  5110 (SPI)
- 14 kant-en-klare PlatformIO-buildprofielen voor populaire ontwikkelborden
- Element-gebaseerde lay-out: tekst, staafdiagram, rechthoek, lijn en WiFi-signaalpictogram
- Vijf automatisch bijwerkende systeemelementen (IP, RSSI, uptime, datum/tijd, WiFi-pictogram)
- Persistente configuratie opgeslagen in LittleFS — overleeft herstart en stroomuitval
- WiFi-instelling bij eerste opstart via captive portal — geen hardgecodeerde inloggegevens
- CORS-compatibele REST API voor integratie met ioBroker, Home Assistant, Node-RED,
  Python-scripts en alles wat HTTP-verzoeken kan verzenden
- WebSocket-eindpunt voor lage latentie en hoge frequentie bij het verzenden van waarden
- Pixelnauwkeurig livepreviewcanvas in de web UI, in realtime bijgewerkt

## Beschikbare talen

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
🇳🇱 **Nederlands** (dit document) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Snel starten (30 seconden)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Alleen voor ESP8266-boards — formatteert LittleFS zodat de configuratie bewaard blijft:
# pio run -e ttgo-lora32 -t uploadfs
```

Na de eerste flash maakt u verbinding met het WiFi-toegangspunt `ESP32-Display` en
volgt u de captive-portal-instelling om verbinding te maken met uw netwerk. Het IP-adres
van het apparaat verschijnt vervolgens op de OLED; open `http://<ip>/` in een browser
om uw scherm te configureren.

Zie [Installatie](installation.md) voor de volledige installatiehandleiding, inclusief
ondersteunde boards en schermbedrading.
