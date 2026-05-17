# Посібник з інтеграції

[← До українського посібника](README.md)

Підключіть ESP.IoT.Display до системи домашньої автоматизації, передаючи
значення елементам дисплея при кожній зміні вихідного значення. Кожна
інтеграція ґрунтується на двох ідеях:

- **Створіть елемент один раз** — у веб-інтерфейсі або через
  `POST /api/elements`. Елемент зберігає свою позицію, шрифт і тип.
- **Передайте значення при зміні** — надішліть `POST /api/value/<name>` (або
  повідомлення WebSocket) із новим значенням. Текстові елементи приймають
  рядок; елементи-стовпчики — число від `0.0` до `1.0`.

Готові до використання файли для кожної платформи нижче знаходяться в
директорії [`examples/`](../../examples/) репозиторію.

## Зміст

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Примітки щодо збереження та частоти оновлень](#4-примітки-щодо-збереження-та-частоти-оновлень)

---

## 1. ioBroker

ioBroker передає значення станів на дисплей із JavaScript-скрипту.

**Передумови**

- Встановлено адаптер **JavaScript** (Script Engine).
- Елементи дисплея, які потрібно заповнювати, вже існують — спочатку
  створіть їх у веб-інтерфейсі (наприклад, елемент `text` із назвою `temp`).

**Кроки**

1. У адміністративному інтерфейсі ioBroker відкрийте **Scripts**.
2. Створіть новий скрипт типу **JavaScript**.
3. Вставте вміст файлу [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Встановіть `ESP32_IP` на IP-адресу вашого пристрою.
5. Відредагуйте список `MAPPINGS` — по одному запису для кожного стану
   ioBroker → елемент дисплея.
6. Збережіть і запустіть скрипт.

**Мінімальний приклад**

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

Для елемента-стовпчика надсилайте число від `0.0` до `1.0` замість рядка:

```javascript
// battery 0–100 % → bar fill 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

Веб-інтерфейс також показує блок **ioBroker Blockly Tipp** (у вбудованому
тестері API) із точним HTTP POST для блоку Blockly.

---

## 2. Home Assistant

Home Assistant використовує `rest_command` для передачі значень і, за
бажанням, сенсор `rest` для зчитування інформації про мікропрограму.

**Передача значень — `configuration.yaml`**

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

**Зчитування інформації про мікропрограму як сенсор — `configuration.yaml`**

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

**Виклик з автоматизації — `automation.yaml`**

```yaml
- alias: "ESP Display — living room temperature"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — battery level"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Після редагування YAML перезавантажте його через Developer Tools → YAML або
перезапустіть Home Assistant.

---

## 3. Node-RED

Потік Node-RED перетворює будь-яке вхідне значення на виклик
`POST /api/value/<name>`.

**Структура потоку**

```
[ trigger ] → [ function: format ] → [ http request: POST ]
```

- **Trigger** — вузол `inject` для тестування або вузол `mqtt in` / сенсора
  у виробничому середовищі.
- **Function** — обертає значення в тіло запиту:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — метод `POST`, URL `http://192.168.1.42/api/value/temp`.

Імпортуйте готовий потік із
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) через меню
Node-RED → **Import**. Після цього відкоригуйте IP-адресу та назву елемента.

Для оновлень із високою частотою використовуйте вузол **websocket out**,
направлений на `ws://192.168.1.42/ws`, і надсилайте
`{ "name": "temp", "value": "…" }`.

---

## 4. Примітки щодо збереження та частоти оновлень

- **Збереження** — `POST /api/value/<name>` і WebSocket-оновлення змінюють
  дисплей негайно, але **не** записуються у flash. Після перезавантаження
  елемент показує своє останнє *збережене* значення. Викличте `POST /api/save`,
  якщо хочете, щоб останні передані значення зберігалися після перезавантаження
  — але робіть це рідко, оскільки flash має обмежений ресурс циклів запису.
- **Частота оновлень** — підтримуйте передачу значень з розумною частотою;
  кілька разів на секунду — цілком нормально. Для серій зі швидкістю понад
  ~10 Гц віддавайте перевагу кінцевій точці WebSocket — дивіться
  [Довідник API — WebSocket](api.md#12-websocket).
- **Без автентифікації** — пристрій не має контролю доступу. Використовуйте
  його лише в надійній локальній мережі. Дивіться
  [SECURITY.md](../../SECURITY.md).
