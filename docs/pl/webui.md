# Przewodnik po interfejsie Web UI

[← Powrót do podręcznika polskiego](README.md)

> Interfejs Web UI jest w języku niemieckim. Niniejszy przewodnik podaje niemiecką etykietę
> każdego elementu sterowania wraz z jego znaczeniem, dzięki czemu korzystanie z UI
> jest możliwe niezależnie od języka, którym czytasz.

## Spis treści

1. [Otwieranie interfejsu Web UI](#1-otwieranie-interfejsu-web-ui)
2. [Układ strony](#2-uk%C5%82ad-strony)
3. [Kanwa podglądu na żywo](#3-kanwa-podgl%C4%85du-na-%C5%BCywo)
4. [Dodawanie elementu](#4-dodawanie-elementu)
5. [Zaznaczanie i edytowanie elementu](#5-zaznaczanie-i-edytowanie-elementu)
6. [Typy elementów](#6-typy-element%C3%B3w)
7. [Elementy systemowe](#7-elementy-systemowe)
8. [Okno dialogowe Ustawienia](#8-okno-dialogowe-ustawienia)
9. [Zapisywanie, eksport i import](#9-zapisywanie-eksport-i-import)
10. [Wbudowany tester API](#10-wbudowany-tester-api)
11. [Tryb pełnoekranowy](#11-tryb-pe%C5%82noekranowy)

---

## 1. Otwieranie interfejsu Web UI

Po połączeniu urządzenia z siecią WiFi wyświetlacz OLED pokazuje przypisany adres IP,
na przykład `192.168.1.42`. Otwórz dowolną przeglądarkę na dowolnym urządzeniu w tej
samej sieci i przejdź pod adres:

```
http://192.168.1.42/
```

Strona jest wbudowana bezpośrednio w oprogramowanie układowe (PROGMEM), dzięki czemu
zawsze odpowiada zainstalowanej wersji firmware i nie wymaga połączenia z internetem.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Układ strony

Strona podzielona jest na trzy obszary:

- **Nagłówek** — tytuł `ESP32 Display Controller` z numerem wersji firmware i nazwą
  płytki obok (np. `v1.0.0 / heltec-wifi-kit-32-v3`), a następnie pięć przycisków:
  **Vollbild** (pełny ekran), **Export**, **Import**, **Einstellungen** (ustawienia)
  i **Speichern** (zapisz).
- **Panel kanwy** (środek) — podgląd na żywo, pięć przycisków tworzenia elementów
  poniżej oraz wbudowany tester API poniżej tych przycisków.
- **Panel elementu** (po prawej, z nagłówkiem **Element**) — lista rozwijana do wyboru
  elementu oraz formularz właściwości wybranego elementu.

---

## 3. Kanwa podglądu na żywo

Kanwa odzwierciedla wyświetlacz OLED w skali 4× (wyświetlacz 128×64 jest pokazywany
jako 512×256 px). Przeglądarka odpytuje `GET /api/display` około dwa razy na sekundę
i przerysowuje kanwę, dzięki czemu podgląd odzwierciedla sprzęt z opóźnieniem około
pół sekundy. Piksele są rysowane cyjanowo na czarnym tle — ta sama treść, którą
fizyczny wyświetlacz OLED aktualnie pokazuje.

Na kanwie możesz pracować bezpośrednio:

- **Kliknij** element, aby go zaznaczyć — czerwona ramka oznacza zaznaczenie.
- **Przeciągnij** zaznaczony element, aby go przesunąć. Po zwolnieniu nowa pozycja
  jest wysyłana do urządzenia przez `PUT /api/elements/<name>` i zapisywana do pamięci flash.
- **Kliknij puste miejsce**, aby anulować zaznaczenie.

![Live preview canvas](../img/webui/04-canvas-preview.png)

---

## 4. Dodawanie elementu

Pięć przycisków poniżej kanwy tworzy elementy — po jednym na typ:

| Przycisk | Tworzy |
|---|---|
| **+ Text** | element tekstowy |
| **+ Balken** | element paskowy (wykres słupkowy) |
| **+ Rechteck** | element prostokąta |
| **+ Linie** | element linii |
| **+ WiFi Icon** | element ikony sygnału WiFi |

Kliknij przycisk; przeglądarka poprosi o podanie nazwy (`Name des Elements:`). Wprowadź
unikalną nazwę i potwierdź. Element zostaje utworzony przez `POST /api/elements` z
domyślnymi właściwościami, zapisany do pamięci flash, umieszczony na pozycji (10, 10)
i od razu zaznaczony, aby można go było edytować.

Nazwy elementów muszą być unikalne — ponowne użycie nazwy powoduje wyświetlenie błędu.
Oprogramowanie układowe obsługuje co najwyżej 20 elementów łącznie, w tym 5 elementów
systemowych.

---

## 5. Zaznaczanie i edytowanie elementu

Zaznacz element na jeden z dwóch sposobów:

- wybierz go z listy rozwijanej **Element** na górze prawego panelu, lub
- kliknij go na kanwie.

Następnie pojawi się formularz właściwości:

- **Name**, **Typ** (typ) — tylko do odczytu.
- **X**, **Y** — pozycja w pikselach wyświetlacza; (0, 0) to lewy górny róg.
- **Sichtbar** (widoczny) — odznacz, aby ukryć element bez jego usuwania.
- **Pola specyficzne dla typu** — zob. [sekcja 6](#6-typy-element%C3%B3w).
- **Loeschen** (usuń) — usuwa element po potwierdzeniu.

Każda zmiana jest natychmiast wysyłana jako `PUT /api/elements/<name>` i zapisywana do
pamięci flash; kanwa odzwierciedla zmianę przy następnym odpytaniu. Nie ma osobnego
kroku „zastosuj".

![Element property form](../img/webui/02-element-editor.png)

---

## 6. Typy elementów

Formularz właściwości wyświetla różne pola w zależności od typu elementu:

| Typ | Pola formularza właściwości (etykieta niemiecka — znaczenie) |
|---|---|
| `text` | **Schriftgroesse** (rozmiar czcionki: tiny / small / medium / large / xlarge), **Ausrichtung** (wyrównanie: Links / Mitte / Rechts), **Wert** (wartość tekstowa), **Datumsformat** (format strftime — widoczny dla `sys_datetime`) |
| `bar` | **Breite** (szerokość), **Hoehe** (wysokość), **Richtung** (kierunek: horizontal / vertical), **Wert (0-1)** (poziom wypełnienia) |
| `rect` | **Breite** (szerokość), **Hoehe** (wysokość), **Gefuellt** (wypełniony), **Eckenradius** (promień narożników) |
| `line` | **Laenge** (długość), **Richtung** (kierunek) |
| `wifi_icon` | **Breite** (szerokość), **Hoehe** (wysokość) |

Pełny wykaz właściwości, wartości domyślnych i dozwolonych wartości znajdziesz w
[Dokumentacji elementów](elements.md).

---

## 7. Elementy systemowe

Elementy systemowe są tworzone automatycznie przy pierwszym uruchomieniu i odtwarzane,
jeśli brakuje. Ich nazwy są zarezerwowane; nie należy ich używać dla elementów
użytkownika.

| Nazwa | Typ | Domyślna pozycja | Opis |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Bieżący adres IP urządzenia |
| `sys_rssi` | `text` | x=0, y=12 | Siła sygnału WiFi, np. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Czas upływający od ostatniego restartu, np. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Bieżąca data i godzina z NTP, sformatowane za pomocą strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Ikona siły sygnału WiFi |

Element `sys_datetime` używa właściwości `format` (domyślnie: `"%H:%M %d.%m."`)
do kontrolowania sposobu renderowania daty i godziny. Format możesz zmienić w
formularzu właściwości (pole **Datumsformat**), używając dowolnych dyrektyw strftime,
na przykład:

- `"%H:%M"` — tylko godziny i minuty
- `"%d.%m.%Y"` — dzień/miesiąc/rok
- `"%a %H:%M"` — skrócona nazwa dnia tygodnia + godzina

Elementy systemowe pojawiają się na liście rozwijanej **Element** z sufiksem `(System)`.
Można je przenosić lub ukrywać, ale jeśli zostaną usunięte, są odtwarzane na domyślnych
pozycjach przy następnym restarcie.

---

## 8. Okno dialogowe Ustawienia

Przycisk **Einstellungen** otwiera małe okno dialogowe pokazujące:

- **serwer NTP** używany do synchronizacji czasu (`pool.ntp.org`, stały w oprogramowaniu
  układowym), oraz
- informację o zmianie danych logowania WiFi.

Zamknij je przyciskiem **Schliessen**. Aby faktycznie zresetować zapisane dane logowania
WiFi, postępuj zgodnie z instrukcją [Instalacja → Resetowanie danych logowania WiFi](installation.md#10-resetowanie-danych-logowania-wifi).

---

## 9. Zapisywanie, eksport i import

- **Speichern** (zapisz) — wywołuje `POST /api/save`; przycisk chwilowo wyświetla
  `Gespeichert!`. Zmiany wprowadzone przez formularz właściwości i przez przeciąganie
  na kanwie są *już* zapisywane automatycznie — każde `PUT` jest utrwalane do pamięci flash.
  Jawne zapisanie jest przydatne głównie po aktualizacjach tylko wartości przesyłanych
  z zewnątrz (`POST /api/value/<name>` lub punkt końcowy WebSocket), które nie są
  zapisywane automatycznie.
- **Export** — pobiera pełną listę elementów jako plik JSON (`esp32_display_config.json`).
- **Import** — wybierz wcześniej wyeksportowany plik JSON. Po potwierdzeniu zastępuje
  wszystkie elementy przez `POST /api/import`; brakujące elementy systemowe są
  odtwarzane automatycznie.

---

## 10. Wbudowany tester API

Poniżej kanwy strona wyświetla listę punktów końcowych REST urządzenia wraz z
kontrolkami „wypróbuj" na żywo — można wysłać żądanie i zobaczyć odpowiedź bez
żadnego zewnętrznego narzędzia. Sekcja ogólna (**Allgemeine API Endpoints**) obejmuje
`GET /api/elements`, `POST /api/elements` i `POST /api/save`. Gdy element jest
zaznaczony, sekcja specyficzna dla elementu dodaje `POST /api/value/<name>`,
`PUT /api/elements/<name>` i `DELETE /api/elements/<name>` dla tego elementu.

Pole **ioBroker Blockly Tipp** pokazuje dokładne żądanie HTTP POST potrzebne do
przesłania wartości z ioBroker.

![Built-in API tester](../img/webui/03-api-tester.png)

Pełny protokół opisano w [Dokumentacji API](api.md); gotowe konfiguracje dla systemów
automatyki domowej znajdziesz w [Przewodniku integracji](integration.md).

---

## 11. Tryb pełnoekranowy

Przycisk **Vollbild** ukrywa nagłówek, przyciski tworzenia elementów i panel właściwości
oraz skaluje kanwę tak, aby wypełniała okno — przydatne, gdy przeglądarka sama służy
jako wyświetlacz. Przycisk **Zurueck** (wróć) w rogu umożliwia wyjście z trybu
pełnoekranowego. Dodanie `?fullscreen` do adresu URL
(`http://192.168.1.42/?fullscreen`) otwiera stronę bezpośrednio w trybie
pełnoekranowym.
