# Installation

[← Zurück zum Benutzerhandbuch](README.md)

## Inhaltsverzeichnis

1. [Hardware-Übersicht](#1-hardware-übersicht)
2. [Unterstützte Boards](#2-unterstützte-boards)
3. [Software-Voraussetzungen](#3-software-voraussetzungen)
4. [Repository klonen](#4-repository-klonen)
5. [Firmware bauen](#5-firmware-bauen)
6. [Firmware flashen](#6-firmware-flashen)
7. [Dateisystem flashen](#7-dateisystem-flashen)
8. [Erster Start — WLAN-Captive-Portal](#8-erster-start--wlan-captive-portal)
9. [Web-Oberfläche öffnen](#9-web-oberfläche-öffnen)
10. [WLAN-Zugangsdaten zurücksetzen](#10-wlan-zugangsdaten-zurücksetzen)

---

## 1. Hardware-Übersicht

ESP.IoT.Display läuft auf einer Vielzahl von ESP32-Entwicklungsboards mit
angeschlossenem Monochrom-OLED oder -LCD. Alle boardspezifischen
Pin-Zuweisungen (SDA, SCL, RST, Vext) werden über `platformio.ini`-Build-Flags
gesetzt — der Firmware-Quellcode ist board-unabhängig.

Die zwei hardwaregetesteten Referenzplattformen sind:

- **TTGO LoRa32 v1** (ESP32, integriertes SSD1306 128×64) — primäres Entwicklungs-
  und Produktionsreferenzboard.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, integriertes SSD1306 128×64) — zweite
  getestete Plattform; RST und Vext-Stromversorgung für das OLED werden
  automatisch von der Firmware verwaltet.

Hardware-Pinout-Diagramme:

![TTGO LoRa32 Pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 Pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Unterstützte Boards

Alle 14 in `platformio.ini` definierten PlatformIO-Umgebungen:

| Board | Display | PlatformIO-Umgebung | Hinweise |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Standard-Umgebung; primäres Testboard |
| ESP32-Entwicklungsboard | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | Generisches esp32dev, SDA=21 SCL=22 |
| ESP32-Entwicklungsboard | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Verbreitet bei günstigen 1,3"-OLED-Modulen |
| ESP32-Entwicklungsboard | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Kompaktes 0,91"-Display |
| ESP32-S3-Entwicklungsboard | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC aktiviert; SDA=8 SCL=9 |
| ESP32-C3-Entwicklungsboard | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | RISC-V-Kern; USB CDC aktiviert; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Ältere ESP32-Revision; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST durch Firmware verwaltet |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | LoRa-Radio vorhanden; nur OLED genutzt |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; nur OLED genutzt |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | Integriertes OLED; SDA=5 SCL=4 |
| Wemos D1 Mini + Modul | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + Shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos-OLED-Shield |
| ESP32-Entwicklungsboard | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | SPI-Display; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> Weitere Boards sind willkommen — siehe [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Software-Voraussetzungen

| Werkzeug | Version | Benötigt für |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Bauen und Flashen |
| VSCode + PlatformIO-Extension | beliebig | Optionale GUI-Alternative zu PIO Core |
| Python | 3.11+ | Test- und Hilfsskripte in `scripts/` |
| MinGW / GCC (Windows) | beliebig | Optional — native Unit-Tests (`pio test -e native`) |

PlatformIO Core kann eigenständig installiert werden (kein IDE erforderlich):

```bash
pip install platformio
```

Alternativ installieren Sie die **PlatformIO IDE**-Extension in VSCode und
verwenden das integrierte Terminal für alle `pio`-Befehle.

---

## 4. Repository klonen

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Alle nachfolgenden Befehle setzen das Projektverzeichnis als Arbeitsverzeichnis voraus.

---

## 5. Firmware bauen

Eine bestimmte Umgebung bauen:

```bash
pio run -e ttgo-lora32
```

Ersetzen Sie `ttgo-lora32` durch eine beliebige Umgebung aus der obigen Tabelle.
Die Build-Ausgabe (`.pio/build/<env>/firmware.bin`) wird automatisch erstellt.

Alle Umgebungen auf einmal bauen:

```bash
pio run
```

Die Standard-Umgebung (`ttgo-lora32`) wird gebaut, wenn Sie `pio run` ohne
den `-e`-Parameter ausführen.

---

## 6. Firmware flashen

```bash
pio run -e <env> -t upload
```

**Windows** — falls PlatformIO den COM-Port nicht automatisch erkennt, geben
Sie ihn explizit an:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — verwenden Sie den Gerätepfad:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**ESP32-S3-Boards** (z. B. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) müssen
möglicherweise manuell in den Download-Modus versetzt werden, wenn kein
Auto-Reset-Schaltkreis vorhanden ist: Halten Sie die **BOOT**-Taste gedrückt,
drücken Sie kurz **RST** und lassen Sie dann **BOOT** los. Der Upload startet
automatisch, sobald sich der Chip im Download-Modus befindet.

---

## 7. Dateisystem flashen

Die Web-Oberfläche ist **keine** separate Datei auf dem Gerät — sie wird durch
`scripts/gen_html_content.py` komprimiert und direkt zur Build-Zeit in die
Firmware (PROGMEM) eingebettet. Ein normaler Firmware-Flash (`-t upload`)
enthält daher bereits die vollständige Web-Oberfläche, und das Öffnen von
`http://<ip>/` liefert niemals einen `404`.

Die LittleFS-Partition wird ausschließlich zum Speichern der
Element-Konfiguration (`/config.json`) verwendet. Auf ESP32 / ESP32-S3 /
ESP32-C3 formatiert die Firmware diese Partition automatisch beim ersten Start
(`LittleFS.begin(true)`) — kein manueller Schritt ist erforderlich.

Auf **ESP8266**-Boards wird LittleFS nicht automatisch formatiert. Das einmalige
Flashen eines Dateisystem-Images stellt sicher, dass die Konfiguration bereits
beim allerersten Start gespeichert werden kann:

```bash
pio run -e <env> -t uploadfs
```

Dies ist die einzige Situation, in der `uploadfs` erforderlich ist. Der Inhalt
des Verzeichnisses `data/` ist ausschließlich Build-Zeit-Quellmaterial und wird
von der Firmware zur Laufzeit nicht eingelesen.

---

## 8. Erster Start — WLAN-Captive-Portal

Beim allerersten Einschalten (oder nach dem Zurücksetzen der Zugangsdaten) kann
das Gerät keinem WLAN-Netzwerk beitreten, da noch keines konfiguriert wurde.
Es wechselt in den Access-Point-Modus und startet ein Captive-Portal:

1. Das Gerät öffnet einen **offenen WLAN-Access-Point** mit dem Namen **`ESP32-Display`**.
2. Verbinden Sie sich von Ihrem Smartphone, Laptop oder Tablet damit — kein Passwort erforderlich.
3. Die Captive-Portal-Seite öffnet sich automatisch. Falls sie nicht innerhalb weniger
   Sekunden erscheint, öffnen Sie einen Browser und navigieren zu `http://192.168.4.1`.
4. Tippen Sie auf **Configure WiFi**.
5. Wählen Sie Ihr Heim- oder Büronetzwerk aus der Scan-Liste, geben Sie das Passwort
   ein und tippen Sie auf **Save**.
6. Das Gerät startet neu und verbindet sich mit Ihrem WLAN-Netzwerk.
7. Das OLED zeigt die zugewiesene IP-Adresse an (z. B. `192.168.1.42`).

![OLED mit der Geräte-IP nach dem ersten Start](../img/display/heltec-default.png)

---

## 9. Web-Oberfläche öffnen

Sobald das Gerät eine IP-Adresse hat (auf dem OLED sichtbar), öffnen Sie einen
Webbrowser auf einem Gerät im selben Netzwerk und navigieren zu:

```
http://<ip-vom-oled>/
```

Speichern Sie diese URL als Lesezeichen — die IP ist in der Regel stabil,
wenn Ihr Router Adressen per MAC vergibt.

---

## 10. WLAN-Zugangsdaten zurücksetzen

Wenn Sie das Gerät in ein anderes Netzwerk umziehen müssen oder die
gespeicherten Zugangsdaten falsch sind, ist der einfachste Weg das
**Löschen der LittleFS-Partition** und das anschließende erneute Flashen
von Firmware und Dateisystem:

```bash
# Flash vollständig löschen (ersetzt alle Partitionen)
pio run -e <env> -t erase

# Anschließend Firmware + Dateisystem neu flashen
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Nach dem Löschen führt das Gerät erneut die Captive-Portal-Ersteinrichtung durch.

Ein tastenbasiertes WLAN-Reset (FLASH/BOOT beim Einschalten 3 s gedrückt halten)
ist für eine künftige Version geplant. Bis dahin ist die Methode „Löschen und
neu flashen" der unterstützte Weg.
