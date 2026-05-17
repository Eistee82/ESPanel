# Integratiegids

[← Terug naar de Nederlandse handleiding](README.md)

Verbind ESP.IoT.Display met een domoticasysteem door waarden naar displayelementen te
sturen telkens wanneer een bronwaarde verandert. Elke integratie werkt op basis van
dezelfde twee principes:

- **Maak het element eenmalig aan** — in de Web UI of via `POST /api/elements`. Het
  element behoudt zijn positie, lettertype en type.
- **Stuur de waarde bij wijziging** — verzend `POST /api/value/<name>` (of een
  WebSocket-bericht) met de nieuwe waarde. Tekstelementen accepteren een reeks;
  balkenelementen accepteren een getal tussen `0.0` en `1.0`.

Kant-en-klare bestanden voor elk platform hieronder staan in de map
[`examples/`](../../examples/) van de repository.

## Inhoudsopgave

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Opmerkingen over persistentie en updatefrequentie](#4-opmerkingen-over-persistentie-en-updatefrequentie)

---

## 1. ioBroker

ioBroker stuurt toestandswaarden vanuit een JavaScript-script naar het scherm.

**Vereisten**

- De **JavaScript**-adapter (Script Engine) is geïnstalleerd.
- De displayelementen die u wilt voeden bestaan al — maak ze eerst aan in de Web UI
  (bijvoorbeeld een `text`-element met de naam `temp`).

**Stappen**

1. Open **Scripts** in de ioBroker-beheer-UI.
2. Maak een nieuw script van het type **JavaScript** aan.
3. Plak de inhoud van [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Stel `ESP32_IP` in op het IP-adres van uw apparaat.
5. Bewerk de lijst `MAPPINGS` — één vermelding per ioBroker-toestand → displayelement.
6. Sla op en start het script.

**Minimaal voorbeeld**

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

Stuur voor een balkenelement een getal tussen `0.0` en `1.0` in plaats van een reeks:

```javascript
// batterij 0–100 % → balk vulniveau 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

De Web UI toont ook een **ioBroker Blockly Tipp**-vak (in de ingebouwde API-tester)
met de exacte HTTP POST voor een Blockly-blok.

---

## 2. Home Assistant

Home Assistant gebruikt een `rest_command` om waarden te sturen en optioneel een
`rest`-sensor om de firmware-info van het apparaat uit te lezen.

**Waarden sturen — `configuration.yaml`**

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

**Firmware-info uitlezen als sensor — `configuration.yaml`**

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

**Aanroepen vanuit een automatisering — `automation.yaml`**

```yaml
- alias: "ESP Display — woonkamertemperatuur"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — batterijniveau"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Na het bewerken van de YAML laadt u deze opnieuw via Ontwikkelaarshulpmiddelen → YAML,
of herstart u Home Assistant.

---

## 3. Node-RED

Een Node-RED-flow zet elke binnenkomende waarde om in een `POST /api/value/<name>`-aanroep.

**Flowstructuur**

```
[ trigger ] → [ function: opmaken ] → [ http request: POST ]
```

- **Trigger** — een `inject`-knoop voor testen, of een `mqtt in`-/sensorknoop in
  productie.
- **Function** — omhult de waarde in de verzoekbody:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — methode `POST`, URL `http://192.168.1.42/api/value/temp`.

Importeer de kant-en-klare flow uit
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) via het Node-RED-menu
→ **Import**. Pas daarna het IP-adres en de elementnaam aan.

Gebruik voor updates met hoge frequentie een **websocket out**-knoop die wijst naar
`ws://192.168.1.42/ws` en stuur `{ "name": "temp", "value": "…" }` in plaats van REST.

---

## 4. Opmerkingen over persistentie en updatefrequentie

- **Persistentie** — `POST /api/value/<name>` en WebSocket-updates veranderen het scherm
  direct, maar worden **niet** naar flash geschreven. Na een herstart toont het element
  zijn laatste *opgeslagen* waarde. Roep `POST /api/save` aan als u wilt dat de
  recentst gestuurde waarden een herstart overleven — maar doe dit spaarzaam, want flash
  heeft een beperkt aantal schrijfcycli.
- **Updatefrequentie** — houd waarde-pushes op een redelijk tempo; enkele per seconde is
  prima. Gebruik voor kortere tussenpozen dan ~10 Hz bij voorkeur het WebSocket-eindpunt —
  zie [API-referentie — WebSocket](api.md#12-websocket).
- **Geen authenticatie** — het apparaat heeft geen toegangscontrole. Gebruik het uitsluitend
  op een vertrouwd lokaal netwerk. Zie [SECURITY.md](../../SECURITY.md).
