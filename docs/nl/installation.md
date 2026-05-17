# Installatie

[← Terug naar de Nederlandse handleiding](README.md)

## Inhoudsopgave

1. [Hardwareoverzicht](#1-hardwareoverzicht)
2. [Ondersteunde boards](#2-ondersteunde-boards)
3. [Softwarevereisten](#3-softwarevereisten)
4. [De repository klonen](#4-de-repository-klonen)
5. [De firmware bouwen](#5-de-firmware-bouwen)
6. [De firmware flashen](#6-de-firmware-flashen)
7. [Het bestandssysteem flashen](#7-het-bestandssysteem-flashen)
8. [Eerste opstart — WiFi captive portal](#8-eerste-opstart--wifi-captive-portal)
9. [De web UI openen](#9-de-web-ui-openen)
10. [WiFi-inloggegevens resetten](#10-wifi-inloggegevens-resetten)

---

## 1. Hardwareoverzicht

ESP.IoT.Display werkt op een breed scala aan ESP32-familie ontwikkelborden met
een monochrome OLED of LCD. Alle boardspecifieke pinoewijzingen (SDA, SCL,
RST, Vext) worden ingesteld via `platformio.ini` build flags — de firmwarebron is
boardonafhankelijk.

De twee in hardware geteste referentieplatforms zijn:

- **TTGO LoRa32 v1** (ESP32, ingebouwde SSD1306 128×64) — het primaire ontwikkelings- en
  productiereferencebord.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, ingebouwde SSD1306 128×64) — het tweede geteste
  platform; RST- en Vext-voedingsbeheer voor de OLED worden automatisch door de firmware
  afgehandeld.

Hardwarepinout-diagrammen:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Ondersteunde boards

Alle 14 PlatformIO-omgevingen gedefinieerd in `platformio.ini`:

| Board | Scherm | PlatformIO env | Opmerkingen |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Standaardomgeving; primair testbord |
| ESP32 dev board | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | Generiek esp32dev, SDA=21 SCL=22 |
| ESP32 dev board | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Gebruikelijk op goedkope 1,3" OLED-modules |
| ESP32 dev board | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | 0,91" compact scherm |
| ESP32-S3 dev board | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC ingeschakeld; SDA=8 SCL=9 |
| ESP32-C3 dev board | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | RISC-V kern; USB CDC ingeschakeld; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Oudere ESP32-revisie; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST afgehandeld door firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | LoRa-radio aanwezig; alleen OLED gebruikt |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; alleen OLED gebruikt |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | Ingebouwde OLED; SDA=5 SCL=4 |
| Wemos D1 Mini + module | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos OLED-shield |
| ESP32 dev board | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | SPI-scherm; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> Meer boards zijn welkom — zie [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Softwarevereisten

| Hulpmiddel | Versie | Vereist voor |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Bouwen en flashen |
| VSCode + PlatformIO-extensie | elke | Optioneel grafisch alternatief voor PIO Core |
| Python | 3.11+ | Testscripts en hulpscripts in `scripts/` |
| MinGW / GCC (Windows) | elke | Optioneel — native unit tests (`pio test -e native`) |

PlatformIO Core kan zelfstandig worden geïnstalleerd (geen IDE vereist):

```bash
pip install platformio
```

Of installeer de **PlatformIO IDE**-extensie in VSCode en gebruik de ingebouwde
terminal voor alle `pio`-opdrachten.

---

## 4. De repository klonen

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Alle volgende opdrachten gaan ervan uit dat de projectroot de werkdirectory is.

---

## 5. De firmware bouwen

Bouw een specifieke omgeving:

```bash
pio run -e ttgo-lora32
```

Vervang `ttgo-lora32` door een omgeving uit de bovenstaande tabel. De build-uitvoer
(`.pio/build/<env>/firmware.bin`) wordt automatisch aangemaakt.

Alle omgevingen tegelijk bouwen:

```bash
pio run
```

De standaardomgeving (`ttgo-lora32`) wordt gebouwd wanneer u `pio run` uitvoert zonder
de vlag `-e`.

---

## 6. De firmware flashen

```bash
pio run -e <env> -t upload
```

**Windows** — als PlatformIO de COM-poort niet automatisch detecteert, geef deze dan
expliciet op:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — gebruik het apparaatpad:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**ESP32-S3-boards** (bijv. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) moeten
mogelijk handmatig in downloadmodus worden gezet als het automatische resetcircuit niet
aanwezig is: houd de **BOOT**-knop ingedrukt, druk kort op **RST** en laat vervolgens
**BOOT** los. Het uploaden start automatisch zodra de chip in downloadmodus staat.

---

## 7. Het bestandssysteem flashen

De web UI is **geen** afzonderlijk bestand op het apparaat — hij wordt gecomprimeerd en
direct in de firmware ingebed (PROGMEM) door `scripts/gen_html_content.py` tijdens het
bouwen. Een normale firmware-flash (`-t upload`) bevat daardoor al de volledige web UI, en
`http://<ip>/` geeft nooit een `404` terug.

De LittleFS-partitie wordt uitsluitend gebruikt om de elementconfiguratie (`/config.json`)
op te slaan. Op ESP32 / ESP32-S3 / ESP32-C3 formatteert de firmware deze partitie
automatisch bij de eerste opstart (`LittleFS.begin(true)`) — er is geen actie vereist.

Op **ESP8266**-boards wordt LittleFS niet automatisch geformatteerd. Het eenmalig flashen
van een bestandssysteemimage zorgt ervoor dat de configuratie al vanaf de allereerste
opstart kan worden opgeslagen:

```bash
pio run -e <env> -t uploadfs
```

Dit is de enige situatie waarin `uploadfs` vereist is. De inhoud van de map `data/` zijn
alleen bronbestanden voor het bouwen en worden niet door de firmware gelezen tijdens
uitvoering.

---

## 8. Eerste opstart — WiFi captive portal

Bij de allereerste inschakeling (of na een reset van de inloggegevens) kan het apparaat
geen WiFi-netwerk verbinden omdat er nog geen is geconfigureerd. Het schakelt terug naar
een access-point-modus en start een captive portal:

1. Het apparaat opent een **open WiFi-toegangspunt** met de naam **`ESP32-Display`**.
2. Maak er verbinding mee via uw telefoon, laptop of tablet — geen wachtwoord vereist.
3. Een captive-portalpagina verschijnt automatisch. Als deze niet binnen enkele seconden
   verschijnt, open dan een browser en ga naar `http://192.168.4.1`.
4. Tik op **Configure WiFi**.
5. Selecteer uw thuis- of kantoornetwerk uit de scanlijst, voer het wachtwoord in en
   tik op **Save**.
6. Het apparaat start opnieuw op en maakt verbinding met uw WiFi-netwerk.
7. De OLED toont het toegewezen IP-adres (bijv. `192.168.1.42`).

![OLED met het IP-adres van het apparaat na de eerste opstart](../img/display/heltec-default.png)

---

## 9. De web UI openen

Zodra het apparaat een IP-adres heeft (zichtbaar op de OLED), opent u een webbrowser
op een apparaat in hetzelfde netwerk en navigeert u naar:

```
http://<ip-van-oled>/
```

Sla deze URL op als bladwijzer — het IP-adres is doorgaans stabiel als uw router
adressen op basis van MAC-adres toekent.

---

## 10. WiFi-inloggegevens resetten

Als u het apparaat naar een ander netwerk wilt verplaatsen of de opgeslagen
inloggegevens onjuist zijn, is de eenvoudigste reset het **wissen van de
LittleFS-partitie** en vervolgens zowel firmware als bestandssysteem opnieuw flashen:

```bash
# Flash volledig wissen (vervangt alle partities)
pio run -e <env> -t erase

# Daarna firmware + bestandssysteem opnieuw flashen
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Na het wissen voert het apparaat opnieuw de captive-portal-instelling van de eerste
opstart uit.

Een op een knop gebaseerde WiFi-reset (houd FLASH/BOOT 3 s ingedrukt bij inschakeling)
is gepland voor een toekomstige release. Vooralsnog is de methode wissen-en-opnieuw-flashen
de ondersteunde aanpak.
