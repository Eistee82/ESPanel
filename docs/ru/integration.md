# Руководство по интеграции

[← Назад к русскому руководству](README.md)

Подключите ESP.IoT.Display к системе домашней автоматизации, передавая
значения на элементы дисплея при каждом изменении исходного значения. В основе
каждой интеграции лежат две идеи:

- **Создайте элемент один раз** — через веб-интерфейс или командой
  `POST /api/elements`. Элемент сохраняет свою позицию, шрифт и тип.
- **Передавайте значение при изменении** — отправляйте `POST /api/value/<name>`
  (или WebSocket-сообщение) с новым значением. Текстовые элементы принимают
  строку; элементы bar — число от `0.0` до `1.0`.

Готовые к использованию файлы для каждой из платформ ниже находятся в
директории [`examples/`](../../examples/) репозитория.

## Содержание

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Примечания о сохранении и частоте обновлений](#4-примечания-о-сохранении-и-частоте-обновлений)

---

## 1. ioBroker

ioBroker передаёт значения состояний на дисплей из JavaScript-скрипта.

**Требования**

- Установлен адаптер **JavaScript** (Script Engine).
- Элементы дисплея, которые нужно заполнять, уже созданы — создайте их
  сначала в веб-интерфейсе (например, текстовый элемент `temp`).

**Шаги**

1. В панели администрирования ioBroker откройте **Scripts**.
2. Создайте новый скрипт типа **JavaScript**.
3. Вставьте содержимое файла
   [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Укажите в `ESP32_IP` IP-адрес вашего устройства.
5. Отредактируйте список `MAPPINGS` — по одной записи на каждое
   сопоставление состояния ioBroker → элемент дисплея.
6. Сохраните и запустите скрипт.

**Минимальный пример**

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

Для элемента bar передавайте число от `0.0` до `1.0` вместо строки:

```javascript
// заряд батареи 0–100 % → заполнение bar 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

В веб-интерфейсе во встроенном тестировщике API отображается блок
**ioBroker Blockly Tipp** с точным HTTP POST для блока Blockly.

---

## 2. Home Assistant

Home Assistant использует `rest_command` для передачи значений и, опционально,
сенсор `rest` для чтения информации о прошивке устройства.

**Передача значений — `configuration.yaml`**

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

**Чтение информации о прошивке как сенсор — `configuration.yaml`**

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

**Вызов из автоматизации — `automation.yaml`**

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

После редактирования YAML перезагрузите его через Инструменты разработчика →
YAML или перезапустите Home Assistant.

---

## 3. Node-RED

Поток Node-RED преобразует любое входящее значение в вызов
`POST /api/value/<name>`.

**Структура потока**

```
[ trigger ] → [ function: format ] → [ http request: POST ]
```

- **Trigger** — узел `inject` для тестирования или узел `mqtt in` / сенсор
  в рабочей конфигурации.
- **Function** — оборачивает значение в тело запроса:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — метод `POST`, URL `http://192.168.1.42/api/value/temp`.

Импортируйте готовый поток из
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) через меню
Node-RED → **Import**. После импорта скорректируйте IP-адрес и имя элемента.

Для высокочастотных обновлений используйте узел **websocket out**, указывающий
на `ws://192.168.1.42/ws`, и отправляйте `{ "name": "temp", "value": "…" }`.

---

## 4. Примечания о сохранении и частоте обновлений

- **Сохранение** — `POST /api/value/<name>` и обновления через WebSocket
  немедленно изменяют дисплей, но **не** записываются во flash. После
  перезагрузки элемент показывает своё последнее *сохранённое* значение.
  Вызовите `POST /api/save`, если хотите сохранить последние переданные
  значения после перезагрузки — но делайте это умеренно, так как flash
  имеет ограниченный ресурс записи.
- **Частота обновлений** — поддерживайте разумную частоту передачи значений;
  несколько раз в секунду вполне достаточно. При пиковой нагрузке выше ~10 Гц
  предпочтительно использовать конечную точку WebSocket — см.
  [Справочник API — WebSocket](api.md#12-websocket).
- **Без аутентификации** — устройство не имеет контроля доступа. Используйте
  его только в доверенной локальной сети. См. [SECURITY.md](../../SECURITY.md).
