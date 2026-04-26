# API-referentie

[← Terug naar de Nederlandse handleiding](README.md)

## Inhoudsopgave

1. [Overzicht](#1-overzicht)
2. [Authenticatie](#2-authenticatie)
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
13. [Integratievoorbeelden](#13-integratievoorbeelden)

---

## 1. Overzicht

Alle REST-eindpunten worden aangeboden op **poort 80** op:

```
http://<apparaat-ip>/api/
```

- **Inhoudstype:** alle verzoek- en responsbodies zijn `application/json`
  tenzij anders vermeld.
- **CORS:** alle oorsprongen zijn toegestaan (`Access-Control-Allow-Origin: *`). CORS
  preflight `OPTIONS`-verzoeken worden automatisch afgehandeld en retourneren `204 No
  Content`.
- **Geen HTTPS / TLS:** de firmware gebruikt gewoon HTTP. Gebruik uitsluitend op
  vertrouwde lokale netwerken. Zie [Beveiliging](#2-authenticatie) hieronder.

---

## 2. Authenticatie

Er is geen authenticatiemechanisme in de huidige firmware. Elk apparaat op hetzelfde
netwerk kan de displayconfiguratie lezen en wijzigen. Stel het apparaat **niet** rechtstreeks
bloot aan het internet.

Zie [../../SECURITY.md](../../SECURITY.md) voor het beveiligingsbeleid van het project
en het contactadres voor verantwoorde openbaarmaking.

---

## 3. GET /api/info

Retourneert de firmwareversie en metagegevens over de displayhardware.

**Verzoek**

```bash
curl http://192.168.1.42/api/info
```

**Antwoord — 200 OK**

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

| Veld | Type | Beschrijving |
|---|---|---|
| `version` | string | Firmwareversie uit `version.h` |
| `buildDate` | string | Builddatum uit `version.h` |
| `board` | string | PlatformIO env-naam, ingesteld via de buildflag `FIRMWARE_BOARD` |
| `width` | number | Schermbreedte in pixels |
| `height` | number | Schermhoogte in pixels |
| `displayDriver` | string | U8g2-stuurprogrammanaam (bijv. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Ruwe framebuffergrootte in bytes (`breedte × hoogte / 8`) |

---

## 4. GET /api/elements

Retourneert de volledige lijst van alle elementen die momenteel in het geheugen staan.

**Verzoek**

```bash
curl http://192.168.1.42/api/elements
```

**Antwoord — 200 OK**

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

De array bevat altijd alle elementen, inclusief systeemelementen. De volgorde
correspondeert met de interne elementenvector (invoegvolgorde, met systeemelementen
die door `ensureSystemElements()` aan het einde worden toegevoegd als ze nog niet aanwezig zijn).

---

## 5. POST /api/elements

Maak een nieuw element aan.

**Verzoek**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Bodyschema**

`name` en `type` zijn altijd vereist. Aanvullende velden zijn afhankelijk van het
elementtype (zie [Elementreferentie](elements.md) voor standaardinstellingen en
toegestane waarden per type). Weggelaten optionele velden gebruiken de standaardinstellingen
van de firmware.

**Antwoorden**

| Status | Betekenis |
|---|---|
| 201 Created | Element aangemaakt. Body: volledige element-JSON (zelfde als GET /api/elements-item). |
| 400 Bad Request | Ontbrekende `name` of `type`, of onparseerbare JSON. |
| 409 Conflict | Er bestaat al een element met die naam. |
| 507 Insufficient Storage | De elementenlijst heeft `MAX_ELEMENTS` (20) bereikt. |

**Voorbeeld — een bar-element aanmaken**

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

Werk een of meer eigenschappen van een bestaand element bij. Het element wordt
geïdentificeerd via de naam in het URL-pad.

**URL-codering:** spaties in elementnamen moeten als `%20` worden geprocentcodeerd.
Alfanumerieke namen (bijv. `temp`, `sys_ip`) hebben geen codering nodig.

**Verzoek**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Alleen de in de body opgegeven velden worden bijgewerkt; alle andere eigenschappen
blijven ongewijzigd.

**Antwoorden**

| Status | Betekenis |
|---|---|
| 200 OK | Update toegepast. Body: volledige bijgewerkte element-JSON. |
| 400 Bad Request | Onparseerbare JSON-body. |
| 404 Not Found | Er bestaat geen element met die naam. |

---

## 7. DELETE /api/elements/\<name\>

Verwijder een element op naam.

**Verzoek**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Antwoorden**

| Status | Betekenis |
|---|---|
| 200 OK | Element verwijderd. Body: `{"ok":true}`. |
| 404 Not Found | Er bestaat geen element met die naam. |

**Opmerking over systeemelementen:** Systeemelementen (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) kunnen via dit eindpunt worden verwijderd en
retourneren `200 OK`. Ze worden echter automatisch opnieuw aangemaakt op hun standaard-
posities bij de volgende herstart door `ensureSystemElements()`. Om een systeemelement
te verbergen zonder het te verwijderen, stelt u `visible` in op `false` via
`PUT /api/elements/<name>` met body `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Snel eindpunt voor het bijwerken van alleen de waarde van een element. Lichter dan een
volledige `PUT` — bedoeld voor het pushen van sensorwaarden met hoge frequentie.

**Verzoek**

```bash
# Waarde van een tekstelement instellen
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Vulniveau van een bar-element instellen (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Waardebetekenis**

- **tekstelementen:** `value` wordt opgeslagen als een reeks. Numerieke JSON-waarden
  worden opgemaakt met twee decimalen (bijv. `22.8` wordt `"22.80"`).
- **bar-elementen:** `value` is een float begrensd tot `[0.0, 1.0]`. `0.0` = leeg,
  `1.0` = vol.

**Antwoorden**

| Status | Betekenis |
|---|---|
| 200 OK | Waarde bijgewerkt. Body: `{"ok":true}`. |
| 404 Not Found | Er bestaat geen element met die naam. |

**Opmerking:** `/api/value/<name>` slaat **niet** automatisch op in LittleFS. Roep
`POST /api/save` aan na een reeks waarde-updates als persistentie over herstarts
vereist is.

---

## 9. POST /api/import

Vervang alle elementen in bulk door een nieuwe set die als JSON-array wordt aangeleverd.

**Verzoek**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

De body moet een JSON-array zijn van elementobjecten die hetzelfde schema volgen als
`POST /api/elements`. Gedeeltelijke elementobjecten zijn toegestaan; ontbrekende velden
vallen terug op de standaardinstellingen van de firmware.

**Gedrag**

1. Alle bestaande elementen worden uit het geheugen verwijderd.
2. Elementen uit de verzoekbody worden op volgorde geladen.
3. `ensureSystemElements()` wordt uitgevoerd om ontbrekende systeemelementen opnieuw aan te maken.
4. De resulterende elementenlijst wordt onmiddellijk opgeslagen in LittleFS.

**Antwoorden**

| Status | Betekenis |
|---|---|
| 200 OK | Import voltooid. Body: `{"ok":true,"count":<n>}` waarbij `n` het definitieve aantal elementen is. |
| 400 Bad Request | Body is geen geldige JSON-array, of body ontbreekt. |

---

## 10. POST /api/save

Sla de huidige in-memory elementenlijst op in LittleFS (`/config.json`).

**Verzoek**

```bash
curl -X POST http://192.168.1.42/api/save
```

Er is geen verzoekbody vereist.

**Antwoord — 200 OK**

```json
{"ok":true}
```

**Wanneer aan te roepen:** de firmware slaat automatisch op bij `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` en
`POST /api/import`. Er wordt **niet** automatisch opgeslagen bij `POST /api/value/<name>`
of bij WebSocket-waarde-updates. Roep `/api/save` expliciet aan na waarde-only-updates
als u wilt dat de nieuwe waarden een herstart overleven.

---

## 11. GET /api/display

Retourneert de ruwe inhoud van de OLED-framebuffer als een binaire octet-stroom.

**Verzoek**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Antwoord — 200 OK**

- Content-Type: `application/octet-stream`
- Bodygrootte: `bufferSize` bytes (bijv. 1024 bytes voor een 128×64-scherm, 768 bytes
  voor een 128×48 Nokia 5110)

**Bufferindeling (U8g2-paginagebonden formaat)**

De buffer is georganiseerd in horizontale "pagina's" van 8 pixels hoog:

```
pages    = height / 8          (bijv. 8 voor een 128×64-scherm)
per page = width bytes         (bijv. 128 bytes)
total    = pages × width bytes (bijv. 1024 bytes)
```

Binnen elke pagina vertegenwoordigt byte-index `col` (0 … width-1) de 8 verticale
pixels op kolom `col`. Bit 0 van elke byte is de bovenste pixel van de pagina, bit 7
is de onderste pixel.

**503 Service Unavailable** wordt geretourneerd als het displaysubsysteem nog niet
is geïnitialiseerd.

**Voorbeeld — weergeven met Python + Pillow**

Zie `scripts/render_display.py` in de repositoryroot voor een direct uitvoerbaar
script dat de framebuffer ophaalt, de pagina-indeling decodeert en een PNG opslaat.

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

Het WebSocket-eindpunt accepteert JSON-gecodeerde berichten om elementwaarden en
-eigenschappen bij te werken. Hetzelfde eindpunt wordt door de web UI gebruikt voor
live canvas-updates (de firmware pusht framebuffergegevens naar alle verbonden clients
bij elke rendercyclus).

### Berichtformaat (client → apparaat)

```json
{
  "name": "<element-naam>",
  "value": "<nieuwe-waarde>",
  "<eigenschap>": "<nieuwe-waarde>"
}
```

- `name` is altijd vereist.
- `value` activeert de snelle waarde-update (zelfde logica als
  `POST /api/value/<name>`).
- Aanvullende eigenschapssleutels (bijv. `x`, `y`, `fontSize`, `visible`) worden
  toegepast via `updateFromJson()` — equivalent aan een `PUT /api/elements/<name>`-body.
- U kunt de waarde en andere eigenschappen in één bericht bijwerken.

### Antwoord (apparaat → client)

```json
{"ok": true}
```

of bij een fout:

```json
{"error": "<reden>"}
```

Mogelijke foutreeksen: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Voorbeeld in browser JavaScript

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.addEventListener("open", () => {
  // Elke 2 seconden een sensorwaarde pushen
  setInterval(() => {
    const reading = (Math.random() * 30 + 15).toFixed(1) + " °C";
    ws.send(JSON.stringify({ name: "temp", value: reading }));
  }, 2000);
});

ws.addEventListener("message", (event) => {
  const msg = JSON.parse(event.data);
  if (msg.error) console.error("WS-fout:", msg.error);
});
```

### Python-voorbeeld (websocket-client-bibliotheek)

```python
import json
import time
import websocket  # pip install websocket-client

def on_message(ws, message):
    print("Response:", message)

def on_open(ws):
    # Temperatuurwaarde verzenden
    ws.send(json.dumps({"name": "temp", "value": "22.5 °C"}))
    # Ook het element verplaatsen en het lettertype wijzigen
    ws.send(json.dumps({"name": "temp", "x": 0, "y": 50, "fontSize": "medium"}))

ws_app = websocket.WebSocketApp(
    "ws://192.168.1.42/ws",
    on_message=on_message,
    on_open=on_open,
)
ws_app.run_forever()
```

---

## 13. Integratievoorbeelden

### ioBroker

De repositoryroot bevat `iobroker_example.ts` — een kant-en-klaar ioBroker
TypeScript-script dat datapuntwaarden koppelt aan elementupdates via
`POST /api/value/<name>`. Open het in uw ioBroker **Script Engine** (TypeScript-modus)
en pas het IP-adres en de datapunt-ID's aan uw installatie aan.

Het script demonstreert:
- Het lezen van een sensordatapunt bij wijziging en het pushen van de opgemaakte waarde via REST.
- Het bijwerken van het vulniveau van een bar-element proportioneel aan een numeriek bereik.
- Het periodiek aanroepen van `POST /api/save` om de laatst bekende waarden te bewaren.

### Home Assistant

**Een waarde naar het scherm pushen:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Roep `service: rest_command.display_temp` aan vanuit een automatisering telkens wanneer
de temperatuursensor wijzigt.

**De firmwareinfo als sensor uitlezen:**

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

Een minimale Node-RED-flow voor live scherm-updates:

1. **MQTT-In** (of **Inject**)-knoop — activeert wanneer een sensorwaarde binnenkomt.
2. **Function**-knoop — formatteert de payload:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. **HTTP-Request**-knoop — methode `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Voor WebSocket-integratie vervangt u de HTTP-Request-knoop door een
**WebSocket-Out**-knoop die wijst naar `ws://192.168.1.42/ws` en omsluit u de payload
met de elementnaam:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Volledig voorbeeld met `requests` voor REST en `websocket-client` voor WebSocket:

```python
import requests
import json
import time
import websocket

BASE = "http://192.168.1.42"

# ── REST: een element aanmaken ───────────────────────────────────────────────
resp = requests.post(f"{BASE}/api/elements", json={
    "name": "humidity",
    "type": "text",
    "x": 0,
    "y": 50,
    "fontSize": "small",
    "value": "--"
})
print(resp.status_code, resp.json())  # 201 of 409 als het al bestaat

# ── REST: een waarde bijwerken ────────────────────────────────────────────────
for i in range(5):
    humidity = 40 + i * 3
    r = requests.post(f"{BASE}/api/value/humidity",
                      json={"value": f"{humidity} %"})
    print(r.json())
    time.sleep(1)

# ── REST: opslaan naar flash ──────────────────────────────────────────────────
requests.post(f"{BASE}/api/save")

# ── WebSocket: updates met hoge frequentie ────────────────────────────────────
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
