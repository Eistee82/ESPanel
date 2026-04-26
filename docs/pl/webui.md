# Przewodnik po interfejsie Web UI

[← Powrót do podręcznika polskiego](README.md)

## Spis treści

1. [Otwieranie interfejsu Web UI](#1-otwieranie-interfejsu-web-ui)
2. [Układ głównego ekranu](#2-uk%C5%82ad-g%C5%82%C3%B3wnego-ekranu)
3. [Lista elementów](#3-lista-element%C3%B3w)
4. [Kanwa podglądu na żywo](#4-kanwa-podgl%C4%85du-na-%C5%BCywo)
5. [Dodawanie elementu](#5-dodawanie-elementu)
6. [Edytowanie elementu](#6-edytowanie-elementu)
7. [Podsumowanie typów elementów](#7-podsumowanie-typ%C3%B3w-element%C3%B3w)
8. [Elementy systemowe](#8-elementy-systemowe)
9. [Zapisywanie konfiguracji](#9-zapisywanie-konfiguracji)
10. [Import i eksport](#10-import-i-eksport)
11. [Aktualizacje na żywo przez WebSocket](#11-aktualizacje-na-%C5%BCywo-przez-websocket)

---

## 1. Otwieranie interfejsu Web UI

Po połączeniu urządzenia z siecią WiFi wyświetlacz OLED pokazuje przypisany adres IP,
na przykład `192.168.1.42`. Otwórz dowolną nowoczesną przeglądarkę internetową na
dowolnym urządzeniu w tej samej sieci i przejdź pod adres:

```
http://192.168.1.42/
```

Interfejs Web UI ładuje się z PROGMEM (z samego oprogramowania układowego), dzięki czemu
jest zawsze zsynchronizowany z zainstalowaną wersją firmware. Połączenie z internetem
nie jest wymagane.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Układ głównego ekranu

Strona podzielona jest na cztery obszary:

- **Nagłówek** — wyświetla wersję oprogramowania układowego (pobieraną z `GET /api/info`)
  oraz wskaźnik stanu połączenia dla łącza WebSocket z urządzeniem.
- **Kanwa podglądu na żywo** — odwzorowanie fizycznego wyświetlacza OLED w skali 3×
  z dokładnością co do piksela, aktualizowane w czasie rzeczywistym. To, co widzisz
  na kanwie, jest dokładnie tym, co sprzęt aktualnie wyświetla.
- **Lista elementów** — tabela zawierająca wszystkie elementy na wyświetlaczu. Kolumny
  pokazują nazwę elementu, typ, pozycję (x, y) oraz bieżącą wartość lub stan. Kliknij
  dowolny wiersz, aby zaznaczyć i edytować dany element.
- **Przyciski akcji** — Add (utwórz nowy element), Save (zapisz bieżącą konfigurację
  do pamięci flash), Export (pobierz JSON), Import (wgraj JSON) oraz Delete (usuń
  zaznaczony element).

---

## 3. Lista elementów

Każdy wiersz na liście elementów reprezentuje jeden `DisplayElement`:

| Kolumna | Opis |
|---|---|
| Name | Unikalny ciąg identyfikacyjny (np. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line` lub `wifi_icon` |
| Position | Współrzędne x i y w pikselach wyświetlacza (punkt odniesienia w lewym górnym rogu) |
| Value / Status | Bieżąca wartość tekstowa dla elementów tekstowych; stopień wypełnienia dla pasków |

**Elementy systemowe** (nazwy z przedrostkiem `sys_`) są wyświetlane z ikoną kłódki.
Nie można ich trwale usunąć — jeśli zostaną usunięte przez API, są automatycznie
odtwarzane przy następnym restarcie przez `ensureSystemElements()`. Wszystkie pozostałe
elementy należą do użytkownika i można je swobodnie dodawać, edytować lub usuwać.

---

## 4. Kanwa podglądu na żywo

Kanwa podglądu na żywo renderuje zawartość wyświetlacza OLED w przeglądarce w skali 3×
(wyświetlacz 128×64 jest więc pokazywany jako kanwa 384×192 pikseli). Oprogramowanie
układowe przesyła aktualizacje bufora ramki do przeglądarki przez połączenie WebSocket
pod adresem `/ws` za każdym razem, gdy zmienia się zawartość wyświetlacza.

Ponieważ potok renderowania jest identyczny jak w sprzęcie, podgląd jest dokładny
co do piksela — uwzględniając metryki czcionki, poziom wypełnienia paska i nakładanie
się elementów. Nie istnieje żadne oddzielne renderowanie symulowane niezależne od urządzenia;
podgląd jest napędzany danymi na żywo ze sprzętu.

Jeśli połączenie WebSocket zostanie zerwane (restart urządzenia, przerwa w sieci),
kanwa wyświetli nakładkę „disconnected" i automatycznie ponowi połączenie.

---

## 5. Dodawanie elementu

1. Kliknij przycisk **Add** na pasku akcji.
2. Otworzy się okno dialogowe.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Wypełnij wymagane pola:
   - **Name** — unikalny ciąg identyfikacyjny. Bezpiecznymi wyborami są litery, cyfry,
     myślniki i znaki podkreślenia. Nazwa jest używana jako segment ścieżki URL w
     wywołaniach REST (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — wybierz jeden z typów: `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — lewy górny róg elementu w pikselach wyświetlacza. Punkt (0, 0) to
     lewy górny róg wyświetlacza.
   - **Pola specyficzne dla typu** — pojawiają się po wybraniu typu (np. rozmiar czcionki,
     szerokość/wysokość, kierunek).
4. Kliknij **Create**. Element zostanie wysłany do `POST /api/elements`, pojawi się
   natychmiast na liście elementów i będzie widoczny na kanwie podglądu na żywo.

Element jest również automatycznie zapisywany do LittleFS po utworzeniu przez okno
dialogowe (oprogramowanie układowe wywołuje `config.save()` przy `POST /api/elements`).

---

## 6. Edytowanie elementu

**Za pomocą panelu właściwości:**

1. Kliknij wiersz elementu na liście elementów, aby go zaznaczyć.
2. Panel właściwości otworzy się po prawej stronie (lub w oknie modalnym na wąskich ekranach).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Zmień dowolną wartość właściwości. Każda zmiana jest natychmiast wysyłana do
   `PUT /api/elements/<name>` i odzwierciedlana na kanwie podglądu na żywo bez
   przeładowania strony.

**Za pomocą przeciągania i upuszczania na kanwie:**

1. Kliknij element na kanwie podglądu, aby go zaznaczyć.
2. Przeciągnij go na nową pozycję. Wartości x/y w panelu właściwości aktualizują się
   podczas przeciągania, a fizyczny wyświetlacz OLED aktualizuje się w czasie rzeczywistym.
3. Zwolnij, aby zatwierdzić nową pozycję. Oprogramowanie układowe automatycznie
   zapisuje zmianę do LittleFS.

---

## 7. Podsumowanie typów elementów

| Typ | Przeznaczenie |
|---|---|
| `text` | Renderowanie ciągu znaków przy użyciu jednej z pięciu wbudowanych czcionek bitmapowych |
| `bar` | Poziomy lub pionowy pasek postępu / poziomu |
| `rect` | Wypełniony lub obrysowany prostokąt, opcjonalnie z zaokrąglonymi rogami |
| `line` | Pozioma lub pionowa linia o stałej długości |
| `wifi_icon` | Automatycznie skalowany symbol sygnału WiFi sterowany przez bieżące RSSI |

Pełny wykaz właściwości każdego typu znajdziesz w [Dokumentacji elementów](elements.md).

---

## 8. Elementy systemowe

Elementy systemowe są tworzone automatycznie przy pierwszym uruchomieniu i odtwarzane,
jeśli brakuje. Ich nazwy są zarezerwowane; nie należy ich używać dla elementów użytkownika.

| Nazwa | Typ | Domyślna pozycja | Opis |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Bieżący adres IP urządzenia |
| `sys_rssi` | `text` | x=0, y=12 | Siła sygnału WiFi, np. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Czas upływający od ostatniego restartu, np. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Bieżąca data i godzina z NTP, sformatowane za pomocą strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Ikona siły sygnału WiFi (symbol czterech kresek) |

Element `sys_datetime` używa właściwości `format` (domyślnie: `"%H:%M %d.%m."`)
do kontrolowania sposobu renderowania daty i godziny. Format możesz zmienić w panelu
właściwości, używając dowolnych dyrektyw strftime, na przykład:

- `"%H:%M"` — tylko godziny i minuty
- `"%d.%m.%Y"` — dzień/miesiąc/rok
- `"%a %H:%M"` — skrócona nazwa dnia tygodnia + godzina

---

## 9. Zapisywanie konfiguracji

Zmiany wprowadzone przez **panel właściwości** i **przeciąganie i upuszczanie** są
natychmiast wysyłane do oprogramowania układowego przez REST i mają efekt na fizycznym
wyświetlaczu OLED bez konieczności zapisywania. Są one jednak również automatycznie
zapisywane do LittleFS przez oprogramowanie układowe przy każdym wywołaniu `PUT`.

Zmiany przesyłane bezpośrednio przez **WebSocket** (np. z zewnętrznego skryptu)
aktualizują wartości elementów w pamięci i wyświetlacz w czasie rzeczywistym, ale
**nie** są automatycznie zapisywane do pamięci flash. Wywołaj `POST /api/save`
(lub kliknij przycisk **Save** w interfejsie Web UI) po serii aktualizacji wartości
przez WebSocket, jeśli chcesz, aby przeżyły restart.

Przycisk Save w interfejsie Web UI wywołuje `POST /api/save` i wyświetla potwierdzenie
po otrzymaniu odpowiedzi od oprogramowania układowego.

---

## 10. Import i eksport

### Eksport

Kliknij **Export**, aby pobrać bieżącą listę elementów jako plik JSON. Plik zawiera
pełny serializowany stan każdego elementu (łącznie z elementami systemowymi).
Przykład:

```json
[
  {
    "name": "sys_ip",
    "type": "text",
    "x": 0,
    "y": 0,
    "visible": true,
    "isSystem": true,
    "fontSize": "small",
    "value": "192.168.1.42",
    "align": "left"
  },
  {
    "name": "temp",
    "type": "text",
    "x": 0,
    "y": 50,
    "visible": true,
    "isSystem": false,
    "fontSize": "medium",
    "value": "21.5 °C",
    "align": "left"
  }
]
```

### Import

Kliknij **Import** i wybierz wcześniej wyeksportowany plik JSON. Operacja importu
wywołuje `POST /api/import`, która:

1. Usuwa wszystkie bieżące elementy z pamięci.
2. Ładuje elementy z przesłanego pliku JSON.
3. Wywołuje `ensureSystemElements()`, aby ponownie dodać brakujące elementy systemowe.
4. Zapisuje wynik do LittleFS.

**Uwaga:** Import zastępuje wszystkie bieżące elementy. Przed importem wykonaj eksport,
jeśli chcesz mieć kopię zapasową. Elementy systemowe są zawsze odtwarzane, nawet jeśli
nie ma ich w pliku importu, dzięki czemu wyświetlacz pozostaje funkcjonalny.

---

## 11. Aktualizacje na żywo przez WebSocket

Interfejs Web UI utrzymuje trwałe połączenie WebSocket z `ws://<ip>/ws`. Ten sam punkt
końcowy jest dostępny dla aplikacji zewnętrznych do przesyłania wartości z dużą
częstotliwością bez narzutu HTTP.

Przeglądarka używa WebSocket do:

- Odbierania aktualizacji wyświetlacza na żywo (dane pikselowe przesyłane z urządzenia).
- Wyświetlania wskaźnika stanu połączenia w nagłówku (zielona kropka = połączono,
  czerwona kropka = ponowne łączenie).
- Opcjonalnego wysyłania aktualizacji elementów z panelu właściwości, gdy ważne jest
  małe opóźnienie.

Zewnętrzny kod może połączyć się z tym samym WebSocket:

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Update element "temp" to a new value
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update accepted");
  if (msg.error) console.error("Error:", msg.error);
};
```

Oprogramowanie układowe odpowiada na każdą przychodzącą wiadomość z `{"ok":true}`
w przypadku sukcesu lub `{"error":"<reason>"}` w przypadku błędu. Pełny protokół
wiadomości znajdziesz w [Dokumentacja API — WebSocket](api.md#12-websocket).
