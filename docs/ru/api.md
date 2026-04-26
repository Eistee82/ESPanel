# Справочник API

[← Назад к русскому руководству](README.md)

## Содержание

1. [Обзор](#1-обзор)
2. [Аутентификация](#2-аутентификация)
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
13. [Примеры интеграции](#13-примеры-интеграции)

---

## 1. Обзор

Все REST-конечные точки доступны на **порту 80** по адресу:

```
http://<device-ip>/api/
```

- **Тип содержимого:** тела всех запросов и ответов имеют тип
  `application/json`, если не указано иное.
- **CORS:** разрешены все источники (`Access-Control-Allow-Origin: *`).
  Предварительные запросы `OPTIONS` для CORS обрабатываются автоматически
  и возвращают `204 No Content`.
- **Без HTTPS / TLS:** прошивка работает по обычному HTTP. Используйте только
  в доверенных локальных сетях. См. раздел [Безопасность](#2-аутентификация)
  ниже.

---

## 2. Аутентификация

В текущей версии прошивки механизм аутентификации отсутствует. Любое
устройство в той же сети может читать и изменять конфигурацию дисплея.
**Не** подключайте устройство напрямую к интернету.

См. [../../SECURITY.md](../../SECURITY.md) с описанием политики безопасности
проекта и контактами для ответственного раскрытия информации.

---

## 3. GET /api/info

Возвращает версию прошивки и метаданные дисплейного оборудования.

**Запрос**

```bash
curl http://192.168.1.42/api/info
```

**Ответ — 200 OK**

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

| Поле | Тип | Описание |
|---|---|---|
| `version` | string | Версия прошивки из `version.h` |
| `buildDate` | string | Дата сборки из `version.h` |
| `board` | string | Имя окружения PlatformIO, задаётся флагом сборки `FIRMWARE_BOARD` |
| `width` | number | Ширина дисплея в пикселях |
| `height` | number | Высота дисплея в пикселях |
| `displayDriver` | string | Имя драйвера U8g2 (например, `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Размер сырого фреймбуфера в байтах (`width × height / 8`) |

---

## 4. GET /api/elements

Возвращает полный список всех элементов, находящихся в памяти.

**Запрос**

```bash
curl http://192.168.1.42/api/elements
```

**Ответ — 200 OK**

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

Массив всегда содержит все элементы, включая системные. Порядок соответствует
внутреннему вектору элементов (порядок вставки; системные элементы добавляются
функцией `ensureSystemElements()` в конец, если они ещё не присутствуют).

---

## 5. POST /api/elements

Создание нового элемента.

**Запрос**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Схема тела запроса**

Поля `name` и `type` всегда обязательны. Дополнительные поля зависят от типа
элемента (см. [Справочник элементов](elements.md) с описанием значений по
умолчанию и допустимых значений для каждого типа). Пропущенные необязательные
поля принимают значения по умолчанию прошивки.

**Ответы**

| Статус | Значение |
|---|---|
| 201 Created | Элемент создан. Тело: полный JSON элемента (аналогично элементу из GET /api/elements). |
| 400 Bad Request | Отсутствует `name` или `type`, либо не удалось разобрать JSON. |
| 409 Conflict | Элемент с таким именем уже существует. |
| 507 Insufficient Storage | Список элементов достиг предела `MAX_ELEMENTS` (20). |

**Пример — создание элемента bar**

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

Обновление одного или нескольких свойств существующего элемента. Элемент
идентифицируется по имени в пути URL.

**Кодирование URL:** пробелы в именах элементов должны быть закодированы как
`%20`. Алфавитно-цифровые имена (например, `temp`, `sys_ip`) кодирования
не требуют.

**Запрос**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Обновляются только поля, указанные в теле запроса; все остальные свойства
остаются неизменными.

**Ответы**

| Статус | Значение |
|---|---|
| 200 OK | Обновление применено. Тело: полный обновлённый JSON элемента. |
| 400 Bad Request | Не удалось разобрать тело JSON. |
| 404 Not Found | Элемент с таким именем не существует. |

---

## 7. DELETE /api/elements/\<name\>

Удаление элемента по имени.

**Запрос**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Ответы**

| Статус | Значение |
|---|---|
| 200 OK | Элемент удалён. Тело: `{"ok":true}`. |
| 404 Not Found | Элемент с таким именем не существует. |

**Примечание о системных элементах:** системные элементы (`sys_ip`,
`sys_rssi`, `sys_uptime`, `sys_datetime`, `sys_wifi`) могут быть удалены через
эту конечную точку и вернут `200 OK`. Однако при следующей перезагрузке они
автоматически воссоздаются в позициях по умолчанию функцией
`ensureSystemElements()`. Чтобы скрыть системный элемент без удаления,
установите свойство `visible` в `false` через
`PUT /api/elements/<name>` с телом `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Быстрый эндпоинт для обновления только значения элемента. Проще, чем полный
`PUT` — предназначен для частых обновлений значений датчиков.

**Запрос**

```bash
# Установить значение текстового элемента
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Установить уровень заполнения элемента bar (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Семантика значений**

- **Текстовые элементы:** `value` сохраняется как строка. Числовые значения
  JSON форматируются с двумя десятичными знаками (например, `22.8` становится
  `"22.80"`).
- **Элементы bar:** `value` — число с плавающей точкой, ограниченное
  диапазоном `[0.0, 1.0]`. `0.0` = пусто, `1.0` = полностью заполнено.

**Ответы**

| Статус | Значение |
|---|---|
| 200 OK | Значение обновлено. Тело: `{"ok":true}`. |
| 404 Not Found | Элемент с таким именем не существует. |

**Примечание:** `/api/value/<name>` **не** сохраняет данные в LittleFS
автоматически. Вызовите `POST /api/save` после серии обновлений значений,
если требуется их сохранение при перезагрузке.

---

## 9. POST /api/import

Массовая замена всех элементов новым набором, переданным в виде JSON-массива.

**Запрос**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Тело запроса должно представлять собой JSON-массив объектов элементов,
следующих той же схеме, что и `POST /api/elements`. Допускаются частичные
объекты элементов; отсутствующие поля принимают значения по умолчанию
прошивки.

**Поведение**

1. Все существующие элементы удаляются из памяти.
2. Элементы из тела запроса загружаются по порядку.
3. Запускается `ensureSystemElements()` для воссоздания отсутствующих
   системных элементов.
4. Результирующий список элементов немедленно сохраняется в LittleFS.

**Ответы**

| Статус | Значение |
|---|---|
| 200 OK | Импорт завершён. Тело: `{"ok":true,"count":<n>}`, где `n` — итоговое количество элементов. |
| 400 Bad Request | Тело не является корректным JSON-массивом или отсутствует. |

---

## 10. POST /api/save

Сохранение текущего списка элементов из памяти в LittleFS (`/config.json`).

**Запрос**

```bash
curl -X POST http://192.168.1.42/api/save
```

Тело запроса не требуется.

**Ответ — 200 OK**

```json
{"ok":true}
```

**Когда вызывать:** прошивка сохраняет автоматически при вызовах
`POST /api/elements`, `PUT /api/elements/<name>`,
`DELETE /api/elements/<name>` и `POST /api/import`. Автоматическое сохранение
**не** происходит при вызове `POST /api/value/<name>` или обновлениях
значений через WebSocket. Вызовите `/api/save` явно после обновлений только
значений, если необходимо, чтобы новые значения сохранились после перезагрузки.

---

## 11. GET /api/display

Возвращает сырое содержимое фреймбуфера OLED в виде двоичного потока байтов.

**Запрос**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Ответ — 200 OK**

- Content-Type: `application/octet-stream`
- Размер тела: `bufferSize` байт (например, 1024 байта для дисплея 128×64,
  768 байт для Nokia 5110 128×48)

**Структура буфера (постраничный формат U8g2)**

Буфер организован в горизонтальные «страницы» высотой 8 пикселей:

```
pages    = height / 8          (e.g. 8 for a 128×64 display)
per page = width bytes         (e.g. 128 bytes)
total    = pages × width bytes (e.g. 1024 bytes)
```

В каждой странице байт с индексом `col` (0 … width-1) представляет 8
вертикальных пикселей в столбце `col`. Бит 0 каждого байта — верхний пиксель
страницы, бит 7 — нижний.

**503 Service Unavailable** возвращается, если дисплейная подсистема ещё не
инициализирована.

**Пример — рендеринг с помощью Python + Pillow**

В корне репозитория находится готовый к запуску скрипт
`scripts/render_display.py`, который получает фреймбуфер, декодирует
постраничную структуру и сохраняет PNG.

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

Конечная точка WebSocket принимает сообщения в формате JSON для обновления
значений и свойств элементов. Та же конечная точка используется веб-интерфейсом
для обновлений холста в реальном времени (прошивка передаёт данные фреймбуфера
всем подключённым клиентам при каждом цикле рендеринга).

### Формат сообщения (клиент → устройство)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` всегда обязателен.
- `value` запускает быстрое обновление значения (та же логика, что и
  `POST /api/value/<name>`).
- Любые дополнительные ключи свойств (например, `x`, `y`, `fontSize`,
  `visible`) применяются через `updateFromJson()` — эквивалентно телу
  запроса `PUT /api/elements/<name>`.
- Значение и другие свойства можно обновить в одном сообщении.

### Ответ (устройство → клиент)

```json
{"ok": true}
```

или в случае ошибки:

```json
{"error": "<reason>"}
```

Возможные строки ошибок: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Пример на JavaScript для браузера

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

### Пример на Python (библиотека websocket-client)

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

## 13. Примеры интеграции

### ioBroker

В корне репозитория находится файл `iobroker_example.ts` — готовый к
использованию TypeScript-скрипт для ioBroker, который сопоставляет значения
точек данных с обновлениями элементов через `POST /api/value/<name>`. Откройте
его в **Script Engine** вашего ioBroker (режим TypeScript) и скорректируйте
IP-адрес и идентификаторы точек данных в соответствии с вашей конфигурацией.

Скрипт демонстрирует:
- Считывание точки данных датчика при изменении и отправку форматированного
  значения через REST.
- Обновление уровня заполнения элемента bar пропорционально числовому
  диапазону.
- Периодический вызов `POST /api/save` для сохранения последних известных
  значений.

### Home Assistant

**Отправка значения на дисплей:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Вызывайте `service: rest_command.display_temp` из автоматизации при изменении
значения датчика температуры.

**Чтение информации о прошивке как сенсор:**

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

Минимальный поток Node-RED для обновлений дисплея в реальном времени:

1. Узел **MQTT-In** (или **Inject**) — срабатывает при поступлении значения
   датчика.
2. Узел **Function** — форматирует данные:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Узел **HTTP-Request** — метод `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Для интеграции через WebSocket замените узел HTTP-Request узлом
**WebSocket-Out**, указывающим на `ws://192.168.1.42/ws`, и оберните данные
именем элемента:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Полный пример с использованием `requests` для REST и `websocket-client` для
WebSocket:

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
