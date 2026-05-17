# Integrationsleitfaden

[← Zurück zum Benutzerhandbuch](README.md)

Verbinden Sie ESP.IoT.Display mit einem Heimautomatisierungssystem, indem Sie
Werte an Display-Elemente übertragen, sobald sich ein Quellwert ändert. Jede
Integration beruht auf denselben zwei Grundprinzipien:

- **Element einmalig erstellen** — über die Web-Oberfläche oder per
  `POST /api/elements`. Das Element behält seine Position, Schriftart und seinen
  Typ.
- **Wert bei Änderung übertragen** — senden Sie `POST /api/value/<name>` (oder
  eine WebSocket-Nachricht) mit dem neuen Wert. Text-Elemente erwarten eine
  Zeichenkette; Balken-Elemente erwarten eine Zahl zwischen `0.0` und `1.0`.

Sofort verwendbare Dateien für alle nachstehenden Plattformen befinden sich im
Verzeichnis [`examples/`](../../examples/) des Repositorys.

## Inhaltsverzeichnis

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Hinweise zu Persistenz und Aktualisierungsrate](#4-hinweise-zu-persistenz-und-aktualisierungsrate)

---

## 1. ioBroker

ioBroker überträgt Zustandswerte über ein JavaScript-Skript an das Display.

**Voraussetzungen**

- Der **JavaScript**-Adapter (Script Engine) ist installiert.
- Die Display-Elemente, die befüllt werden sollen, existieren bereits — legen
  Sie sie zuerst in der Web-Oberfläche an (zum Beispiel ein `text`-Element
  namens `temp`).

**Schritte**

1. Öffnen Sie in der ioBroker-Admin-Oberfläche **Skripte**.
2. Erstellen Sie ein neues Skript vom Typ **JavaScript**.
3. Fügen Sie den Inhalt von
   [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js)
   ein.
4. Setzen Sie `ESP32_IP` auf die IP-Adresse Ihres Geräts.
5. Bearbeiten Sie die `MAPPINGS`-Liste — ein Eintrag pro ioBroker-Datenpunkt →
   Display-Element.
6. Speichern und starten Sie das Skript.

**Minimales Beispiel**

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

Für ein Balken-Element senden Sie statt einer Zeichenkette eine Zahl zwischen
`0.0` und `1.0`:

```javascript
// Batterie 0–100 % → Balkenfüllstand 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

Die Web-Oberfläche zeigt außerdem einen **ioBroker Blockly Tipp**-Kasten (im
integrierten API-Tester) mit dem genauen HTTP-POST für einen Blockly-Block.

---

## 2. Home Assistant

Home Assistant verwendet einen `rest_command`, um Werte zu übertragen, und
optional einen `rest`-Sensor, um die Firmware-Informationen des Geräts
auszulesen.

**Werte übertragen — `configuration.yaml`**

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

**Firmware-Info als Sensor auslesen — `configuration.yaml`**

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

**Aus einer Automatisierung aufrufen — `automation.yaml`**

```yaml
- alias: "ESP Display — Wohnzimmertemperatur"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — Batteriestand"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Laden Sie die YAML-Konfiguration nach der Bearbeitung über Entwicklerwerkzeuge →
YAML neu, oder starten Sie Home Assistant neu.

---

## 3. Node-RED

Ein Node-RED-Flow wandelt jeden eingehenden Wert in einen
`POST /api/value/<name>`-Aufruf um.

**Flow-Aufbau**

```
[ Auslöser ] → [ Funktion: Formatierung ] → [ HTTP-Request: POST ]
```

- **Auslöser** — ein `inject`-Node zum Testen oder ein `mqtt in`-/Sensor-Node
  im Produktivbetrieb.
- **Funktion** — verpackt den Wert im Anfrage-Body:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP-Request** — Methode `POST`, URL `http://192.168.1.42/api/value/temp`.

Importieren Sie den fertigen Flow aus
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) über das
Node-RED-Menü → **Importieren**. Passen Sie anschließend die IP-Adresse und den
Elementnamen an.

Für hochfrequente Aktualisierungen verwenden Sie einen **websocket out**-Node,
der auf `ws://192.168.1.42/ws` zeigt, und senden Sie
`{ "name": "temp", "value": "…" }` statt des HTTP-Requests.

---

## 4. Hinweise zu Persistenz und Aktualisierungsrate

- **Persistenz** — `POST /api/value/<name>` und WebSocket-Aktualisierungen
  ändern das Display sofort, werden aber **nicht** in den Flash geschrieben.
  Nach einem Neustart zeigt das Element seinen zuletzt *gespeicherten* Wert.
  Rufen Sie `POST /api/save` auf, wenn die zuletzt übertragenen Werte einen
  Neustart überstehen sollen — tun Sie dies jedoch sparsam, da Flash einen
  begrenzten Schreibzyklus-Vorrat hat.
- **Aktualisierungsrate** — halten Sie die Wertübertragungen in einem sinnvollen
  Rahmen; einige pro Sekunde sind problemlos. Für Bursts schneller als ~10 Hz
  bevorzugen Sie den WebSocket-Endpunkt — siehe
  [API-Referenz — WebSocket](api.md#12-websocket).
- **Keine Authentifizierung** — das Gerät verfügt über keine Zugangskontrolle.
  Verwenden Sie es ausschließlich in einem vertrauenswürdigen lokalen Netzwerk.
  Siehe [SECURITY.md](../../SECURITY.md).
