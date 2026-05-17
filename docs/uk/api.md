# Довідник API

[← До українського посібника](README.md)

## Зміст

1. [Огляд](#1-огляд)
2. [Автентифікація](#2-автентифікація)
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
13. [Рецепти інтеграції](#13-рецепти-інтеграції)

---

## 1. Огляд

Усі REST-кінцеві точки обслуговуються на **порту 80** за адресою:

```
http://<device-ip>/api/
```

- **Тип контенту:** тіло всіх запитів і відповідей має тип
  `application/json`, якщо не вказано інше.
- **CORS:** дозволені всі джерела (`Access-Control-Allow-Origin: *`).
  Передперевірочні запити CORS `OPTIONS` обробляються автоматично і
  повертають `204 No Content`.
- **Без HTTPS / TLS:** мікропрограма працює на звичайному HTTP.
  Використовуйте лише в надійних локальних мережах. Дивіться
  [Безпека](#2-автентифікація) нижче.

---

## 2. Автентифікація

У поточній версії мікропрограми механізм автентифікації відсутній. Будь-який
пристрій у тій самій мережі може читати та змінювати конфігурацію дисплея.
**Не** піддавайте пристрій безпосередньому впливу інтернету.

Дивіться [../../SECURITY.md](../../SECURITY.md) для ознайомлення з
політикою безпеки проекту та контактами для відповідального розкриття
вразливостей.

---

## 3. GET /api/info

Повертає версію мікропрограми та метадані апаратного забезпечення дисплея.

**Запит**

```bash
curl http://192.168.1.42/api/info
```

**Відповідь — 200 OK**

```json
{
  "version": "1.0.0",
  "buildDate": "Apr 26 2026 11:47:52",
  "board": "ttgo-lora32",
  "width": 128,
  "height": 64,
  "displayDriver": "ssd1306",
  "bufferSize": 1024
}
```

| Поле | Тип | Опис |
|---|---|---|
| `version` | string | Версія мікропрограми з `version.h` |
| `buildDate` | string | Мітка часу збірки з `version.h` (компіляторні `__DATE__ __TIME__`) |
| `board` | string | Назва середовища PlatformIO, задана прапорцем збірки `FIRMWARE_BOARD` |
| `width` | number | Ширина дисплея в пікселях |
| `height` | number | Висота дисплея в пікселях |
| `displayDriver` | string | Назва драйвера U8g2, у нижньому регістрі (наприклад, `ssd1306`, `sh1106`, `pcd8544`) |
| `bufferSize` | number | Розмір сирого фреймбуфера в байтах (`width × height / 8`) |

---

## 4. GET /api/elements

Повертає повний список усіх елементів, що наразі знаходяться в пам'яті.

**Запит**

```bash
curl http://192.168.1.42/api/elements
```

**Відповідь — 200 OK**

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

Масив завжди містить усі елементи, включаючи системні. Порядок відповідає
внутрішньому вектору елементів (порядок вставки, із системними елементами,
доданими `ensureSystemElements()` наприкінці, якщо вони ще не присутні).

---

## 5. POST /api/elements

Створення нового елемента.

**Запит**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Схема тіла**

`name` і `type` завжди обов'язкові. Додаткові поля залежать від типу елемента
(дивіться [Довідник елементів](elements.md) для стандартних значень і
допустимих значень за типом). Пропущені необов'язкові поля використовують
стандартні значення мікропрограми.

**Відповіді**

| Статус | Значення |
|---|---|
| 201 Created | Елемент створено. Тіло: повний JSON елемента (аналогічно елементу GET /api/elements). |
| 400 Bad Request | Відсутнє `name` або `type`, або JSON не може бути розібраний. |
| 409 Conflict | Елемент із такою назвою вже існує. |
| 507 Insufficient Storage | Список елементів досяг `MAX_ELEMENTS` (20). |

**Приклад — створення елемента bar**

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

Оновлення однієї або кількох властивостей наявного елемента. Елемент
ідентифікується за назвою в URL-шляху.

**Кодування URL:** пробіли в назвах елементів мають бути закодовані як `%20`.
Буквено-цифрові назви (наприклад, `temp`, `sys_ip`) кодування не потребують.

**Запит**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Оновлюються лише поля, надані в тілі; всі інші властивості залишаються
незмінними.

**Відповіді**

| Статус | Значення |
|---|---|
| 200 OK | Оновлення застосовано. Тіло: повний оновлений JSON елемента. |
| 400 Bad Request | JSON-тіло не може бути розібране. |
| 404 Not Found | Елемент із такою назвою не існує. |

---

## 7. DELETE /api/elements/\<name\>

Видалення елемента за назвою.

**Запит**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Відповіді**

| Статус | Значення |
|---|---|
| 200 OK | Елемент видалено. Тіло: `{"ok":true}`. |
| 404 Not Found | Елемент із такою назвою не існує. |

**Примітка щодо системних елементів:** Системні елементи (`sys_ip`,
`sys_rssi`, `sys_uptime`, `sys_datetime`, `sys_wifi`) можна видалити через цю
кінцеву точку, і вони повернуть `200 OK`. Однак вони автоматично
відтворюються за їхніми стандартними позиціями при наступному
перезавантаженні функцією `ensureSystemElements()`. Щоб приховати системний
елемент без видалення, встановіть `visible` в `false` через
`PUT /api/elements/<name>` із тілом `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Прискорена кінцева точка для оновлення лише значення елемента. Легша, ніж
повний `PUT` — призначена для частої передачі значень датчиків.

**Запит**

```bash
# Встановити значення текстового елемента
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Встановити рівень заповнення елемента bar (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Семантика значень**

- **Текстові елементи:** `value` зберігається як рядок. Числові значення JSON
  форматуються з двома десятковими знаками (наприклад, `22.8` стає `"22.80"`).
- **Елементи bar:** `value` — це float, обмежений до `[0.0, 1.0]`. `0.0` =
  порожній, `1.0` = повний.

**Відповіді**

| Статус | Значення |
|---|---|
| 200 OK | Значення оновлено. Тіло: `{"ok":true}`. |
| 404 Not Found | Елемент із такою назвою не існує. |

**Примітка:** `/api/value/<name>` **не** зберігає автоматично до LittleFS.
Викличте `POST /api/save` після серії оновлень значень, якщо потрібна
збереженість після перезавантаження.

---

## 9. POST /api/import

Масова заміна всіх елементів новим набором, наданим як JSON-масив.

**Запит**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Тіло має бути JSON-масивом об'єктів елементів, що відповідають тій самій
схемі, що й `POST /api/elements`. Часткові об'єкти елементів дозволені;
відсутні поля повертаються до стандартних значень мікропрограми.

**Поведінка**

1. Усі наявні елементи видаляються з пам'яті.
2. Елементи з тіла запиту завантажуються по порядку.
3. `ensureSystemElements()` виконується для відтворення відсутніх системних
   елементів.
4. Отриманий список елементів негайно зберігається до LittleFS.

**Відповіді**

| Статус | Значення |
|---|---|
| 200 OK | Імпорт завершено. Тіло: `{"ok":true,"count":<n>}`, де `n` — кінцева кількість елементів. |
| 400 Bad Request | Тіло не є дійсним JSON-масивом або тіло відсутнє. |

---

## 10. POST /api/save

Збереження поточного списку елементів із пам'яті до LittleFS (`/config.json`).

**Запит**

```bash
curl -X POST http://192.168.1.42/api/save
```

Тіло запиту не потрібне.

**Відповідь — 200 OK**

```json
{"ok":true}
```

**Коли викликати:** мікропрограма зберігає автоматично при `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` і
`POST /api/import`. Вона **не** зберігає автоматично при
`POST /api/value/<name>` або при WebSocket-оновленнях значень. Викличте
`/api/save` явно після оновлень лише значень, якщо ви хочете, щоб нові
значення зберігалися після перезавантаження.

---

## 11. GET /api/display

Повертає сирий вміст фреймбуфера OLED як двійковий потік октетів.

**Запит**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Відповідь — 200 OK**

- Content-Type: `application/octet-stream`
- Розмір тіла: `bufferSize` байт (наприклад, 1024 байти для дисплея 128×64,
  768 байт для Nokia 5110 128×48)

**Компонування буфера (посторінковий формат U8g2)**

Буфер організований у горизонтальні «сторінки» заввишки 8 пікселів:

```
pages    = height / 8          (наприклад, 8 для дисплея 128×64)
per page = width bytes         (наприклад, 128 байт)
total    = pages × width bytes (наприклад, 1024 байти)
```

В межах кожної сторінки байт із індексом `col` (0 … width-1) представляє 8
вертикальних пікселів у стовпці `col`. Біт 0 кожного байта є верхнім пікселем
сторінки, біт 7 — нижнім.

**503 Service Unavailable** повертається, якщо підсистема дисплея ще не
ініціалізована.

**Приклад — рендеринг за допомогою Python + Pillow**

Дивіться `scripts/render_display.py` у кореневій директорії репозиторію для
готового до запуску скрипту, який отримує фреймбуфер, декодує посторінкове
компонування та зберігає PNG.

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

Кінцева точка WebSocket приймає JSON-повідомлення для оновлення значень і
властивостей елементів. Він призначений для зовнішніх інтеграцій, яким потрібна менша затримка, ніж
у REST API. Сам веб-інтерфейс **не** використовує WebSocket — він натомість
опитує `GET /api/display`.

### Формат повідомлення (клієнт → пристрій)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` завжди обов'язковий.
- `value` запускає прискорене оновлення значення (та сама логіка, що й
  `POST /api/value/<name>`).
- Будь-які додаткові ключі властивостей (наприклад, `x`, `y`, `fontSize`,
  `visible`) застосовуються через `updateFromJson()` — еквівалентно тілу
  `PUT /api/elements/<name>`.
- Можна оновити значення та інші властивості в одному повідомленні.

### Відповідь (пристрій → клієнт)

```json
{"ok": true}
```

або у разі помилки:

```json
{"error": "<reason>"}
```

Можливі рядки помилок: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Приклад на JavaScript для браузера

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

### Приклад на Python (бібліотека websocket-client)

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

## 13. Рецепти інтеграції

Зовнішні системи передають значення на дисплей, викликаючи
`POST /api/value/<name>` (або кінцеву точку WebSocket) при кожній зміні
вихідного значення.

Для повних покрокових інструкцій із готовими до використання файлами для
**ioBroker**, **Home Assistant** і **Node-RED** дивіться окремий
[Посібник з інтеграції](integration.md).
