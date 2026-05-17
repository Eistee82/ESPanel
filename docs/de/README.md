# ESP.IoT.Display — Benutzerhandbuch (Deutsch)

[← Zurück zur Repository-README](../../README.md)

## Inhaltsverzeichnis

1. [Installation](installation.md) — unterstützte Boards, Bauen, Flashen, erster Start
2. [Web-Oberfläche](webui.md) — vollständige Übersicht aller Ansichten und Steuerelemente
3. [API-Referenz](api.md) — REST- und WebSocket-Protokoll mit Beispielen
4. [Element-Referenz](elements.md) — alle Eigenschaften jedes Elementtyps
5. [Integrationsleitfaden](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Fehlerbehebung](faq.md)

## Was ist ESP.IoT.Display?

Ein konfigurierbarer Monochrom-Display-Controller für ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266-Mikrocontroller mit angeschlossenem OLED oder LCD. Die Anzeigedarstellung
lässt sich vollständig über einen Webbrowser konfigurieren — ein erneutes Flashen
der Firmware ist für Inhaltsänderungen nicht erforderlich.
Live-Aktualisierungen können von beliebigen externen Systemen über eine REST-API
oder WebSocket übertragen werden.

Hauptmerkmale:

- Unterstützte Displays: SSD1306, SH1106, SH1107, SSD1309 (I2C) sowie PCD8544 /
  Nokia 5110 (SPI)
- 14 fertige PlatformIO-Build-Profile für gängige Entwicklungsboards
- Elementbasiertes Layout: Text, Balkendiagramm, Rechteck, Linie und WLAN-Signal-Symbol
- Fünf automatisch aktualisierte System-Elemente (IP, RSSI, Laufzeit, Datum/Uhrzeit, WLAN-Symbol)
- Persistente Konfiguration in LittleFS gespeichert — übersteht Neustarts und Stromunterbrechungen
- WLAN-Ersteinrichtung beim ersten Start über Captive-Portal — keine fest kodierten Zugangsdaten
- CORS-fähige REST-API zur Integration mit ioBroker, Home Assistant, Node-RED,
  Python-Skripten und allem, das HTTP-Anfragen senden kann
- WebSocket-Endpunkt für latenzarme, hochfrequente Wertübertragungen
- Pixelgenaue Live-Vorschau im Browser, in Echtzeit aktualisiert

## Verfügbare Sprachen

🇩🇪 **Deutsch** (dieses Dokument) ·
[🇬🇧 English](../en/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Schnellstart (30 Sekunden)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Nur ESP8266-Boards — formatiert LittleFS, damit die Konfiguration erhalten bleibt:
# pio run -e ttgo-lora32 -t uploadfs
```

Nach dem ersten Flash verbinden Sie sich mit dem WLAN-Access-Point `ESP32-Display`
und folgen der Captive-Portal-Einrichtung, um das Gerät in Ihr Netzwerk einzubinden.
Die zugewiesene IP-Adresse erscheint anschließend auf dem OLED; öffnen Sie
`http://<ip>/` in einem Browser, um die Anzeige zu konfigurieren.

Die vollständige Einrichtungsanleitung einschließlich unterstützter Boards und
Displayverkabelung finden Sie unter [Installation](installation.md).
