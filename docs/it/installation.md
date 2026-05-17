# Installazione

[← Torna al manuale italiano](README.md)

## Indice

1. [Panoramica hardware](#1-panoramica-hardware)
2. [Schede supportate](#2-schede-supportate)
3. [Prerequisiti software](#3-prerequisiti-software)
4. [Clonazione del repository](#4-clonazione-del-repository)
5. [Compilazione del firmware](#5-compilazione-del-firmware)
6. [Flashing del firmware](#6-flashing-del-firmware)
7. [Flashing del filesystem (opzionale)](#7-flashing-del-filesystem-opzionale)
8. [Primo avvio — captive portal WiFi](#8-primo-avvio--captive-portal-wifi)
9. [Apertura dell'interfaccia Web](#9-apertura-dellinterfaccia-web)
10. [Reimpostazione delle credenziali WiFi](#10-reimpostazione-delle-credenziali-wifi)

---

## 1. Panoramica hardware

ESP.IoT.Display funziona su un'ampia gamma di schede di sviluppo della famiglia
ESP32 dotate di un OLED o LCD monocromatico. Tutte le assegnazioni dei pin
specifiche per scheda (SDA, SCL, RST, Vext) vengono impostate tramite i flag di
compilazione di `platformio.ini` — il codice sorgente del firmware è
indipendente dalla scheda.

Le due piattaforme di riferimento testate sull'hardware sono:

- **TTGO LoRa32 v1** (ESP32, SSD1306 128×64 integrato) — scheda di sviluppo e
  produzione di riferimento primaria.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, SSD1306 128×64 integrato) — seconda
  piattaforma testata; la gestione dell'alimentazione RST e Vext per l'OLED è
  gestita automaticamente dal firmware.

Schemi dei pin hardware:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Schede supportate

Tutti i 14 ambienti PlatformIO definiti in `platformio.ini`:

| Scheda | Display | Env PlatformIO | Note |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Env predefinito; scheda di test principale |
| ESP32 dev board | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | esp32dev generico, SDA=21 SCL=22 |
| ESP32 dev board | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Comune su moduli OLED economici da 1,3" |
| ESP32 dev board | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Display compatto da 0,91" |
| ESP32-S3 dev board | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC abilitato; SDA=8 SCL=9 |
| ESP32-C3 dev board | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | Core RISC-V; USB CDC abilitato; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Revisione ESP32 più vecchia; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST gestiti dal firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | Radio LoRa presente; viene utilizzato solo l'OLED |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; viene utilizzato solo l'OLED |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | OLED integrato; SDA=5 SCL=4 |
| Wemos D1 Mini + modulo | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos OLED shield |
| ESP32 dev board | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | Display SPI; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> Nuove schede sono benvenute — vedere [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Prerequisiti software

| Strumento | Versione | Necessario per |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Compilazione e flashing |
| VSCode + estensione PlatformIO | qualsiasi | Alternativa GUI opzionale a PIO Core |
| Python | 3.11+ | Script di test e script ausiliari in `scripts/` |
| MinGW / GCC (Windows) | qualsiasi | Opzionale — unit test nativi (`pio test -e native`) |

PlatformIO Core può essere installato in modo autonomo (senza IDE richiesto):

```bash
pip install platformio
```

In alternativa, installare l'estensione **PlatformIO IDE** in VSCode e
utilizzare il terminale integrato per tutti i comandi `pio`.

---

## 4. Clonazione del repository

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Tutti i comandi successivi assumono la directory radice del progetto come
directory di lavoro.

---

## 5. Compilazione del firmware

Compilare un ambiente specifico:

```bash
pio run -e ttgo-lora32
```

Sostituire `ttgo-lora32` con qualsiasi ambiente dalla tabella precedente.
L'output di compilazione (`.pio/build/<env>/firmware.bin`) viene creato
automaticamente.

Per compilare tutti gli ambienti contemporaneamente:

```bash
pio run
```

L'ambiente predefinito (`ttgo-lora32`) viene compilato quando si esegue
`pio run` senza il flag `-e`.

---

## 6. Flashing del firmware

```bash
pio run -e <env> -t upload
```

**Windows** — se PlatformIO non rileva automaticamente la porta COM, è
necessario specificarla esplicitamente:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — utilizzare il percorso del dispositivo:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**Schede ESP32-S3** (ad es. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`)
potrebbero dover entrare manualmente in modalità download se il circuito di
auto-reset non è presente: tenere premuto il pulsante **BOOT**, premere
**RST**, quindi rilasciare **BOOT**. Il caricamento inizia automaticamente non
appena il chip è in modalità download.

---

## 7. Flashing del filesystem (opzionale)

L'interfaccia web **non** è un file separato sul dispositivo — è compressa e
incorporata direttamente nel firmware (PROGMEM) da `scripts/gen_html_content.py`
al momento della compilazione. Un normale flash del firmware (`-t upload`)
include quindi già l'interfaccia web completa, e aprendo `http://<ip>/` non si
riceve mai un `404`.

La partizione LittleFS viene utilizzata solo per memorizzare la configurazione
degli elementi (`/config.json`). Su ESP32 / ESP32-S3 / ESP32-C3 il firmware
formatta questa partizione automaticamente al primo avvio (`LittleFS.begin(true)`)
— non è necessaria alcuna azione.

Sulle schede **ESP8266** LittleFS non viene formattato automaticamente. Flashare
una volta l'immagine del filesystem garantisce che la configurazione possa essere
salvata fin dal primo avvio:

```bash
pio run -e <env> -t uploadfs
```

Questa è l'unica situazione in cui `uploadfs` è necessario. I contenuti della
directory `data/` sono sorgenti usate solo al momento della compilazione e non
vengono letti dal firmware in fase di esecuzione.

---

## 8. Primo avvio — captive portal WiFi

Al primissimo accensione (o dopo un ripristino delle credenziali) il
dispositivo non riesce a unirsi a nessuna rete WiFi perché non ne è stata
configurata alcuna. Passa alla modalità access point e avvia un captive portal:

1. Il dispositivo apre un **access point WiFi aperto** denominato
   **`ESP32-Display`**.
2. Connettersi ad esso dal proprio telefono, laptop o tablet — nessuna
   password richiesta.
3. Una pagina del captive portal si apre automaticamente. Se non appare
   entro pochi secondi, aprire un browser e navigare su `http://192.168.4.1`.
4. Toccare **Configure WiFi**.
5. Selezionare la rete domestica/ufficio dall'elenco delle reti rilevate,
   inserire la password e toccare **Save**.
6. Il dispositivo si riavvia e si unisce alla rete WiFi.
7. L'OLED mostra l'indirizzo IP assegnato (ad es. `192.168.1.42`).

![OLED con l'IP del dispositivo dopo il primo avvio](../img/display/heltec-default.png)

---

## 9. Apertura dell'interfaccia Web

Una volta che il dispositivo ha un indirizzo IP (visibile sull'OLED), aprire
un browser web su qualsiasi dispositivo sulla stessa rete e navigare su:

```
http://<ip-from-oled>/
```

Aggiungere questo URL ai segnalibri — l'IP è in genere stabile se il router
assegna gli indirizzi tramite MAC.

---

## 10. Reimpostazione delle credenziali WiFi

Se è necessario spostare il dispositivo su una rete diversa o le credenziali
memorizzate non sono corrette, il modo più semplice per reimpostare è
**cancellare la partizione LittleFS** e ri-flashare sia il firmware che il
filesystem:

```bash
# Cancellare completamente il flash (sostituisce tutte le partizioni)
pio run -e <env> -t erase

# Quindi flashare firmware + filesystem da zero
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Dopo la cancellazione il dispositivo esegue nuovamente la configurazione
tramite captive portal al primo avvio.

Un ripristino WiFi tramite pulsante (tenere premuto FLASH/BOOT per 3 s
all'accensione) è pianificato per una release futura. Per ora, il metodo di
cancellazione e ri-flashing è l'approccio supportato.
