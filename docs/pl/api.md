# Dokumentacja API

[← Powrót do podręcznika polskiego](README.md)

## Spis treści

1. [Przegląd](#1-przegl%C4%85d)
2. [Uwierzytelnianie](#2-uwierzytelnianie)
3. [GET /api/info](#3-get-apiinfo)
4. [GET /api/elements](#4-get-apielements)
5. [POST /api/elements](#5-post-apielements)
6. [PUT /api/elements/\<name\>](#6-put-apielementsname)
7. [DELETE /api/elements/\<name\>](#7-delete-apielementsname)
8. [POST /api/value/\<name\>](#8-post-apivaluename)
9. [POST /api/import](#9-post-apiimport)
10. [POST /api/save](#10-post-apisave)
11. [GET /api/display](#11-get-apidisplay)
12. [WebSocket](#12-websocket)
13. [Przykłady integracji](#13-przyk%C5%82ady-integracji)

---

## 1. Przegląd

Wszystkie punkty końcowe REST są serwowane na **porcie 80** pod adresem:

```
http://<device-ip>/api/
```

- **Typ zawartości:** wszystkie ciała żądań i odpowiedzi mają typ `application/json`,
  o ile nie zaznaczono inaczej.
- **CORS:** dozwolone są wszystkie źródła (`Access-Control-Allow-Origin: *`). Żądania
  wstępne CORS `OPTIONS` są obsługiwane automatycznie i zwracają `204 No Content`.
- **Brak HTTPS / TLS:** oprogramowanie układowe działa na zwykłym HTTP. Używaj go
  wyłącznie w zaufanych sieciach lokalnych. Zob. [Bezpieczeństwo](#2-uwierzytelnianie) poniżej.

---

## 2. Uwierzytelnianie

W bieżącej wersji oprogramowania układowego nie ma mechanizmu uwierzytelniania. Każde
urządzenie w tej samej sieci może odczytywać i modyfikować konfigurację wyświetlacza.
**Nie** udostępniaj urządzenia bezpośrednio w Internecie.

Zob. [../../SECURITY.md](../../SECURITY.md), aby zapoznać się z polityką bezpieczeństwa
projektu i danymi kontaktowymi do odpowiedzialnego ujawniania luk.

---

## 3. GET /api/info

Zwraca wersję oprogramowania układowego i metadane sprzętu wyświetlacza.

**Żądanie**

```bash
curl http://192.168.1.42/api/info
```

**Odpowiedź — 200 OK**

```json
{
  "version": "1.0.0",
  "buildDate": "2025-04-20",
  "board": "ttgo-lora32",
  "width": 128,
  "height": 64,
  "displayDriver": "SSD1306",
  "bufferSize": 1024
}
```

| Pole | Typ | Opis |
|---|---|---|
| `version` | string | Wersja oprogramowania układowego z `version.h` |
| `buildDate` | string | Data kompilacji z `version.h` |
| `board` | string | Nazwa środowiska PlatformIO, ustawiona przez flagę kompilacji `FIRMWARE_BOARD` |
| `width` | number | Szerokość wyświetlacza w pikselach |
| `height` | number | Wysokość wyświetlacza w pikselach |
| `displayDriver` | string | Nazwa sterownika U8g2 (np. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Rozmiar surowego bufora ramki w bajtach (`width × height / 8`) |

---

## 4. GET /api/elements

Zwraca pełną listę wszystkich elementów aktualnie znajdujących się w pamięci.

**Żądanie**

```bash
curl http://192.168.1.42/api/elements
```

**Odpowiedź — 200 OK**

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
    "name": "sys_wifi",
    "type": "wifi_icon",
    "x": 114,
    "y": 0,
    "visible": true,
    "isSystem": true,
    "width": 14,
    "height": 12
  },
  {
    "name": "temp",
    "type": "bar",
    "x": 0,
    "y": 55,
    "visible": true,
    "isSystem": false,
    "width": 100,
    "height": 6,
    "direction": "horizontal",
    "value": 0.65
  }
]
```

Tablica zawsze zawiera wszystkie elementy, łącznie z elementami systemowymi. Kolejność
odpowiada wewnętrznemu wektorowi elementów (kolejność wstawiania, z elementami systemowymi
dodawanymi przez `ensureSystemElements()` na końcu, jeśli nie są jeszcze obecne).

---

## 5. POST /api/elements

Tworzenie nowego elementu.

**Żądanie**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Schemat ciała żądania**

`name` i `type` są zawsze wymagane. Dodatkowe pola zależą od typu elementu
(zob. [Dokumentacja elementów](elements.md) — domyślne wartości i dozwolone wartości dla
każdego typu). Pominięte pola opcjonalne używają wartości domyślnych oprogramowania
układowego.

**Odpowiedzi**

| Status | Znaczenie |
|---|---|
| 201 Created | Element utworzony. Ciało odpowiedzi: pełny JSON elementu (taki sam jak pozycja z GET /api/elements). |
| 400 Bad Request | Brak `name` lub `type`, lub nieparsowany JSON. |
| 409 Conflict | Element o tej nazwie już istnieje. |
| 507 Insufficient Storage | Lista elementów osiągnęła limit `MAX_ELEMENTS` (20). |

**Przykład — tworzenie elementu paskowego**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{
    "name": "progress",
    "type": "bar",
    "x": 10,
    "y": 55,
    "width": 108,
    "height": 6,
    "direction": "horizontal",
    "value": 0.0
  }'
```

---

## 6. PUT /api/elements/\<name\>

Aktualizacja jednej lub więcej właściwości istniejącego elementu. Element jest
identyfikowany przez swoją nazwę w ścieżce URL.

**Kodowanie URL:** spacje w nazwach elementów muszą być zakodowane jako `%20`.
Nazwy alfanumeryczne (np. `temp`, `sys_ip`) nie wymagają kodowania.

**Żądanie**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Aktualizowane są tylko pola podane w ciele żądania; wszystkie pozostałe właściwości
pozostają bez zmian.

**Odpowiedzi**

| Status | Znaczenie |
|---|---|
| 200 OK | Aktualizacja zastosowana. Ciało odpowiedzi: pełny zaktualizowany JSON elementu. |
| 400 Bad Request | Nieparsowany JSON w ciele żądania. |
| 404 Not Found | Nie istnieje element o tej nazwie. |

---

## 7. DELETE /api/elements/\<name\>

Usunięcie elementu według nazwy.

**Żądanie**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Odpowiedzi**

| Status | Znaczenie |
|---|---|
| 200 OK | Element usunięty. Ciało odpowiedzi: `{"ok":true}`. |
| 404 Not Found | Nie istnieje element o tej nazwie. |

**Uwaga dotycząca elementów systemowych:** Elementy systemowe (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) można usunąć przez ten punkt końcowy —
zostanie zwrócone `200 OK`. Jednak przy następnym restarcie są automatycznie
odtwarzane na domyślnych pozycjach przez `ensureSystemElements()`. Aby ukryć element
systemowy bez jego usuwania, ustaw `visible` na `false` przez
`PUT /api/elements/<name>` z ciałem `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Punkt końcowy szybkiej ścieżki do aktualizacji wyłącznie wartości elementu. Lżejszy
niż pełne `PUT` — przeznaczony do częstego przesyłania wartości z czujników.

**Żądanie**

```bash
# Ustawienie wartości elementu tekstowego
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Ustawienie poziomu wypełnienia elementu paskowego (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Semantyka wartości**

- **elementy tekstowe:** `value` jest przechowywana jako ciąg znaków. Numeryczne wartości
  JSON są formatowane z dwoma miejscami dziesiętnymi (np. `22.8` staje się `"22.80"`).
- **elementy paskowe:** `value` jest liczbą zmiennoprzecinkową ograniczoną do `[0.0, 1.0]`.
  `0.0` = pusty, `1.0` = pełny.

**Odpowiedzi**

| Status | Znaczenie |
|---|---|
| 200 OK | Wartość zaktualizowana. Ciało odpowiedzi: `{"ok":true}`. |
| 404 Not Found | Nie istnieje element o tej nazwie. |

**Uwaga:** `/api/value/<name>` **nie** zapisuje automatycznie do LittleFS. Wywołaj
`POST /api/save` po serii aktualizacji wartości, jeśli wymagana jest trwałość po
restartach.

---

## 9. POST /api/import

Zbiorcze zastąpienie wszystkich elementów nowym zestawem dostarczonym jako tablica JSON.

**Żądanie**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Ciało musi być tablicą JSON obiektów elementów zgodną z tym samym schematem co
`POST /api/elements`. Dozwolone są częściowe obiekty elementów; brakujące pola
przyjmują domyślne wartości oprogramowania układowego.

**Działanie**

1. Wszystkie istniejące elementy są usuwane z pamięci.
2. Elementy z ciała żądania są ładowane w kolejności.
3. Uruchamiana jest `ensureSystemElements()` w celu odtworzenia brakujących elementów systemowych.
4. Wynikowa lista elementów jest natychmiast zapisywana do LittleFS.

**Odpowiedzi**

| Status | Znaczenie |
|---|---|
| 200 OK | Import zakończony. Ciało odpowiedzi: `{"ok":true,"count":<n>}`, gdzie `n` to końcowa liczba elementów. |
| 400 Bad Request | Ciało nie jest prawidłową tablicą JSON lub ciało jest nieobecne. |

---

## 10. POST /api/save

Zapisanie bieżącej listy elementów z pamięci do LittleFS (`/config.json`).

**Żądanie**

```bash
curl -X POST http://192.168.1.42/api/save
```

Ciało żądania nie jest wymagane.

**Odpowiedź — 200 OK**

```json
{"ok":true}
```

**Kiedy wywoływać:** oprogramowanie układowe zapisuje automatycznie przy `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` i `POST /api/import`.
**Nie** zapisuje automatycznie przy `POST /api/value/<name>` ani przy aktualizacjach
wartości przez WebSocket. Wywołaj `/api/save` jawnie po aktualizacjach tylko wartości,
jeśli nowe wartości mają przeżyć restart.

---

## 11. GET /api/display

Zwraca surową zawartość bufora ramki wyświetlacza OLED jako binarny strumień oktetów.

**Żądanie**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Odpowiedź — 200 OK**

- Content-Type: `application/octet-stream`
- Rozmiar ciała: `bufferSize` bajtów (np. 1024 bajty dla wyświetlacza 128×64, 768 bajtów
  dla Nokia 5110 128×48)

**Układ bufora (format stron U8g2)**

Bufor jest zorganizowany w poziome „strony" o wysokości 8 pikseli:

```
pages    = height / 8          (np. 8 dla wyświetlacza 128×64)
per page = width bytes         (np. 128 bajtów)
total    = pages × width bytes (np. 1024 bajty)
```

W każdej stronie bajt o indeksie `col` (0 … width-1) reprezentuje 8 pionowych
pikseli w kolumnie `col`. Bit 0 każdego bajtu to górny piksel strony, bit 7
to dolny piksel.

**503 Service Unavailable** jest zwracane, jeśli podsystem wyświetlacza nie jest
jeszcze zainicjalizowany.

**Przykład — renderowanie za pomocą Python + Pillow**

Zobacz `scripts/render_display.py` w katalogu głównym repozytorium — gotowy do
uruchomienia skrypt, który pobiera bufor ramki, dekoduje układ stron i zapisuje PNG.

```python
import requests
from PIL import Image

WIDTH, HEIGHT = 128, 64
r = requests.get("http://192.168.1.42/api/display")
buf = r.content  # 1024 bytes

img = Image.new("1", (WIDTH, HEIGHT), 0)
for page in range(HEIGHT // 8):
    for col in range(WIDTH):
        byte = buf[page * WIDTH + col]
        for bit in range(8):
            if byte & (1 << bit):
                img.putpixel((col, page * 8 + bit), 1)

img.save("display.png")
```

---

## 12. WebSocket

**URL:** `ws://<ip>/ws`

Punkt końcowy WebSocket akceptuje wiadomości zakodowane w formacie JSON do aktualizacji
wartości i właściwości elementów. Ten sam punkt końcowy jest używany przez interfejs
Web UI do aktualizacji kanwy na żywo (oprogramowanie układowe przesyła dane bufora
ramki do wszystkich podłączonych klientów przy każdym cyklu renderowania).

### Format wiadomości (klient → urządzenie)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` jest zawsze wymagane.
- `value` wyzwala szybką ścieżkę aktualizacji wartości (ta sama logika co
  `POST /api/value/<name>`).
- Wszelkie dodatkowe klucze właściwości (np. `x`, `y`, `fontSize`, `visible`) są
  stosowane przez `updateFromJson()` — odpowiednik ciała `PUT /api/elements/<name>`.
- W jednej wiadomości można zaktualizować wartość i inne właściwości jednocześnie.

### Odpowiedź (urządzenie → klient)

```json
{"ok": true}
```

lub w przypadku błędu:

```json
{"error": "<reason>"}
```

Możliwe ciągi błędów: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Przykład w JavaScript (przeglądarka)

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.addEventListener("open", () => {
  // Push a sensor reading every 2 seconds
  setInterval(() => {
    const reading = (Math.random() * 30 + 15).toFixed(1) + " °C";
    ws.send(JSON.stringify({ name: "temp", value: reading }));
  }, 2000);
});

ws.addEventListener("message", (event) => {
  const msg = JSON.parse(event.data);
  if (msg.error) console.error("WS error:", msg.error);
});
```

### Przykład w Python (biblioteka websocket-client)

```python
import json
import time
import websocket  # pip install websocket-client

def on_message(ws, message):
    print("Response:", message)

def on_open(ws):
    # Send temperature reading
    ws.send(json.dumps({"name": "temp", "value": "22.5 °C"}))
    # Also move the element and change font
    ws.send(json.dumps({"name": "temp", "x": 0, "y": 50, "fontSize": "medium"}))

ws_app = websocket.WebSocketApp(
    "ws://192.168.1.42/ws",
    on_message=on_message,
    on_open=on_open,
)
ws_app.run_forever()
```

---

## 13. Przykłady integracji

### ioBroker

Katalog główny repozytorium zawiera `iobroker_example.ts` — gotowy do użycia skrypt
ioBroker w TypeScript, który mapuje wartości punktów danych na aktualizacje elementów
przez `POST /api/value/<name>`. Otwórz go w **Edytorze skryptów** ioBroker (tryb TypeScript)
i dostosuj adres IP oraz identyfikatory punktów danych do swojej instalacji.

Skrypt demonstruje:
- Odczyt punktu danych czujnika przy zmianie i przesyłanie sformatowanej wartości przez REST.
- Aktualizację poziomu wypełnienia elementu paskowego proporcjonalnie do zakresu numerycznego.
- Cykliczne wywoływanie `POST /api/save` w celu utrwalenia ostatnich znanych wartości.

### Home Assistant

**Przesłanie wartości do wyświetlacza:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Wywołaj `service: rest_command.display_temp` z automatyzacji za każdym razem, gdy
zmienia się czujnik temperatury.

**Odczyt informacji o oprogramowaniu układowym jako sensor:**

```yaml
sensor:
  - platform: rest
    name: ESP Display Firmware
    resource: http://192.168.1.42/api/info
    value_template: "{{ value_json.version }}"
    json_attributes:
      - board
      - displayDriver
      - width
      - height
```

### Node-RED

Minimalny przepływ Node-RED do aktualizacji wyświetlacza na żywo:

1. Węzeł **MQTT-In** (lub **Inject**) — wyzwalany po nadejściu wartości z czujnika.
2. Węzeł **Function** — formatuje ładunek:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Węzeł **HTTP-Request** — metoda `POST`, URL
   `http://192.168.1.42/api/value/temp`.

W przypadku integracji przez WebSocket zastąp węzeł HTTP-Request węzłem
**WebSocket-Out** skierowanym na `ws://192.168.1.42/ws` i opakuj ładunek
nazwą elementu:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Pełny przykład z użyciem `requests` dla REST i `websocket-client` dla WebSocket:

```python
import requests
import json
import time
import websocket

BASE = "http://192.168.1.42"

# ── REST: create an element ──────────────────────────────────────────────────
resp = requests.post(f"{BASE}/api/elements", json={
    "name": "humidity",
    "type": "text",
    "x": 0,
    "y": 50,
    "fontSize": "small",
    "value": "--"
})
print(resp.status_code, resp.json())  # 201 or 409 if already exists

# ── REST: update a value ──────────────────────────────────────────────────────
for i in range(5):
    humidity = 40 + i * 3
    r = requests.post(f"{BASE}/api/value/humidity",
                      json={"value": f"{humidity} %"})
    print(r.json())
    time.sleep(1)

# ── REST: save to flash ───────────────────────────────────────────────────────
requests.post(f"{BASE}/api/save")

# ── WebSocket: high-frequency updates ────────────────────────────────────────
def on_open(ws):
    for i in range(10):
        ws.send(json.dumps({"name": "humidity", "value": f"{40 + i} %"}))
        time.sleep(0.5)
    ws.close()

websocket.WebSocketApp(
    f"ws://192.168.1.42/ws",
    on_open=on_open,
).run_forever()
```
