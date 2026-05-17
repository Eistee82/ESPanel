# ESP.IoT.Display — Manuale Utente (Italiano)

[← Torna al README del repository](../../README.md)

## Indice

1. [Installazione](installation.md) — schede supportate, compilazione, flashing, primo avvio
2. [Guida all'interfaccia Web](webui.md) — panoramica completa di ogni schermata e controllo
3. [Riferimento API](api.md) — protocollo REST + WebSocket con esempi
4. [Riferimento Elementi](elements.md) — tutte le proprietà di ogni tipo di elemento
5. [Guida all'integrazione](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Risoluzione dei problemi](faq.md)

## Cos'è ESP.IoT.Display?

Un controller monocolore per display configurabile per microcontrollori ESP32 /
ESP32-S3 / ESP32-C3 / ESP8266 con un OLED o LCD collegato. È possibile
configurare il contenuto del display interamente da un browser web — senza la
necessità di ri-flashare il firmware per modificare il contenuto. Inviare
aggiornamenti in tempo reale da qualsiasi sistema esterno tramite API REST o
WebSocket.

Caratteristiche principali:

- Display supportati: SSD1306, SH1106, SH1107, SSD1309 (I2C) e PCD8544 / Nokia
  5110 (SPI)
- 14 profili di compilazione PlatformIO predefiniti per le schede di sviluppo
  più diffuse
- Layout basato su elementi: testo, grafico a barre, rettangolo, linea e icona
  del segnale WiFi
- Cinque elementi di sistema con aggiornamento automatico (IP, RSSI, uptime,
  data/ora, icona WiFi)
- Configurazione persistente memorizzata in LittleFS — sopravvive ai riavvii e
  ai cicli di alimentazione
- Configurazione WiFi al primo avvio tramite captive portal — nessuna credenziale
  hardcoded
- API REST con CORS abilitato per l'integrazione con ioBroker, Home Assistant,
  Node-RED, script Python e qualsiasi sistema in grado di inviare richieste HTTP
- Endpoint WebSocket per invii di valori ad alta frequenza e bassa latenza
- Canvas di anteprima in tempo reale con precisione al pixel nell'interfaccia
  web, aggiornato in tempo reale

## Lingue disponibili

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
🇮🇹 **Italiano** (questo documento) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Avvio rapido (30 secondi)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Solo schede ESP8266 — formatta LittleFS affinché la configurazione persista:
# pio run -e ttgo-lora32 -t uploadfs
```

Dopo il primo flash, connettersi al punto di accesso WiFi `ESP32-Display` e
seguire la procedura guidata del captive portal per unirsi alla propria rete.
L'indirizzo IP del dispositivo viene quindi visualizzato sull'OLED; aprire
`http://<ip>/` in un browser per iniziare a configurare il display.

Consultare [Installazione](installation.md) per la guida completa alla
configurazione, incluse le schede supportate e il cablaggio del display.
