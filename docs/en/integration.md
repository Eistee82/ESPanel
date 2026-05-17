# Integration Guide

[← Back to English manual](README.md)

Connect ESP.IoT.Display to a home-automation system by pushing values to display
elements whenever a source value changes. Every integration uses the same two
ideas:

- **Create the element once** — in the Web UI or via `POST /api/elements`. The
  element keeps its position, font and type.
- **Push the value on change** — send `POST /api/value/<name>` (or a WebSocket
  message) with the new value. Text elements take a string; bar elements take a
  number between `0.0` and `1.0`.

Ready-to-use files for every platform below are in the
[`examples/`](../../examples/) directory of the repository.

## Table of Contents

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Notes on persistence and update rate](#4-notes-on-persistence-and-update-rate)

---

## 1. ioBroker

ioBroker pushes state values to the display from a JavaScript script.

**Prerequisites**

- The **JavaScript** adapter (Script Engine) is installed.
- The display elements you want to feed already exist — create them in the Web
  UI first (for example a `text` element named `temp`).

**Steps**

1. In the ioBroker admin UI open **Scripts**.
2. Create a new script of type **JavaScript**.
3. Paste the contents of [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Set `ESP32_IP` to your device's IP address.
5. Edit the `MAPPINGS` list — one entry per ioBroker state → display element.
6. Save and start the script.

**Minimal example**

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

For a bar element, send a number between `0.0` and `1.0` instead of a string:

```javascript
// battery 0–100 % → bar fill 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

The Web UI also shows an **ioBroker Blockly Tipp** box (in the built-in API
tester) with the exact HTTP POST for a Blockly block.

---

## 2. Home Assistant

Home Assistant uses a `rest_command` to push values and, optionally, a `rest`
sensor to read the device firmware info.

**Push values — `configuration.yaml`**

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

**Read firmware info as a sensor — `configuration.yaml`**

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

**Call it from an automation — `automation.yaml`**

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

After editing the YAML, reload it from Developer Tools → YAML, or restart Home
Assistant.

---

## 3. Node-RED

A Node-RED flow turns any incoming value into a `POST /api/value/<name>` call.

**Flow shape**

```
[ trigger ] → [ function: format ] → [ http request: POST ]
```

- **Trigger** — an `inject` node for testing, or an `mqtt in` / sensor node in
  production.
- **Function** — wraps the value in the request body:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — method `POST`, URL `http://192.168.1.42/api/value/temp`.

Import the ready-made flow from
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) via the
Node-RED menu → **Import**. Adjust the IP address and element name afterwards.

For high-frequency updates use a **websocket out** node pointed at
`ws://192.168.1.42/ws` and send `{ "name": "temp", "value": "…" }` instead.

---

## 4. Notes on persistence and update rate

- **Persistence** — `POST /api/value/<name>` and WebSocket updates change the
  display immediately but are **not** written to flash. After a reboot the
  element shows its last *saved* value. Call `POST /api/save` if you want the
  latest pushed values to survive a reboot — but do so sparingly, as flash has a
  limited write-cycle budget.
- **Update rate** — keep value pushes at a sensible rate; a few per second is
  fine. For bursts faster than ~10 Hz prefer the WebSocket endpoint — see
  [API Reference — WebSocket](api.md#12-websocket).
- **No authentication** — the device has no access control. Use it only on a
  trusted local network. See [SECURITY.md](../../SECURITY.md).
