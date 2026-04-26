# Referência da API

[← Voltar ao manual em português](README.md)

## Índice

1. [Visão geral](#1-visão-geral)
2. [Autenticação](#2-autenticação)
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
13. [Exemplos de integração](#13-exemplos-de-integração)

---

## 1. Visão geral

Todos os endpoints REST são servidos na **porta 80** em:

```
http://<device-ip>/api/
```

- **Tipo de conteúdo:** todos os corpos de pedido e resposta são
  `application/json`, salvo indicação em contrário.
- **CORS:** todas as origens são permitidas (`Access-Control-Allow-Origin: *`).
  Os pedidos preflight CORS `OPTIONS` são tratados automaticamente e devolvem
  `204 No Content`.
- **Sem HTTPS / TLS:** o firmware executa HTTP simples. Utilize apenas em redes
  locais de confiança. Consulte [Segurança](#2-autenticação) abaixo.

---

## 2. Autenticação

Não existe qualquer mecanismo de autenticação no firmware actual. Qualquer
dispositivo na mesma rede pode ler e modificar a configuração do ecrã. **Não**
exponha o dispositivo directamente à Internet.

Consulte [../../SECURITY.md](../../SECURITY.md) para a política de segurança do
projecto e o contacto para divulgação responsável.

---

## 3. GET /api/info

Devolve a versão do firmware e metadados do hardware do ecrã.

**Pedido**

```bash
curl http://192.168.1.42/api/info
```

**Resposta — 200 OK**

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

| Campo | Tipo | Descrição |
|---|---|---|
| `version` | string | Versão do firmware de `version.h` |
| `buildDate` | string | Data de compilação de `version.h` |
| `board` | string | Nome do env PlatformIO, definido pela flag de compilação `FIRMWARE_BOARD` |
| `width` | number | Largura do ecrã em píxeis |
| `height` | number | Altura do ecrã em píxeis |
| `displayDriver` | string | Nome do driver U8g2 (ex.: `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Tamanho bruto do framebuffer em bytes (`largura × altura / 8`) |

---

## 4. GET /api/elements

Devolve a lista completa de todos os elementos actualmente em memória.

**Pedido**

```bash
curl http://192.168.1.42/api/elements
```

**Resposta — 200 OK**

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

O array contém sempre todos os elementos, incluindo os elementos de sistema. A
ordem corresponde ao vector interno de elementos (ordem de inserção, com os
elementos de sistema adicionados por `ensureSystemElements()` no final, se
ainda não estiverem presentes).

---

## 5. POST /api/elements

Criar um novo elemento.

**Pedido**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Esquema do corpo**

`name` e `type` são sempre obrigatórios. Os campos adicionais dependem do tipo
de elemento (consulte a [Referência de Elementos](elements.md) para os valores
predefinidos e permitidos por tipo). Os campos opcionais omitidos utilizam as
predefinições do firmware.

**Respostas**

| Estado | Significado |
|---|---|
| 201 Created | Elemento criado. Corpo: JSON completo do elemento (igual ao item de GET /api/elements). |
| 400 Bad Request | `name` ou `type` em falta, ou JSON não parseável. |
| 409 Conflict | Já existe um elemento com esse nome. |
| 507 Insufficient Storage | A lista de elementos atingiu `MAX_ELEMENTS` (20). |

**Exemplo — criar um elemento bar**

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

Actualizar uma ou mais propriedades de um elemento existente. O elemento é
identificado pelo seu nome no caminho da URL.

**Codificação de URL:** os espaços nos nomes de elementos devem ser codificados
como `%20`. Os nomes alfanuméricos (ex.: `temp`, `sys_ip`) não necessitam de
codificação.

**Pedido**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Apenas os campos fornecidos no corpo são actualizados; todas as outras
propriedades permanecem inalteradas.

**Respostas**

| Estado | Significado |
|---|---|
| 200 OK | Actualização aplicada. Corpo: JSON completo do elemento actualizado. |
| 400 Bad Request | Corpo JSON não parseável. |
| 404 Not Found | Não existe nenhum elemento com esse nome. |

---

## 7. DELETE /api/elements/\<name\>

Remover um elemento pelo nome.

**Pedido**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Respostas**

| Estado | Significado |
|---|---|
| 200 OK | Elemento removido. Corpo: `{"ok":true}`. |
| 404 Not Found | Não existe nenhum elemento com esse nome. |

**Nota sobre elementos de sistema:** Os elementos de sistema (`sys_ip`,
`sys_rssi`, `sys_uptime`, `sys_datetime`, `sys_wifi`) podem ser eliminados
através deste endpoint e devolverão `200 OK`. Contudo, são automaticamente
recriados nas suas posições predefinidas no próximo reinício por
`ensureSystemElements()`. Para ocultar um elemento de sistema sem o eliminar,
defina `visible` como `false` via `PUT /api/elements/<name>` com o corpo
`{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Endpoint optimizado para actualizar apenas o valor de um elemento. Mais leve do
que um `PUT` completo — destinado ao envio frequente de valores de sensores.

**Pedido**

```bash
# Definir o valor de um elemento text
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Definir o nível de preenchimento de um elemento bar (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Semântica dos valores**

- **elementos text:** `value` é armazenado como string. Os valores JSON
  numéricos são formatados com duas casas decimais (ex.: `22.8` torna-se
  `"22.80"`).
- **elementos bar:** `value` é um float limitado ao intervalo `[0.0, 1.0]`.
  `0.0` = vazio, `1.0` = cheio.

**Respostas**

| Estado | Significado |
|---|---|
| 200 OK | Valor actualizado. Corpo: `{"ok":true}`. |
| 404 Not Found | Não existe nenhum elemento com esse nome. |

**Nota:** `/api/value/<name>` **não** guarda automaticamente em LittleFS. Chame
`POST /api/save` após uma série de actualizações de valores se for necessária
persistência entre reinícios.

---

## 9. POST /api/import

Substituir em massa todos os elementos por um novo conjunto fornecido como array
JSON.

**Pedido**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

O corpo deve ser um array JSON de objectos de elemento seguindo o mesmo esquema
de `POST /api/elements`. São permitidos objectos de elemento parciais; os campos
em falta recorrem às predefinições do firmware.

**Comportamento**

1. Todos os elementos existentes são removidos da memória.
2. Os elementos do corpo do pedido são carregados por ordem.
3. `ensureSystemElements()` é executado para recriar os elementos de sistema em
   falta.
4. A lista de elementos resultante é guardada imediatamente em LittleFS.

**Respostas**

| Estado | Significado |
|---|---|
| 200 OK | Importação concluída. Corpo: `{"ok":true,"count":<n>}` onde `n` é o número final de elementos. |
| 400 Bad Request | O corpo não é um array JSON válido ou está ausente. |

---

## 10. POST /api/save

Persistir a lista de elementos actual em memória para LittleFS (`/config.json`).

**Pedido**

```bash
curl -X POST http://192.168.1.42/api/save
```

Não é necessário corpo no pedido.

**Resposta — 200 OK**

```json
{"ok":true}
```

**Quando chamar:** o firmware guarda automaticamente em `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` e
`POST /api/import`. **Não** guarda automaticamente em `POST /api/value/<name>`
nem em actualizações de valores via WebSocket. Chame `/api/save` explicitamente
após actualizações apenas de valores se quiser que os novos valores sobrevivam
a um reinício.

---

## 11. GET /api/display

Devolve o conteúdo bruto do framebuffer do OLED como um stream binário de octetos.

**Pedido**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Resposta — 200 OK**

- Content-Type: `application/octet-stream`
- Tamanho do corpo: `bufferSize` bytes (ex.: 1024 bytes para um ecrã 128×64,
  768 bytes para um Nokia 5110 128×48)

**Disposição do buffer (formato de páginas U8g2)**

O buffer está organizado em "páginas" horizontais de 8 píxeis de altura:

```
pages    = height / 8          (ex.: 8 para um ecrã 128×64)
per page = width bytes         (ex.: 128 bytes)
total    = pages × width bytes (ex.: 1024 bytes)
```

Dentro de cada página, o byte com índice `col` (0 … width-1) representa os 8
píxeis verticais na coluna `col`. O bit 0 de cada byte é o píxel superior da
página, o bit 7 é o píxel inferior.

**503 Service Unavailable** é devolvido se o subsistema de ecrã ainda não
estiver inicializado.

**Exemplo — renderizar com Python + Pillow**

Consulte `scripts/render_display.py` na raiz do repositório para um script
pronto a executar que obtém o framebuffer, descodifica a disposição de páginas e
guarda um PNG.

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

O endpoint WebSocket aceita mensagens codificadas em JSON para actualizar valores
e propriedades de elementos. O mesmo endpoint é utilizado pela interface web para
actualizações em tempo real do canvas (o firmware envia dados do framebuffer para
todos os clientes ligados em cada ciclo de renderização).

### Formato da mensagem (cliente → dispositivo)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` é sempre obrigatório.
- `value` desencadeia a actualização rápida de valor (mesma lógica de
  `POST /api/value/<name>`).
- Quaisquer chaves de propriedade adicionais (ex.: `x`, `y`, `fontSize`,
  `visible`) são aplicadas via `updateFromJson()` — equivalente a um corpo de
  `PUT /api/elements/<name>`.
- É possível actualizar o valor e outras propriedades numa única mensagem.

### Resposta (dispositivo → cliente)

```json
{"ok": true}
```

ou, em caso de erro:

```json
{"error": "<reason>"}
```

Possíveis strings de erro: `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Exemplo em JavaScript para navegador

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

### Exemplo em Python (biblioteca websocket-client)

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

## 13. Exemplos de integração

### ioBroker

A raiz do repositório contém `iobroker_example.ts` — um script TypeScript para
ioBroker pronto a usar que mapeia os valores dos data-points para actualizações
de elementos via `POST /api/value/<name>`. Abra-o no **Script Engine** do
ioBroker (modo TypeScript) e ajuste o endereço IP e os IDs dos data-points para
corresponder à sua instalação.

O script demonstra:
- Ler um data-point de sensor em caso de alteração e enviar o valor formatado via REST.
- Actualizar o nível de preenchimento de um elemento bar proporcionalmente a um
  intervalo numérico.
- Chamar `POST /api/save` periodicamente para persistir os últimos valores conhecidos.

### Home Assistant

**Enviar um valor para o ecrã:**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Chame `service: rest_command.display_temp` a partir de uma automatização sempre
que o sensor de temperatura mudar.

**Ler a informação do firmware como sensor:**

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

Um fluxo Node-RED mínimo para actualizações em tempo real do ecrã:

1. Nó **MQTT-In** (ou **Inject**) — dispara quando chega um valor de sensor.
2. Nó **Function** — formata o payload:
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Nó **HTTP-Request** — método `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Para integração via WebSocket, substitua o nó HTTP-Request por um nó
**WebSocket-Out** apontado para `ws://192.168.1.42/ws` e envolva o payload
com o nome do elemento:

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Exemplo completo usando `requests` para REST e `websocket-client` para
WebSocket:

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
