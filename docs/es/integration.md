# Guía de integración

[← Volver al manual en español](README.md)

Conecte ESP.IoT.Display a un sistema de automatización del hogar enviando valores a los
elementos de la pantalla cada vez que cambia un valor de origen. Cada integración usa las
mismas dos ideas:

- **Cree el elemento una sola vez** — en la interfaz web o mediante `POST /api/elements`.
  El elemento mantiene su posición, fuente y tipo.
- **Envíe el valor al cambiar** — mande `POST /api/value/<name>` (o un mensaje WebSocket)
  con el nuevo valor. Los elementos de texto aceptan una cadena; los elementos de barra
  aceptan un número entre `0.0` y `1.0`.

Los archivos listos para usar para cada plataforma a continuación están en el directorio
[`examples/`](../../examples/) del repositorio.

## Tabla de contenidos

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Notas sobre persistencia y frecuencia de actualización](#4-notas-sobre-persistencia-y-frecuencia-de-actualización)

---

## 1. ioBroker

ioBroker envía valores de estado a la pantalla desde un script JavaScript.

**Requisitos previos**

- El adaptador **JavaScript** (Motor de scripts) está instalado.
- Los elementos de la pantalla que desea alimentar ya existen — créelos primero en la
  interfaz web (por ejemplo un elemento `text` llamado `temp`).

**Pasos**

1. En la interfaz de administración de ioBroker abra **Scripts**.
2. Cree un nuevo script de tipo **JavaScript**.
3. Pegue el contenido de [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Establezca `ESP32_IP` con la dirección IP de su dispositivo.
5. Edite la lista `MAPPINGS` — una entrada por estado de ioBroker → elemento de pantalla.
6. Guarde e inicie el script.

**Ejemplo mínimo**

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

Para un elemento de barra, envíe un número entre `0.0` y `1.0` en lugar de una cadena:

```javascript
// batería 0–100 % → nivel de relleno de barra 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

La interfaz web también muestra un cuadro **ioBroker Blockly Tipp** (en el comprobador de
API integrado) con el HTTP POST exacto para un bloque Blockly.

---

## 2. Home Assistant

Home Assistant usa un `rest_command` para enviar valores y, opcionalmente, un sensor `rest`
para leer la información del firmware del dispositivo.

**Enviar valores — `configuration.yaml`**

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

**Leer información del firmware como sensor — `configuration.yaml`**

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

**Llamarlo desde una automatización — `automation.yaml`**

```yaml
- alias: "ESP Display — temperatura del salón"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — nivel de batería"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Después de editar el YAML, recárguelo desde Herramientas para desarrolladores → YAML, o
reinicie Home Assistant.

---

## 3. Node-RED

Un flujo de Node-RED convierte cualquier valor entrante en una llamada
`POST /api/value/<name>`.

**Forma del flujo**

```
[ disparador ] → [ función: formatear ] → [ solicitud http: POST ]
```

- **Disparador** — un nodo `inject` para pruebas, o un nodo `mqtt in` / sensor en
  producción.
- **Función** — envuelve el valor en el cuerpo de la solicitud:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **Solicitud HTTP** — método `POST`, URL `http://192.168.1.42/api/value/temp`.

Importe el flujo listo desde
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) mediante el menú de
Node-RED → **Import**. Ajuste la dirección IP y el nombre del elemento después.

Para actualizaciones de alta frecuencia use un nodo **websocket out** apuntado a
`ws://192.168.1.42/ws` y envíe `{ "name": "temp", "value": "…" }` en su lugar.

---

## 4. Notas sobre persistencia y frecuencia de actualización

- **Persistencia** — `POST /api/value/<name>` y las actualizaciones WebSocket cambian la
  pantalla de inmediato pero **no** se escriben en la flash. Tras un reinicio, el elemento
  muestra su último valor *guardado*. Llame a `POST /api/save` si desea que los últimos
  valores enviados sobrevivan a un reinicio — pero hágalo con moderación, ya que la flash
  tiene un presupuesto limitado de ciclos de escritura.
- **Frecuencia de actualización** — mantenga los envíos de valores a una frecuencia
  razonable; unos pocos por segundo es adecuado. Para ráfagas más rápidas de ~10 Hz
  prefiera el endpoint WebSocket — véase
  [Referencia de la API — WebSocket](api.md#12-websocket).
- **Sin autenticación** — el dispositivo no tiene control de acceso. Úselo únicamente en
  una red local de confianza. Consulte [SECURITY.md](../../SECURITY.md).
