# Riferimento API

[← Torna al manuale italiano](README.md)

## Indice

1. [Panoramica](#1-panoramica)
2. [Autenticazione](#2-autenticazione)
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
13. [Ricette di integrazione](#13-ricette-di-integrazione)

---

## 1. Panoramica

Tutti gli endpoint REST sono serviti sulla **porta 80** su:

```
http://<device-ip>/api/
```

- **Content type:** tutti i corpi delle richieste e delle risposte sono
  `application/json` salvo diversa indicazione.
- **CORS:** tutte le origini sono consentite
  (`Access-Control-Allow-Origin: *`). Le richieste CORS preflight `OPTIONS`
  vengono gestite automaticamente e restituiscono `204 No Content`.
- **Nessun HTTPS / TLS:** il firmware utilizza HTTP semplice. Utilizzare solo
  su reti locali affidabili. Vedere [Sicurezza](#2-autenticazione) di seguito.

---

## 2. Autenticazione

Nel firmware corrente non è presente alcun meccanismo di autenticazione.
Qualsiasi dispositivo sulla stessa rete può leggere e modificare la
configurazione del display. **Non** esporre il dispositivo direttamente a
Internet.

Vedere [../../SECURITY.md](../../SECURITY.md) per la politica di sicurezza del
progetto e il contatto per la segnalazione responsabile.

---

## 3. GET /api/info

Restituisce la versione del firmware e i metadati dell'hardware del display.

**Richiesta**

```bash
curl http://192.168.1.42/api/info
```

**Risposta — 200 OK**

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

| Campo | Tipo | Descrizione |
|---|---|---|
| `version` | string | Versione del firmware da `version.h` |
| `buildDate` | string | Data di compilazione da `version.h` |
| `board` | string | Nome dell'env PlatformIO, impostato dal flag di compilazione `FIRMWARE_BOARD` |
| `width` | number | Larghezza del display in pixel |
| `height` | number | Altezza del display in pixel |
| `displayDriver` | string | Nome del driver U8g2 (ad es. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Dimensione del framebuffer grezzo in byte (`larghezza × altezza / 8`) |

---

## 4. GET /api/elements

Restituisce l'elenco completo di tutti gli elementi attualmente in memoria.

**Richiesta**

```bash
curl http://192.168.1.42/api/elements
```

**Risposta — 200 OK**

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

L'array contiene sempre tutti gli elementi, inclusi gli elementi di sistema.
L'ordine corrisponde al vettore interno degli elementi (ordine di inserimento,
con gli elementi di sistema aggiunti da `ensureSystemElements()` alla fine se
non già presenti).

---

## 5. POST /api/elements

Crea un nuovo elemento.

**Richiesta**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Schema del corpo**

`name` e `type` sono sempre obbligatori. I campi aggiuntivi dipendono dal
tipo di elemento (vedere [Riferimento Elementi](elements.md) per i valori
predefiniti e i valori consentiti per tipo). I campi opzionali omessi
utilizzano i valori predefiniti del firmware.

**Risposte**

| Stato | Significato |
|---|---|
| 201 Created | Elemento creato. Corpo: JSON completo dell'elemento (come un elemento di GET /api/elements). |
| 400 Bad Request | `name` o `type` mancante, o JSON non analizzabile. |
| 409 Conflict | Esiste già un elemento con quel nome. |
| 507 Insufficient Storage | L'elenco degli elementi ha raggiunto `MAX_ELEMENTS` (20). |

**Esempio — crea un elemento barra**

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

Aggiorna una o più proprietà di un elemento esistente. L'elemento è
identificato dal suo nome nel percorso URL.

**Codifica URL:** gli spazi nei nomi degli elementi devono essere codificati
in percentuale come `%20`. I nomi alfanumerici (ad es. `temp`, `sys_ip`) non
richiedono codifica.

**Richiesta**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Vengono aggiornati solo i campi forniti nel corpo; tutte le altre proprietà
rimangono invariate.

**Risposte**

| Stato | Significato |
|---|---|
| 200 OK | Aggiornamento applicato. Corpo: JSON completo dell'elemento aggiornato. |
| 400 Bad Request | Corpo JSON non analizzabile. |
| 404 Not Found | Non esiste alcun elemento con quel nome. |

---

## 7. DELETE /api/elements/\<name\>

Rimuove un elemento per nome.

**Richiesta**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Risposte**

| Stato | Significato |
|---|---|
| 200 OK | Elemento rimosso. Corpo: `{"ok":true}`. |
| 404 Not Found | Non esiste alcun elemento con quel nome. |

**Nota sugli elementi di sistema:** gli elementi di sistema (`sys_ip`,
`sys_rssi`, `sys_uptime`, `sys_datetime`, `sys_wifi`) possono essere eliminati
tramite questo endpoint e restituiranno `200 OK`. Tuttavia, vengono ricreati
automaticamente nelle loro posizioni predefinite al prossimo riavvio da
`ensureSystemElements()`. Per nascondere un elemento di sistema senza
eliminarlo, impostare `visible` su `false` tramite
`PUT /api/elements/<name>` con corpo `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Endpoint fast-path per aggiornare solo il valore di un elemento. Più leggero
di un `PUT` completo — pensato per invii di valori di sensori ad alta
frequenza.

**Richiesta**

```bash
# Imposta il valore di un elemento di testo
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Imposta il livello di riempimento di un elemento barra (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Semantica del valore**

- **Elementi text:** `value` viene memorizzato come stringa. I valori JSON
  numerici sono formattati con due cifre decimali (ad es. `22.8` diventa
  `"22.80"`).
- **Elementi bar:** `value` è un float limitato a `[0.0, 1.0]`. `0.0` = vuoto,
  `1.0` = pieno.

**Risposte**

| Stato | Significato |
|---|---|
| 200 OK | Valore aggiornato. Corpo: `{"ok":true}`. |
| 404 Not Found | Non esiste alcun elemento con quel nome. |

**Nota:** `/api/value/<name>` **non** salva automaticamente in LittleFS.
Chiamare `POST /api/save` dopo una serie di aggiornamenti dei valori se la
persistenza tra i riavvii è necessaria.

---

## 9. POST /api/import

Sostituisce in blocco tutti gli elementi con un nuovo set fornito come array
JSON.

**Richiesta**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Il corpo deve essere un array JSON di oggetti elemento seguendo lo stesso
schema di `POST /api/elements`. Sono consentiti oggetti elemento parziali; i
campi mancanti ricadono sui valori predefiniti del firmware.

**Comportamento**

1. Tutti gli elementi esistenti vengono rimossi dalla memoria.
2. Gli elementi del corpo della richiesta vengono caricati in ordine.
3. `ensureSystemElements()` viene eseguito per ricreare gli elementi di sistema
   mancanti.
4. L'elenco degli elementi risultante viene salvato immediatamente in LittleFS.

**Risposte**

| Stato | Significato |
|---|---|
| 200 OK | Importazione completata. Corpo: `{"ok":true,"count":<n>}` dove `n` è il numero finale di elementi. |
| 400 Bad Request | Il corpo non è un array JSON valido, o il corpo è assente. |

---

## 10. POST /api/save

Persiste l'elenco corrente degli elementi in memoria in LittleFS
(`/config.json`).

**Richiesta**

```bash
curl -X POST http://192.168.1.42/api/save
```

Nessun corpo della richiesta è necessario.

**Risposta — 200 OK**

```json
{"ok":true}
```

**Quando chiamare:** il firmware salva automaticamente su
`POST /api/elements`, `PUT /api/elements/<name>`,
`DELETE /api/elements/<name>` e `POST /api/import`. **Non** salva
automaticamente su `POST /api/value/<name>` o sugli aggiornamenti dei valori
tramite WebSocket. Chiamare `/api/save` esplicitamente dopo aggiornamenti
solo-valore se si desidera che i nuovi valori sopravvivano a un riavvio.

---

## 11. GET /api/display

Restituisce il contenuto grezzo del framebuffer OLED come flusso di ottetti
binari.

**Richiesta**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Risposta — 200 OK**

- Content-Type: `application/octet-stream`
- Dimensione del corpo: byte `bufferSize` (ad es. 1024 byte per un display
  128×64, 768 byte per un Nokia 5110 128×48)

**Layout del buffer (formato a pagine U8g2)**

Il buffer è organizzato in "pagine" orizzontali di 8 pixel di altezza:

```
pages    = height / 8          (ad es. 8 per un display 128×64)
per page = width bytes         (ad es. 128 byte)
total    = pages × width bytes (ad es. 1024 byte)
```

All'interno di ogni pagina, l'indice di byte `col` (0 … width-1) rappresenta
gli 8 pixel verticali alla colonna `col`. Il bit 0 di ogni byte è il pixel
superiore della pagina, il bit 7 è il pixel inferiore.

**503 Service Unavailable** viene restituito se il sottosistema del display
non è ancora inizializzato.

**Esempio — rendering con Python + Pillow**

Vedere `scripts/render_display.py` nella radice del repository per uno script
pronto all'uso che recupera il framebuffer, decodifica il layout a pagine e
salva un PNG.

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

L'endpoint WebSocket accetta messaggi codificati in JSON per aggiornare i
valori e le proprietà degli elementi. Lo stesso endpoint viene utilizzato
dall'interfaccia web per gli aggiornamenti in tempo reale del canvas (il
firmware invia i dati del framebuffer a tutti i client connessi ad ogni ciclo
di rendering).

### Formato del messaggio (client → dispositivo)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` è sempre obbligatorio.
- `value` attiva l'aggiornamento del valore fast-path (stessa logica di
  `POST /api/value/<name>`).
- Qualsiasi chiave di proprietà aggiuntiva (ad es. `x`, `y`, `fontSize`,
  `visible`) viene applicata tramite `updateFromJson()` — equivalente a un
  corpo di `PUT /api/elements/<name>`.
- È possibile aggiornare il valore e altre proprietà in un singolo messaggio.

### Risposta (dispositivo → client)

```json
{"ok": true}
```

o, in caso di errore:

```json
{"error": "<reason>"}
```

Stringhe di errore possibili: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Esempio JavaScript nel browser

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

### Esempio Python (libreria websocket-client)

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

## 13. Ricette di integrazione

### ioBroker

La radice del repository contiene `iobroker_example.ts` — uno script
TypeScript ioBroker pronto all'uso che mappa i valori dei data-point agli
aggiornamenti degli elementi tramite `POST /api/value/<name>`. Aprirlo nel
proprio **Script Engine** ioBroker (modalità TypeScript) e adattare l'indirizzo
IP e gli ID dei data-point alla propria installazione.

Lo script dimostra:
- Lettura di un data-point di sensore al cambiamento e invio del valore
  formattato tramite REST.
- Aggiornamento del livello di riempimento di un elemento barra proporzionale
  a un intervallo numerico.
- Chiamata periodica di `POST /api/save` per persistere gli ultimi valori noti.

### Home Assistant

**Inviare un valore al display:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Chiamare `service: rest_command.display_temp` da un'automazione ogni volta
che il sensore di temperatura cambia.

**Leggere le informazioni del firmware come sensore:**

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

Un flusso Node-RED minimale per aggiornamenti in tempo reale del display:

1. Nodo **MQTT-In** (o **Inject**) — si attiva quando arriva un valore di
   sensore.
2. Nodo **Function** — formatta il payload:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Nodo **HTTP-Request** — metodo `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Per l'integrazione WebSocket, sostituire il nodo HTTP-Request con un nodo
**WebSocket-Out** puntato a `ws://192.168.1.42/ws` e racchiudere il payload
con il nome dell'elemento:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Esempio completo con `requests` per REST e `websocket-client` per WebSocket:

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
