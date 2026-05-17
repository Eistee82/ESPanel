# Guida all'integrazione

[← Torna al manuale italiano](README.md)

Collegare ESP.IoT.Display a un sistema di home automation inviando valori agli
elementi del display ogni volta che un valore sorgente cambia. Ogni integrazione
si basa sulle stesse due idee:

- **Creare l'elemento una volta** — nell'interfaccia Web o tramite
  `POST /api/elements`. L'elemento mantiene la sua posizione, il font e il tipo.
- **Inviare il valore al cambiamento** — inviare `POST /api/value/<name>` (o
  un messaggio WebSocket) con il nuovo valore. Gli elementi di testo accettano
  una stringa; gli elementi barra accettano un numero compreso tra `0.0` e `1.0`.

I file pronti all'uso per ogni piattaforma di seguito si trovano nella
directory [`examples/`](../../examples/) del repository.

## Indice

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Note sulla persistenza e la frequenza di aggiornamento](#4-note-sulla-persistenza-e-la-frequenza-di-aggiornamento)

---

## 1. ioBroker

ioBroker invia i valori degli stati al display tramite uno script JavaScript.

**Prerequisiti**

- L'adattatore **JavaScript** (Script Engine) è installato.
- Gli elementi del display che si desidera alimentare esistono già — crearli
  prima nell'interfaccia Web (ad esempio un elemento `text` denominato `temp`).

**Procedura**

1. Nell'interfaccia di amministrazione di ioBroker aprire **Scripts**.
2. Creare un nuovo script di tipo **JavaScript**.
3. Incollare il contenuto di [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Impostare `ESP32_IP` sull'indirizzo IP del dispositivo.
5. Modificare l'elenco `MAPPINGS` — una voce per stato ioBroker → elemento display.
6. Salvare e avviare lo script.

**Esempio minimale**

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

Per un elemento barra, inviare un numero compreso tra `0.0` e `1.0` invece di
una stringa:

```javascript
// batteria 0–100 % → riempimento barra 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

L'interfaccia Web mostra anche un riquadro **ioBroker Blockly Tipp** (nel
tester API integrato) con l'esatto HTTP POST per un blocco Blockly.

---

## 2. Home Assistant

Home Assistant utilizza un `rest_command` per inviare valori e, opzionalmente,
un sensore `rest` per leggere le informazioni del firmware del dispositivo.

**Invio di valori — `configuration.yaml`**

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

**Lettura delle informazioni del firmware come sensore — `configuration.yaml`**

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

**Chiamata da un'automazione — `automation.yaml`**

```yaml
- alias: "ESP Display — temperatura del soggiorno"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — livello batteria"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Dopo aver modificato il YAML, ricaricarlo da Developer Tools → YAML, o
riavviare Home Assistant.

---

## 3. Node-RED

Un flusso Node-RED trasforma qualsiasi valore in ingresso in una chiamata
`POST /api/value/<name>`.

**Struttura del flusso**

```
[ trigger ] → [ function: format ] → [ http request: POST ]
```

- **Trigger** — un nodo `inject` per i test, o un nodo `mqtt in` / sensore
  in produzione.
- **Function** — racchiude il valore nel corpo della richiesta:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — metodo `POST`, URL `http://192.168.1.42/api/value/temp`.

Importare il flusso già pronto da
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) tramite il
menu Node-RED → **Import**. Adattare in seguito l'indirizzo IP e il nome
dell'elemento.

Per aggiornamenti ad alta frequenza utilizzare un nodo **websocket out**
puntato a `ws://192.168.1.42/ws` e inviare `{ "name": "temp", "value": "…" }`
invece.

---

## 4. Note sulla persistenza e la frequenza di aggiornamento

- **Persistenza** — `POST /api/value/<name>` e gli aggiornamenti WebSocket
  modificano il display immediatamente ma **non** vengono scritti nel flash.
  Dopo un riavvio l'elemento mostra il suo ultimo valore *salvato*. Chiamare
  `POST /api/save` se si desidera che gli ultimi valori inviati sopravvivano
  a un riavvio — ma farlo con parsimonia, poiché il flash ha un budget limitato
  di cicli di scrittura.
- **Frequenza di aggiornamento** — mantenere gli invii di valori a una
  frequenza ragionevole; qualche volta al secondo va bene. Per raffiche più
  veloci di ~10 Hz preferire l'endpoint WebSocket — vedere
  [Riferimento API — WebSocket](api.md#12-websocket).
- **Nessuna autenticazione** — il dispositivo non ha controllo degli accessi.
  Utilizzarlo solo su una rete locale affidabile. Vedere
  [SECURITY.md](../../SECURITY.md).
