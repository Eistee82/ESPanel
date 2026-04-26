# Referencia de la API

[← Volver al manual en español](README.md)

## Tabla de contenidos

1. [Descripción general](#1-descripción-general)
2. [Autenticación](#2-autenticación)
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
13. [Recetas de integración](#13-recetas-de-integración)

---

## 1. Descripción general

Todos los endpoints REST se sirven en el **puerto 80** en:

```
http://<device-ip>/api/
```

- **Tipo de contenido:** todos los cuerpos de solicitud y respuesta son `application/json`
  salvo que se indique lo contrario.
- **CORS:** se permiten todos los orígenes (`Access-Control-Allow-Origin: *`). Las solicitudes
  de preflight CORS `OPTIONS` se gestionan automáticamente y devuelven `204 No
  Content`.
- **Sin HTTPS / TLS:** el firmware funciona con HTTP sin cifrar. Úselo únicamente en redes locales de confianza.
  Consulte [Seguridad](#2-autenticación) a continuación.

---

## 2. Autenticación

No existe ningún mecanismo de autenticación en el firmware actual. Cualquier dispositivo de la
misma red puede leer y modificar la configuración de la pantalla. **No** exponga
el dispositivo directamente a internet.

Consulte [../../SECURITY.md](../../SECURITY.md) para conocer la política de seguridad del proyecto
y el contacto para la divulgación responsable.

---

## 3. GET /api/info

Devuelve la versión del firmware y los metadatos del hardware de la pantalla.

**Solicitud**

```bash
curl http://192.168.1.42/api/info
```

**Respuesta — 200 OK**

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

| Campo | Tipo | Descripción |
|---|---|---|
| `version` | string | Versión del firmware de `version.h` |
| `buildDate` | string | Fecha de compilación de `version.h` |
| `board` | string | Nombre del entorno PlatformIO, establecido por el indicador de compilación `FIRMWARE_BOARD` |
| `width` | number | Anchura de la pantalla en píxeles |
| `height` | number | Altura de la pantalla en píxeles |
| `displayDriver` | string | Nombre del controlador U8g2 (p. ej. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Tamaño del framebuffer en bruto en bytes (`anchura × altura / 8`) |

---

## 4. GET /api/elements

Devuelve la lista completa de todos los elementos actualmente en memoria.

**Solicitud**

```bash
curl http://192.168.1.42/api/elements
```

**Respuesta — 200 OK**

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

El array siempre contiene todos los elementos, incluidos los elementos del sistema. El orden coincide
con el vector interno de elementos (orden de inserción, con los elementos del sistema añadidos por
`ensureSystemElements()` al final si no estaban ya presentes).

---

## 5. POST /api/elements

Crea un nuevo elemento.

**Solicitud**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Esquema del cuerpo**

`name` y `type` son siempre obligatorios. Los campos adicionales dependen del tipo de elemento
(consulte la [Referencia de elementos](elements.md) para conocer los valores predeterminados y permitidos
por tipo). Los campos opcionales omitidos usan los valores predeterminados del firmware.

**Respuestas**

| Estado | Significado |
|---|---|
| 201 Created | Elemento creado. Cuerpo: JSON completo del elemento (igual que el elemento de GET /api/elements). |
| 400 Bad Request | Falta `name` o `type`, o JSON no analizable. |
| 409 Conflict | Ya existe un elemento con ese nombre. |
| 507 Insufficient Storage | La lista de elementos ha alcanzado `MAX_ELEMENTS` (20). |

**Ejemplo — crear un elemento de barra**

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

Actualiza una o más propiedades de un elemento existente. El elemento se identifica
por su nombre en la ruta URL.

**Codificación de URL:** los espacios en los nombres de elementos deben codificarse como `%20`.
Los nombres alfanuméricos (p. ej. `temp`, `sys_ip`) no necesitan codificación.

**Solicitud**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Solo se actualizan los campos proporcionados en el cuerpo; todas las demás propiedades permanecen
sin cambios.

**Respuestas**

| Estado | Significado |
|---|---|
| 200 OK | Actualización aplicada. Cuerpo: JSON completo del elemento actualizado. |
| 400 Bad Request | Cuerpo JSON no analizable. |
| 404 Not Found | No existe ningún elemento con ese nombre. |

---

## 7. DELETE /api/elements/\<name\>

Elimina un elemento por nombre.

**Solicitud**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Respuestas**

| Estado | Significado |
|---|---|
| 200 OK | Elemento eliminado. Cuerpo: `{"ok":true}`. |
| 404 Not Found | No existe ningún elemento con ese nombre. |

**Nota sobre los elementos del sistema:** Los elementos del sistema (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) pueden eliminarse mediante este endpoint y
devolverán `200 OK`. Sin embargo, se recrean automáticamente en sus posiciones predeterminadas
en el siguiente reinicio mediante `ensureSystemElements()`. Para ocultar un elemento del sistema
sin eliminarlo, establezca `visible` a `false` mediante
`PUT /api/elements/<name>` con el cuerpo `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Endpoint de ruta rápida para actualizar únicamente el valor de un elemento. Más ligero que un
`PUT` completo — diseñado para envíos de valores de sensores de alta frecuencia.

**Solicitud**

```bash
# Establecer el valor de un elemento de texto
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Establecer el nivel de relleno de un elemento de barra (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Semántica de valores**

- **Elementos de texto:** `value` se almacena como cadena. Los valores numéricos JSON se
  formatean con dos decimales (p. ej. `22.8` se convierte en `"22.80"`).
- **Elementos de barra:** `value` es un flotante limitado a `[0.0, 1.0]`. `0.0` = vacío,
  `1.0` = lleno.

**Respuestas**

| Estado | Significado |
|---|---|
| 200 OK | Valor actualizado. Cuerpo: `{"ok":true}`. |
| 404 Not Found | No existe ningún elemento con ese nombre. |

**Nota:** `/api/value/<name>` **no** guarda automáticamente en LittleFS. Llame a
`POST /api/save` después de una serie de actualizaciones de valor si se requiere persistencia entre reinicios.

---

## 9. POST /api/import

Reemplaza de forma masiva todos los elementos con un nuevo conjunto proporcionado como array JSON.

**Solicitud**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

El cuerpo debe ser un array JSON de objetos de elemento siguiendo el mismo esquema que
`POST /api/elements`. Se permiten objetos de elemento parciales; los campos que faltan vuelven
a los valores predeterminados del firmware.

**Comportamiento**

1. Todos los elementos existentes se eliminan de la memoria.
2. Los elementos del cuerpo de la solicitud se cargan en orden.
3. Se ejecuta `ensureSystemElements()` para recrear los elementos del sistema que falten.
4. La lista de elementos resultante se guarda en LittleFS inmediatamente.

**Respuestas**

| Estado | Significado |
|---|---|
| 200 OK | Importación completada. Cuerpo: `{"ok":true,"count":<n>}` donde `n` es el recuento final de elementos. |
| 400 Bad Request | El cuerpo no es un array JSON válido, o el cuerpo está ausente. |

---

## 10. POST /api/save

Persiste la lista de elementos en memoria actual en LittleFS (`/config.json`).

**Solicitud**

```bash
curl -X POST http://192.168.1.42/api/save
```

No se requiere cuerpo de solicitud.

**Respuesta — 200 OK**

```json
{"ok":true}
```

**Cuándo llamarlo:** el firmware guarda automáticamente en `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` y
`POST /api/import`. **No** guarda automáticamente en `POST /api/value/<name>`
ni en actualizaciones de valor por WebSocket. Llame a `/api/save` explícitamente después de actualizaciones
solo de valor si desea que los nuevos valores sobrevivan a un reinicio.

---

## 11. GET /api/display

Devuelve el contenido en bruto del framebuffer OLED como un flujo de octetos binarios.

**Solicitud**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Respuesta — 200 OK**

- Content-Type: `application/octet-stream`
- Tamaño del cuerpo: `bufferSize` bytes (p. ej. 1024 bytes para una pantalla de 128×64, 768 bytes
  para un Nokia 5110 de 128×48)

**Disposición del buffer (formato de página orientada U8g2)**

El buffer está organizado en "páginas" horizontales de 8 píxeles de alto:

```
pages    = height / 8          (e.g. 8 for a 128×64 display)
per page = width bytes         (e.g. 128 bytes)
total    = pages × width bytes (e.g. 1024 bytes)
```

Dentro de cada página, el índice de byte `col` (0 … width-1) representa los 8 píxeles verticales
en la columna `col`. El bit 0 de cada byte es el píxel superior de la página, el bit 7
es el píxel inferior.

**503 Service Unavailable** se devuelve si el subsistema de pantalla no ha sido
inicializado aún.

**Ejemplo — renderizar con Python + Pillow**

Consulte `scripts/render_display.py` en la raíz del repositorio para encontrar un
script listo para usar que obtiene el framebuffer, decodifica la disposición de páginas y guarda un PNG.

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

El endpoint WebSocket acepta mensajes codificados en JSON para actualizar los valores y propiedades
de los elementos. El mismo endpoint es usado por la interfaz web para las actualizaciones en tiempo real del lienzo
(el firmware envía datos del framebuffer a todos los clientes conectados en cada ciclo de renderizado).

### Formato del mensaje (cliente → dispositivo)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` es siempre obligatorio.
- `value` activa la actualización de valor de ruta rápida (misma lógica que
  `POST /api/value/<name>`).
- Cualquier clave de propiedad adicional (p. ej. `x`, `y`, `fontSize`, `visible`) se
  aplica mediante `updateFromJson()` — equivalente al cuerpo de `PUT /api/elements/<name>`.
- Puede actualizar el valor y otras propiedades en un único mensaje.

### Respuesta (dispositivo → cliente)

```json
{"ok": true}
```

o, en caso de error:

```json
{"error": "<reason>"}
```

Posibles cadenas de error: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Ejemplo en JavaScript para el navegador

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

### Ejemplo en Python (biblioteca websocket-client)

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

## 13. Recetas de integración

### ioBroker

La raíz del repositorio contiene `iobroker_example.ts` — un script TypeScript de ioBroker
listo para usar que asigna los valores de los puntos de datos a actualizaciones de elementos mediante
`POST /api/value/<name>`. Ábralo en el **Motor de scripts** de ioBroker (modo TypeScript)
y ajuste la dirección IP y los IDs de los puntos de datos para que coincidan con su instalación.

El script demuestra:
- Leer un punto de datos de sensor al cambiar y enviar el valor formateado mediante REST.
- Actualizar el nivel de relleno de un elemento de barra proporcional a un rango numérico.
- Llamar a `POST /api/save` periódicamente para persistir los últimos valores conocidos.

### Home Assistant

**Enviar un valor a la pantalla:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Llame a `service: rest_command.display_temp` desde una automatización cuando cambie el
sensor de temperatura.

**Leer la información del firmware como sensor:**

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

Un flujo mínimo de Node-RED para actualizaciones en tiempo real de la pantalla:

1. Nodo **MQTT-In** (o **Inject**) — se activa cuando llega un valor del sensor.
2. Nodo **Function** — formatea el payload:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Nodo **HTTP-Request** — método `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Para la integración con WebSocket, reemplace el nodo HTTP-Request con un
nodo **WebSocket-Out** apuntando a `ws://192.168.1.42/ws` y envuelva el payload
con el nombre del elemento:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Ejemplo completo usando `requests` para REST y `websocket-client` para WebSocket:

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
