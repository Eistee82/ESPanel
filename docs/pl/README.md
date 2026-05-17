# ESP.IoT.Display — Podręcznik użytkownika (Polski)

[← Powrót do README repozytorium](../../README.md)

## Spis treści

1. [Instalacja](installation.md) — obsługiwane płytki, kompilacja, wgrywanie, pierwsze uruchomienie
2. [Przewodnik po interfejsie Web UI](webui.md) — szczegółowy opis wszystkich ekranów i elementów sterowania
3. [Dokumentacja API](api.md) — protokół REST + WebSocket z przykładami
4. [Dokumentacja elementów](elements.md) — wszystkie właściwości każdego typu elementu
5. [Przewodnik integracji](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Rozwiązywanie problemów](faq.md)

## Czym jest ESP.IoT.Display?

Konfigurowalny kontroler monochromatycznego wyświetlacza dla mikrokontrolerów ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266 z podłączonym wyświetlaczem OLED lub LCD. Konfiguracja zawartości wyświetlacza
odbywa się wyłącznie z poziomu przeglądarki internetowej — zmiana treści nie wymaga
ponownego wgrywania oprogramowania układowego. Dane na żywo można przesyłać z dowolnego systemu
zewnętrznego za pomocą interfejsu REST API lub WebSocket.

Główne funkcje:

- Obsługiwane wyświetlacze: SSD1306, SH1106, SH1107, SSD1309 (I2C) oraz PCD8544 / Nokia
  5110 (SPI)
- 14 gotowych profilów kompilacji PlatformIO dla popularnych płytek deweloperskich
- Układ oparty na elementach: tekst, wykres słupkowy, prostokąt, linia oraz ikona sygnału WiFi
- Pięć automatycznie aktualizowanych elementów systemowych (IP, RSSI, czas pracy, data/godzina, ikona WiFi)
- Trwała konfiguracja przechowywana w LittleFS — zachowywana po restartach i przerwach zasilania
- Konfiguracja WiFi przy pierwszym uruchomieniu przez captive portal — bez zakodowanych na stałe danych logowania
- Interfejs REST API z obsługą CORS, umożliwiający integrację z ioBroker, Home Assistant, Node-RED,
  skryptami Python i dowolnym systemem obsługującym żądania HTTP
- Punkt końcowy WebSocket dla przesyłania wartości z małymi opóźnieniami i dużą częstotliwością
- Podgląd na żywo z dokładnością co do piksela na kanwie w interfejsie Web UI, aktualizowany w czasie rzeczywistym

## Dostępne języki

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
🇵🇱 **Polski** (ten dokument) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Szybki start (30 sekund)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Tylko dla płytek ESP8266 — formatuje LittleFS, aby konfiguracja była trwała:
# pio run -e ttgo-lora32 -t uploadfs
```

Po pierwszym wgraniu oprogramowania połącz się z punktem dostępowym WiFi `ESP32-Display`
i skonfiguruj połączenie z siecią za pomocą captive portalu. Adres IP urządzenia zostanie
następnie wyświetlony na ekranie OLED; otwórz `http://<ip>/` w przeglądarce, aby rozpocząć
konfigurację wyświetlacza.

Pełną instrukcję instalacji, w tym obsługiwane płytki i schemat podłączenia wyświetlacza,
znajdziesz w dziale [Instalacja](installation.md).
