# API Reference

[← Back to English manual](README.md)

## Table of Contents

1. [Overview](#1-overview)
2. [Authentication](#2-authentication)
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
13. [Integration recipes](#13-integration-recipes)

---

## 1. Overview

All REST endpoints are served on **port 80** at:

```
http://<device-ip>/api/
```

- **Content type:** all request and response bodies are `application/json`
  unless noted otherwise.
- **CORS:** all origins are allowed (`Access-Control-Allow-Origin: *`). CORS
  preflight `OPTIONS` requests are handled automatically and return `204 No
  Content`.
- **No HTTPS / TLS:** the firmware runs plain HTTP. Use only on trusted local
  networks. See [Security](#2-authentication) below.

---

## 2. Authentication

There is no authentication mechanism in the current firmware. Any device on the
same network can read and modify the display configuration. Do **not** expose
the device directly to the internet.

See [../../SECURITY.md](../../SECURITY.md) for the project's security policy
and responsible-disclosure contact.

---

## 3. GET /api/info

Returns firmware version and display hardware metadata.

**Request**

```bash
curl http://192.168.1.42/api/info
```

**Response — 200 OK**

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

| Field | Type | Description |
|---|---|---|
| `version` | string | Firmware version from `version.h` |
| `buildDate` | string | Build date from `version.h` |
| `board` | string | PlatformIO env name, set by `FIRMWARE_BOARD` build flag |
| `width` | number | Display width in pixels |
| `height` | number | Display height in pixels |
| `displayDriver` | string | U8g2 driver name (e.g. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Raw framebuffer size in bytes (`width × height / 8`) |

---

## 4. GET /api/elements

Returns the full list of all elements currently in memory.

**Request**

```bash
curl http://192.168.1.42/api/elements
```

**Response — 200 OK**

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

The array always contains all elements, including system elements. Order matches
the internal element vector (insertion order, with system elements added by
`ensureSystemElements()` at the end if not already present).

---

## 5. POST /api/elements

Create a new element.

**Request**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Body schema**

`name` and `type` are always required. Additional fields depend on the element
type (see [Element Reference](elements.md) for per-type defaults and allowed
values). Omitted optional fields use firmware defaults.

**Responses**

| Status | Meaning |
|---|---|
| 201 Created | Element created. Body: full element JSON (same as GET /api/elements item). |
| 400 Bad Request | Missing `name` or `type`, or unparseable JSON. |
| 409 Conflict | An element with that name already exists. |
| 507 Insufficient Storage | The element list has reached `MAX_ELEMENTS` (20). |

**Example — create a bar element**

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

Update one or more properties of an existing element. The element is identified
by its name in the URL path.

**URL encoding:** spaces in element names must be percent-encoded as `%20`.
Alphanumeric names (e.g. `temp`, `sys_ip`) need no encoding.

**Request**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Only the fields provided in the body are updated; all other properties are
unchanged.

**Responses**

| Status | Meaning |
|---|---|
| 200 OK | Update applied. Body: full updated element JSON. |
| 400 Bad Request | Unparseable JSON body. |
| 404 Not Found | No element with that name exists. |

---

## 7. DELETE /api/elements/\<name\>

Remove an element by name.

**Request**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Responses**

| Status | Meaning |
|---|---|
| 200 OK | Element removed. Body: `{"ok":true}`. |
| 404 Not Found | No element with that name exists. |

**Note on system elements:** System elements (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) can be deleted via this endpoint and
will return `200 OK`. However, they are automatically recreated at their default
positions on the next reboot by `ensureSystemElements()`. To hide a system
element without deleting it, set `visible` to `false` via
`PUT /api/elements/<name>` with body `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Fast-path endpoint for updating only the value of an element. Lighter than a
full `PUT` — intended for high-frequency sensor value pushes.

**Request**

```bash
# Set a text element's value
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Set a bar element's fill level (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Value semantics**

- **text elements:** `value` is stored as a string. Numeric JSON values are
  formatted with two decimal places (e.g. `22.8` becomes `"22.80"`).
- **bar elements:** `value` is a float clamped to `[0.0, 1.0]`. `0.0` = empty,
  `1.0` = full.

**Responses**

| Status | Meaning |
|---|---|
| 200 OK | Value updated. Body: `{"ok":true}`. |
| 404 Not Found | No element with that name exists. |

**Note:** `/api/value/<name>` does **not** automatically save to LittleFS. Call
`POST /api/save` after a series of value updates if persistence across reboots
is required.

---

## 9. POST /api/import

Bulk-replace all elements with a new set provided as a JSON array.

**Request**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

The body must be a JSON array of element objects following the same schema as
`POST /api/elements`. Partial element objects are allowed; missing fields fall
back to firmware defaults.

**Behaviour**

1. All existing elements are removed from memory.
2. Elements from the request body are loaded in order.
3. `ensureSystemElements()` runs to recreate any missing system elements.
4. The resulting element list is saved to LittleFS immediately.

**Responses**

| Status | Meaning |
|---|---|
| 200 OK | Import complete. Body: `{"ok":true,"count":<n>}` where `n` is the final element count. |
| 400 Bad Request | Body is not a valid JSON array, or body is absent. |

---

## 10. POST /api/save

Persist the current in-memory element list to LittleFS (`/config.json`).

**Request**

```bash
curl -X POST http://192.168.1.42/api/save
```

No request body is required.

**Response — 200 OK**

```json
{"ok":true}
```

**When to call:** the firmware saves automatically on `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>`, and
`POST /api/import`. It does **not** save automatically on `POST /api/value/<name>`
or on WebSocket value updates. Call `/api/save` explicitly after value-only
updates if you want the new values to survive a reboot.

---

## 11. GET /api/display

Returns the raw contents of the OLED framebuffer as a binary octet stream.

**Request**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Response — 200 OK**

- Content-Type: `application/octet-stream`
- Body size: `bufferSize` bytes (e.g. 1024 bytes for a 128×64 display, 768 bytes
  for a 128×48 Nokia 5110)

**Buffer layout (U8g2 page-oriented format)**

The buffer is organised in horizontal "pages" of 8 pixels tall:

```
pages    = height / 8          (e.g. 8 for a 128×64 display)
per page = width bytes         (e.g. 128 bytes)
total    = pages × width bytes (e.g. 1024 bytes)
```

Within each page, byte index `col` (0 … width-1) represents the 8 vertical
pixels at column `col`. Bit 0 of each byte is the top pixel of the page, bit 7
is the bottom pixel.

**503 Service Unavailable** is returned if the display subsystem is not yet
initialised.

**Example — render with Python + Pillow**

See `scripts/render_display.py` in the repository root for a ready-to-run
script that fetches the framebuffer, decodes the page layout, and saves a PNG.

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

The WebSocket endpoint accepts JSON-encoded messages to update element values
and properties. The same endpoint is used by the web UI for live canvas updates
(the firmware pushes framebuffer data to all connected clients on each render
cycle).

### Message format (client → device)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` is always required.
- `value` triggers the fast-path value update (same logic as
  `POST /api/value/<name>`).
- Any additional property keys (e.g. `x`, `y`, `fontSize`, `visible`) are
  applied via `updateFromJson()` — equivalent to a `PUT /api/elements/<name>`
  body.
- You can update value and other properties in a single message.

### Response (device → client)

```json
{"ok": true}
```

or, on error:

```json
{"error": "<reason>"}
```

Possible error strings: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Browser JavaScript example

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

### Python example (websocket-client library)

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

## 13. Integration recipes

### ioBroker

The repository root contains `iobroker_example.ts` — a ready-to-use ioBroker
TypeScript script that maps data-point values to element updates via
`POST /api/value/<name>`. Open it in your ioBroker **Script Engine** (TypeScript
mode) and adjust the IP address and data-point IDs to match your installation.

The script demonstrates:
- Reading a sensor data-point on change and pushing the formatted value via REST.
- Updating a bar element fill level proportional to a numeric range.
- Calling `POST /api/save` periodically to persist the last known values.

### Home Assistant

**Push a value to the display:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Call `service: rest_command.display_temp` from an automation whenever the
temperature sensor changes.

**Read the firmware info as a sensor:**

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

A minimal Node-RED flow for live display updates:

1. **MQTT-In** (or **Inject**) node — fires when a sensor value arrives.
2. **Function** node — formats the payload:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. **HTTP-Request** node — method `POST`, URL
   `http://192.168.1.42/api/value/temp`.

For WebSocket integration, replace the HTTP-Request node with a
**WebSocket-Out** node pointed at `ws://192.168.1.42/ws` and wrap the payload
with the element name:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Full example using `requests` for REST and `websocket-client` for WebSocket:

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
