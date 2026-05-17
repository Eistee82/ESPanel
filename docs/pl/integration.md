# Przewodnik integracji

[← Powrót do podręcznika polskiego](README.md)

Podłącz ESP.IoT.Display do systemu automatyki domowej, przesyłając wartości do elementów
wyświetlacza za każdym razem, gdy wartość źródłowa ulegnie zmianie. Każda integracja
opiera się na dwóch tych samych zasadach:

- **Utwórz element raz** — w interfejsie Web UI lub przez `POST /api/elements`. Element
  zachowuje swoją pozycję, czcionkę i typ.
- **Przesyłaj wartość przy zmianie** — wyślij `POST /api/value/<name>` (lub wiadomość
  WebSocket) z nową wartością. Elementy tekstowe przyjmują ciąg znaków; elementy paskowe
  przyjmują liczbę z zakresu `0.0`–`1.0`.

Gotowe do użycia pliki dla każdej z platform poniżej znajdują się w katalogu
[`examples/`](../../examples/) repozytorium.

## Spis treści

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Uwagi dotyczące trwałości i częstotliwości aktualizacji](#4-uwagi-dotycz%C4%85ce-trwa%C5%82o%C5%9Bci-i-cz%C4%99stotliwo%C5%9Bci-aktualizacji)

---

## 1. ioBroker

ioBroker przesyła wartości stanów do wyświetlacza ze skryptu JavaScript.

**Wymagania wstępne**

- Zainstalowany jest adapter **JavaScript** (Script Engine).
- Elementy wyświetlacza, które chcesz zasilać, już istnieją — utwórz je najpierw
  w interfejsie Web UI (na przykład element `text` o nazwie `temp`).

**Kroki**

1. W panelu administracyjnym ioBroker otwórz **Skrypty**.
2. Utwórz nowy skrypt typu **JavaScript**.
3. Wklej zawartość pliku [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Ustaw `ESP32_IP` na adres IP swojego urządzenia.
5. Edytuj listę `MAPPINGS` — jeden wpis na parę stan ioBroker → element wyświetlacza.
6. Zapisz i uruchom skrypt.

**Minimalny przykład**

```javascript
const ESP32_IP = '192.168.1.42';

on({ id: 'javascript.0.example.temperature', change: 'any' }, (obj) => {
    const value = parseFloat(obj.state.val).toFixed(1) + ' °C';
    httpPost('http://' + ESP32_IP + '/api/value/temp',
        JSON.stringify({ value: value }),
        { headers: { 'Content-Type': 'application/json' } },
        (err) => { if (err) log('ESP display: ' + err, 'warn'); });
});
```

Dla elementu paskowego wyślij liczbę z zakresu `0.0`–`1.0` zamiast ciągu znaków:

```javascript
// bateria 0–100 % → wypełnienie paska 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

Interfejs Web UI wyświetla również pole **ioBroker Blockly Tipp** (we wbudowanym testerze
API) z dokładnym żądaniem HTTP POST dla bloku Blockly.

---

## 2. Home Assistant

Home Assistant używa `rest_command` do przesyłania wartości oraz opcjonalnie sensora
`rest` do odczytu informacji o firmware urządzenia.

**Przesyłanie wartości — `configuration.yaml`**

```yaml
rest_command:
  esp_display_set_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value": "{{ value }}"}'

  esp_display_set_battery:
    url: "http://192.168.1.42/api/value/battery"
    method: POST
    content_type: "application/json"
    payload: '{"value": {{ value }}}'
```

**Odczyt informacji o firmware jako sensor — `configuration.yaml`**

```yaml
sensor:
  - platform: rest
    name: "ESP Display Firmware"
    resource: "http://192.168.1.42/api/info"
    value_template: "{{ value_json.version }}"
    json_attributes:
      - board
      - displayDriver
      - width
      - height
    scan_interval: 3600
```

**Wywołanie z automatyzacji — `automation.yaml`**

```yaml
- alias: "ESP Display — temperatura salonu"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — poziom baterii"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Po edycji pliku YAML przeładuj go z poziomu Narzędzia deweloperskie → YAML lub
uruchom ponownie Home Assistant.

---

## 3. Node-RED

Przepływ Node-RED zamienia każdą przychodzącą wartość w wywołanie `POST /api/value/<name>`.

**Kształt przepływu**

```
[ wyzwalacz ] → [ funkcja: formatowanie ] → [ żądanie HTTP: POST ]
```

- **Wyzwalacz** — węzeł `inject` do testowania lub węzeł `mqtt in` / sensor w produkcji.
- **Funkcja** — opakowuje wartość w ciało żądania:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **Żądanie HTTP** — metoda `POST`, URL `http://192.168.1.42/api/value/temp`.

Zaimportuj gotowy przepływ z pliku
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) przez menu
Node-RED → **Import**. Następnie dostosuj adres IP i nazwę elementu.

W przypadku aktualizacji z dużą częstotliwością użyj węzła **websocket out**
skierowanego na `ws://192.168.1.42/ws` i wysyłaj `{ "name": "temp", "value": "…" }`.

---

## 4. Uwagi dotyczące trwałości i częstotliwości aktualizacji

- **Trwałość** — `POST /api/value/<name>` i aktualizacje WebSocket zmieniają wyświetlacz
  natychmiast, ale **nie** są zapisywane do pamięci flash. Po restarcie element pokazuje
  swoją ostatnio *zapisaną* wartość. Wywołaj `POST /api/save`, jeśli chcesz, aby ostatnio
  przesłane wartości przeżyły restart — rób to jednak oszczędnie, ponieważ pamięć flash
  ma ograniczony budżet cykli zapisu.
- **Częstotliwość aktualizacji** — utrzymuj przesyłanie wartości w sensownym tempie;
  kilka razy na sekundę jest w porządku. Dla serii szybszych niż ~10 Hz preferuj
  punkt końcowy WebSocket — zob. [Dokumentacja API — WebSocket](api.md#12-websocket).
- **Brak uwierzytelniania** — urządzenie nie ma kontroli dostępu. Używaj go wyłącznie
  w zaufanej sieci lokalnej. Zob. [SECURITY.md](../../SECURITY.md).
