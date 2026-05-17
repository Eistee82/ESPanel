# Instalacja

[← Powrót do podręcznika polskiego](README.md)

## Spis treści

1. [Przegląd sprzętu](#1-przegl%C4%85d-sprz%C4%99tu)
2. [Obsługiwane płytki](#2-obs%C5%82ugiwane-p%C5%82ytki)
3. [Wymagania dotyczące oprogramowania](#3-wymagania-dotycz%C4%85ce-oprogramowania)
4. [Klonowanie repozytorium](#4-klonowanie-repozytorium)
5. [Kompilacja oprogramowania układowego](#5-kompilacja-oprogramowania-uk%C5%82adowego)
6. [Wgrywanie oprogramowania układowego](#6-wgrywanie-oprogramowania-uk%C5%82adowego)
7. [Wgrywanie systemu plików](#7-wgrywanie-systemu-plik%C3%B3w)
8. [Pierwsze uruchomienie — captive portal WiFi](#8-pierwsze-uruchomienie--captive-portal-wifi)
9. [Otwieranie interfejsu Web UI](#9-otwieranie-interfejsu-web-ui)
10. [Resetowanie danych logowania WiFi](#10-resetowanie-danych-logowania-wifi)

---

## 1. Przegląd sprzętu

ESP.IoT.Display działa na szerokiej gamie płytek deweloperskich z rodziny ESP32 wyposażonych
w monochromatyczny wyświetlacz OLED lub LCD. Wszystkie przypisania pinów specyficzne dla danej
płytki (SDA, SCL, RST, Vext) są ustawiane przez flagi kompilacji w `platformio.ini` —
kod źródłowy oprogramowania układowego jest niezależny od płytki.

Dwie platformy referencyjne przetestowane sprzętowo to:

- **TTGO LoRa32 v1** (ESP32, wbudowany SSD1306 128×64) — podstawowa płytka referencyjna
  do projektowania i produkcji.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, wbudowany SSD1306 128×64) — druga przetestowana
  platforma; obsługa RST oraz zasilania Vext dla wyświetlacza OLED jest zarządzana automatycznie
  przez oprogramowanie układowe.

Schematy wyprowadzeń sprzętu:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Obsługiwane płytki

Wszystkie 14 środowisk PlatformIO zdefiniowanych w `platformio.ini`:

| Płytka | Wyświetlacz | Środowisko PlatformIO | Uwagi |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Domyślne środowisko; główna płytka testowa |
| Płytka ESP32 dev | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | Generyczny esp32dev, SDA=21 SCL=22 |
| Płytka ESP32 dev | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Powszechny w tanich modułach OLED 1,3" |
| Płytka ESP32 dev | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Kompaktowy wyświetlacz 0,91" |
| Płytka ESP32-S3 dev | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | Włączony USB CDC; SDA=8 SCL=9 |
| Płytka ESP32-C3 dev | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | Rdzeń RISC-V; włączony USB CDC; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Starsza wersja ESP32; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST obsługiwane przez firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | Obecne radio LoRa; używany tylko wyświetlacz OLED |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; używany tylko wyświetlacz OLED |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | Wbudowany OLED; SDA=5 SCL=4 |
| Wemos D1 Mini + moduł | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + nakładka | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + nakładka OLED Wemos |
| Płytka ESP32 dev | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | Wyświetlacz SPI; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> Nowe płytki są mile widziane — zob. [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Wymagania dotyczące oprogramowania

| Narzędzie | Wersja | Wymagane do |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Kompilacji i wgrywania |
| VSCode + rozszerzenie PlatformIO | dowolna | Opcjonalna alternatywa graficzna dla PIO Core |
| Python | 3.11+ | Skryptów testowych i pomocniczych w `scripts/` |
| MinGW / GCC (Windows) | dowolna | Opcjonalne — natywne testy jednostkowe (`pio test -e native`) |

PlatformIO Core można zainstalować samodzielnie (bez wymaganego środowiska IDE):

```bash
pip install platformio
```

Alternatywnie zainstaluj rozszerzenie **PlatformIO IDE** w VSCode i korzystaj z wbudowanego
terminala do wykonywania wszystkich poleceń `pio`.

---

## 4. Klonowanie repozytorium

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Wszystkie kolejne polecenia zakładają, że katalog główny projektu jest bieżącym katalogiem roboczym.

---

## 5. Kompilacja oprogramowania układowego

Kompilacja wybranego środowiska:

```bash
pio run -e ttgo-lora32
```

Zastąp `ttgo-lora32` dowolnym środowiskiem z powyższej tabeli. Wynik kompilacji
(`.pio/build/<env>/firmware.bin`) zostanie utworzony automatycznie.

Aby skompilować wszystkie środowiska jednocześnie:

```bash
pio run
```

Domyślne środowisko (`ttgo-lora32`) jest kompilowane po uruchomieniu `pio run` bez
flagi `-e`.

---

## 6. Wgrywanie oprogramowania układowego

```bash
pio run -e <env> -t upload
```

**Windows** — jeśli PlatformIO nie wykryje portu COM automatycznie, podaj go jawnie:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — użyj ścieżki urządzenia:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**Płytki ESP32-S3** (np. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) mogą wymagać
ręcznego przejścia w tryb pobierania, jeśli układ automatycznego resetowania nie jest obecny:
przytrzymaj przycisk **BOOT**, naciśnij **RST**, a następnie zwolnij **BOOT**. Wgrywanie
rozpocznie się automatycznie po przejściu układu w tryb pobierania.

---

## 7. Wgrywanie systemu plików

Interfejs Web UI **nie** jest osobnym plikiem na urządzeniu — jest skompresowany i wbudowany
bezpośrednio w oprogramowanie układowe (PROGMEM) przez `scripts/gen_html_content.py` podczas
kompilacji. Zwykłe wgranie firmware (`-t upload`) zawiera zatem kompletny interfejs Web UI,
a otwarcie `http://<ip>/` nigdy nie zwraca błędu `404`.

Partycja LittleFS służy wyłącznie do przechowywania konfiguracji elementów (`/config.json`).
Na płytkach ESP32 / ESP32-S3 / ESP32-C3 firmware formatuje tę partycję automatycznie przy
pierwszym uruchomieniu (`LittleFS.begin(true)`) — żadna akcja nie jest wymagana.

Na płytkach **ESP8266** LittleFS nie jest formatowany automatycznie. Jednorazowe wgranie
obrazu systemu plików zapewnia możliwość zapisywania konfiguracji już od pierwszego
uruchomienia:

```bash
pio run -e <env> -t uploadfs
```

Jest to jedyna sytuacja, w której `uploadfs` jest wymagany. Zawartość katalogu `data/`
to wyłącznie źródła używane podczas kompilacji i nie jest odczytywana przez firmware
w czasie działania.

---

## 8. Pierwsze uruchomienie — captive portal WiFi

Przy pierwszym włączeniu zasilania (lub po zresetowaniu danych logowania) urządzenie nie może
połączyć się z żadną siecią WiFi, ponieważ żadna nie została jeszcze skonfigurowana. Przełącza się
w tryb punktu dostępowego i uruchamia captive portal:

1. Urządzenie otwiera **otwarty punkt dostępowy WiFi** o nazwie **`ESP32-Display`**.
2. Połącz się z nim ze swojego telefonu, laptopa lub tabletu — żadne hasło nie jest wymagane.
3. Strona captive portalu otwiera się automatycznie. Jeśli nie pojawi się w ciągu kilku
   sekund, otwórz przeglądarkę i przejdź pod adres `http://192.168.4.1`.
4. Naciśnij **Configure WiFi**.
5. Wybierz sieć domową lub biurową z listy skanowania, wprowadź hasło i naciśnij **Save**.
6. Urządzenie uruchamia się ponownie i łączy z siecią WiFi.
7. Na wyświetlaczu OLED pojawi się przypisany adres IP (np. `192.168.1.42`).

---

## 9. Otwieranie interfejsu Web UI

Po uzyskaniu przez urządzenie adresu IP (widocznego na wyświetlaczu OLED) otwórz przeglądarkę
internetową na dowolnym urządzeniu w tej samej sieci i przejdź pod adres:

```
http://<ip-z-oled>/
```

Dodaj ten adres URL do zakładek — adres IP jest zazwyczaj stały, jeśli router przypisuje
adresy na podstawie adresu MAC.

---

## 10. Resetowanie danych logowania WiFi

Jeśli chcesz przenieść urządzenie do innej sieci lub zapisane dane logowania są nieprawidłowe,
najprostszą metodą resetowania jest **skasowanie partycji LittleFS** i ponowne wgranie
oprogramowania układowego oraz systemu plików:

```bash
# Pełne skasowanie pamięci flash (zastępuje wszystkie partycje)
pio run -e <env> -t erase

# Następnie świeże wgranie firmware + systemu plików
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Po skasowaniu urządzenie ponownie przejdzie przez konfigurację captive portalu przy
pierwszym uruchomieniu.

Resetowanie WiFi za pomocą przycisku (przytrzymaj FLASH/BOOT przez 3 s przy włączaniu
zasilania) jest planowane w przyszłej wersji. Na razie jedyną obsługiwaną metodą jest
skasowanie i ponowne wgranie.
