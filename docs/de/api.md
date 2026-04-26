# API-Referenz

[← Zurück zum Benutzerhandbuch](README.md)

## Inhaltsverzeichnis

1. [Übersicht](#1-übersicht)
2. [Authentifizierung](#2-authentifizierung)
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
13. [Integrationsbeispiele](#13-integrationsbeispiele)

---

## 1. Übersicht

Alle REST-Endpunkte werden auf **Port 80** bereitgestellt unter:

```
http://<device-ip>/api/
```

- **Content-Type:** Alle Anfrage- und Antwortkörper sind `application/json`,
  sofern nicht anders angegeben.
- **CORS:** Alle Ursprünge sind erlaubt (`Access-Control-Allow-Origin: *`).
  CORS-Preflight-`OPTIONS`-Anfragen werden automatisch verarbeitet und liefern
  `204 No Content`.
- **Kein HTTPS / TLS:** Die Firmware nutzt reines HTTP. Verwenden Sie das Gerät
  nur in vertrauenswürdigen lokalen Netzwerken. Siehe
  [Sicherheit](#2-authentifizierung) weiter unten.

---

## 2. Authentifizierung

In der aktuellen Firmware gibt es keinen Authentifizierungsmechanismus. Jedes
Gerät im selben Netzwerk kann die Display-Konfiguration lesen und ändern.
Stellen Sie das Gerät **nicht** direkt ins Internet.

Die Sicherheitsrichtlinie des Projekts und den Kontakt für verantwortungsvolle
Offenlegung finden Sie unter [../../SECURITY.md](../../SECURITY.md).

---

## 3. GET /api/info

Gibt die Firmware-Version und Display-Hardware-Metadaten zurück.

**Anfrage**

```bash
curl http://192.168.1.42/api/info
```

**Antwort — 200 OK**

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

| Feld | Typ | Beschreibung |
|---|---|---|
| `version` | string | Firmware-Version aus `version.h` |
| `buildDate` | string | Build-Datum aus `version.h` |
| `board` | string | PlatformIO-Umgebungsname, gesetzt durch das Build-Flag `FIRMWARE_BOARD` |
| `width` | number | Display-Breite in Pixeln |
| `height` | number | Display-Höhe in Pixeln |
| `displayDriver` | string | U8g2-Treibername (z. B. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Rohe Framebuffer-Größe in Bytes (`Breite × Höhe / 8`) |

---

## 4. GET /api/elements

Gibt die vollständige Liste aller aktuell im Arbeitsspeicher befindlichen
Elemente zurück.

**Anfrage**

```bash
curl http://192.168.1.42/api/elements
```

**Antwort — 200 OK**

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

Das Array enthält stets alle Elemente einschließlich der System-Elemente. Die
Reihenfolge entspricht dem internen Element-Vektor (Einfügereihenfolge, wobei
System-Elemente durch `ensureSystemElements()` am Ende hinzugefügt werden,
falls noch nicht vorhanden).

---

## 5. POST /api/elements

Ein neues Element erstellen.

**Anfrage**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Body-Schema**

`name` und `type` sind stets erforderlich. Weitere Felder hängen vom
Elementtyp ab (siehe [Element-Referenz](elements.md) für typspezifische
Standardwerte und erlaubte Werte). Ausgelassene optionale Felder verwenden
die Firmware-Standardwerte.

**Antworten**

| Status | Bedeutung |
|---|---|
| 201 Created | Element erstellt. Body: vollständiges Element-JSON (wie ein Eintrag von GET /api/elements). |
| 400 Bad Request | `name` oder `type` fehlt, oder JSON nicht parsebar. |
| 409 Conflict | Ein Element mit diesem Namen existiert bereits. |
| 507 Insufficient Storage | Die Elementliste hat `MAX_ELEMENTS` (20) erreicht. |

**Beispiel — Balkenelement erstellen**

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

Eine oder mehrere Eigenschaften eines bestehenden Elements aktualisieren.
Das Element wird über seinen Namen im URL-Pfad identifiziert.

**URL-Kodierung:** Leerzeichen in Elementnamen müssen als `%20` prozentkodiert
werden. Alphanumerische Namen (z. B. `temp`, `sys_ip`) benötigen keine Kodierung.

**Anfrage**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Nur die im Body angegebenen Felder werden aktualisiert; alle anderen
Eigenschaften bleiben unverändert.

**Antworten**

| Status | Bedeutung |
|---|---|
| 200 OK | Aktualisierung angewendet. Body: vollständiges aktualisiertes Element-JSON. |
| 400 Bad Request | JSON-Body nicht parsebar. |
| 404 Not Found | Kein Element mit diesem Namen vorhanden. |

---

## 7. DELETE /api/elements/\<name\>

Ein Element anhand seines Namens entfernen.

**Anfrage**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Antworten**

| Status | Bedeutung |
|---|---|
| 200 OK | Element entfernt. Body: `{"ok":true}`. |
| 404 Not Found | Kein Element mit diesem Namen vorhanden. |

**Hinweis zu System-Elementen:** System-Elemente (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) können über diesen Endpunkt
gelöscht werden und liefern `200 OK`. Sie werden jedoch beim nächsten Neustart
durch `ensureSystemElements()` automatisch an ihren Standardpositionen neu
erstellt. Um ein System-Element auszublenden ohne es zu löschen, setzen Sie
`visible` auf `false` über `PUT /api/elements/<name>` mit Body `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Schnellpfad-Endpunkt zum ausschließlichen Aktualisieren des Werts eines
Elements. Schlanker als ein vollständiger `PUT` — gedacht für hochfrequente
Sensor-Wert-Übertragungen.

**Anfrage**

```bash
# Wert eines Text-Elements setzen
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Füllstand eines Balken-Elements setzen (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Wert-Semantik**

- **Text-Elemente:** `value` wird als Zeichenkette gespeichert. Numerische
  JSON-Werte werden mit zwei Dezimalstellen formatiert (z. B. wird `22.8`
  zu `"22.80"`).
- **Balken-Elemente:** `value` ist ein Float, begrenzt auf `[0.0, 1.0]`.
  `0.0` = leer, `1.0` = voll.

**Antworten**

| Status | Bedeutung |
|---|---|
| 200 OK | Wert aktualisiert. Body: `{"ok":true}`. |
| 404 Not Found | Kein Element mit diesem Namen vorhanden. |

**Hinweis:** `/api/value/<name>` speichert **nicht** automatisch in LittleFS.
Rufen Sie `POST /api/save` auf, nachdem Sie mehrere Wertaktualisierungen
vorgenommen haben, wenn die Persistenz über Neustarts hinweg erforderlich ist.

---

## 9. POST /api/import

Alle Elemente durch einen neuen Satz ersetzen, der als JSON-Array übergeben wird.

**Anfrage**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Der Body muss ein JSON-Array von Element-Objekten gemäß demselben Schema wie
`POST /api/elements` sein. Teilweise Element-Objekte sind erlaubt; fehlende
Felder werden auf die Firmware-Standardwerte zurückgesetzt.

**Verhalten**

1. Alle bestehenden Elemente werden aus dem Arbeitsspeicher entfernt.
2. Die Elemente aus dem Anfrage-Body werden der Reihe nach geladen.
3. `ensureSystemElements()` wird aufgerufen, um fehlende System-Elemente
   neu zu erstellen.
4. Die resultierende Elementliste wird sofort in LittleFS gespeichert.

**Antworten**

| Status | Bedeutung |
|---|---|
| 200 OK | Import abgeschlossen. Body: `{"ok":true,"count":<n>}`, wobei `n` die finale Elementanzahl ist. |
| 400 Bad Request | Body ist kein gültiges JSON-Array oder fehlt. |

---

## 10. POST /api/save

Die aktuelle In-Memory-Elementliste in LittleFS (`/config.json`) persistieren.

**Anfrage**

```bash
curl -X POST http://192.168.1.42/api/save
```

Es wird kein Anfrage-Body benötigt.

**Antwort — 200 OK**

```json
{"ok":true}
```

**Wann aufrufen:** Die Firmware speichert automatisch bei `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` und
`POST /api/import`. Sie speichert **nicht** automatisch bei
`POST /api/value/<name>` oder WebSocket-Wertaktualisierungen. Rufen Sie
`/api/save` explizit nach reinen Wertaktualisierungen auf, wenn die neuen
Werte einen Neustart überstehen sollen.

---

## 11. GET /api/display

Gibt den rohen Inhalt des OLED-Framebuffers als binären Oktett-Stream zurück.

**Anfrage**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Antwort — 200 OK**

- Content-Type: `application/octet-stream`
- Body-Größe: `bufferSize` Bytes (z. B. 1024 Bytes für ein 128×64-Display,
  768 Bytes für ein 128×48 Nokia 5110)

**Puffer-Layout (U8g2-seitenorientiertes Format)**

Der Puffer ist in horizontale „Seiten" von jeweils 8 Pixeln Höhe organisiert:

```
pages    = height / 8          (z. B. 8 für ein 128×64-Display)
per page = width bytes         (z. B. 128 Bytes)
total    = pages × width bytes (z. B. 1024 Bytes)
```

Innerhalb jeder Seite repräsentiert Byte-Index `col` (0 … width-1) die 8
vertikalen Pixel an Spalte `col`. Bit 0 jedes Bytes ist das oberste Pixel der
Seite, Bit 7 ist das unterste Pixel.

**503 Service Unavailable** wird zurückgegeben, wenn das Display-Subsystem
noch nicht initialisiert ist.

**Beispiel — Rendering mit Python + Pillow**

Das fertige Skript `scripts/render_display.py` im Repository-Verzeichnis ruft
den Framebuffer ab, dekodiert das Seiten-Layout und speichert ein PNG.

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

Der WebSocket-Endpunkt akzeptiert JSON-kodierte Nachrichten, um Elementwerte
und -eigenschaften zu aktualisieren. Derselbe Endpunkt wird von der
Web-Oberfläche für Live-Canvas-Aktualisierungen genutzt (die Firmware überträgt
Framebuffer-Daten bei jedem Render-Zyklus an alle verbundenen Clients).

### Nachrichtenformat (Client → Gerät)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` ist stets erforderlich.
- `value` löst die Schnellpfad-Wertaktualisierung aus (gleiche Logik wie
  `POST /api/value/<name>`).
- Weitere Eigenschaftsschlüssel (z. B. `x`, `y`, `fontSize`, `visible`) werden
  über `updateFromJson()` angewendet — gleichwertig zu einem
  `PUT /api/elements/<name>`-Body.
- Wert und weitere Eigenschaften können in einer einzigen Nachricht aktualisiert
  werden.

### Antwort (Gerät → Client)

```json
{"ok": true}
```

oder im Fehlerfall:

```json
{"error": "<Grund>"}
```

Mögliche Fehlerzeichenketten: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Browser-JavaScript-Beispiel

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.addEventListener("open", () => {
  // Alle 2 Sekunden einen Sensorwert übertragen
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

### Python-Beispiel (websocket-client-Bibliothek)

```python
import json
import time
import websocket  # pip install websocket-client

def on_message(ws, message):
    print("Response:", message)

def on_open(ws):
    # Temperaturwert senden
    ws.send(json.dumps({"name": "temp", "value": "22.5 °C"}))
    # Element auch verschieben und Schrift ändern
    ws.send(json.dumps({"name": "temp", "x": 0, "y": 50, "fontSize": "medium"}))

ws_app = websocket.WebSocketApp(
    "ws://192.168.1.42/ws",
    on_message=on_message,
    on_open=on_open,
)
ws_app.run_forever()
```

---

## 13. Integrationsbeispiele

### ioBroker

Das Repository-Verzeichnis enthält `iobroker_example.ts` — ein einsatzbereites
ioBroker-TypeScript-Skript, das Datenpunktwerte über
`POST /api/value/<name>` auf Element-Aktualisierungen abbildet. Öffnen Sie es
in Ihrer ioBroker-**Skript-Engine** (TypeScript-Modus) und passen Sie die
IP-Adresse und Datenpunkt-IDs an Ihre Installation an.

Das Skript zeigt:
- Lesen eines Sensor-Datenpunkts bei Änderung und Übertragen des formatierten
  Werts per REST.
- Aktualisieren des Füllstands eines Balken-Elements proportional zu einem
  numerischen Bereich.
- Periodisches Aufrufen von `POST /api/save`, um die zuletzt bekannten Werte
  zu persistieren.

### Home Assistant

**Einen Wert ans Display übertragen:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Rufen Sie `service: rest_command.display_temp` aus einer Automatisierung auf,
wenn sich der Temperatursensor ändert.

**Firmware-Info als Sensor auslesen:**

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

Ein minimaler Node-RED-Flow für Live-Display-Aktualisierungen:

1. **MQTT-In** (oder **Inject**)-Node — wird ausgelöst, wenn ein Sensorwert
   eintrifft.
2. **Function**-Node — formatiert die Nutzlast:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. **HTTP-Request**-Node — Methode `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Für die WebSocket-Integration ersetzen Sie den HTTP-Request-Node durch einen
**WebSocket-Out**-Node, der auf `ws://192.168.1.42/ws` zeigt, und verpacken
Sie die Nutzlast mit dem Elementnamen:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Vollständiges Beispiel mit `requests` für REST und `websocket-client` für
WebSocket:

```python
import requests
import json
import time
import websocket

BASE = "http://192.168.1.42"

# ── REST: Element erstellen ──────────────────────────────────────────────────
resp = requests.post(f"{BASE}/api/elements", json={
    "name": "humidity",
    "type": "text",
    "x": 0,
    "y": 50,
    "fontSize": "small",
    "value": "--"
})
print(resp.status_code, resp.json())  # 201 or 409 if already exists

# ── REST: Wert aktualisieren ──────────────────────────────────────────────────
for i in range(5):
    humidity = 40 + i * 3
    r = requests.post(f"{BASE}/api/value/humidity",
                      json={"value": f"{humidity} %"})
    print(r.json())
    time.sleep(1)

# ── REST: In Flash speichern ───────────────────────────────────────────────────
requests.post(f"{BASE}/api/save")

# ── WebSocket: Hochfrequente Aktualisierungen ────────────────────────────────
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
