# API 参考

[← 返回中文手册](README.md)

## 目录

1. [概述](#1-概述)
2. [身份验证](#2-身份验证)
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
13. [集成示例](#13-集成示例)

---

## 1. 概述

所有 REST 端点均在**端口 80** 上提供服务，路径为：

```
http://<device-ip>/api/
```

- **内容类型：** 所有请求和响应正文均为 `application/json`，另有说明的情况除外。
- **CORS：** 允许所有来源（`Access-Control-Allow-Origin: *`）。CORS 预检
  `OPTIONS` 请求由固件自动处理，返回 `204 No Content`。
- **无 HTTPS / TLS：** 固件使用纯 HTTP。请仅在可信的本地网络中使用。
  详见下方[安全性](#2-身份验证)章节。

---

## 2. 身份验证

当前固件不包含任何身份验证机制。同一网络中的任何设备均可读取和修改显示配置。
请**勿**将设备直接暴露到互联网。

有关项目安全策略和漏洞披露联系方式，请参见
[../../SECURITY.md](../../SECURITY.md)。

---

## 3. GET /api/info

返回固件版本和显示屏硬件元数据。

**请求**

```bash
curl http://192.168.1.42/api/info
```

**响应 — 200 OK**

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

| 字段 | 类型 | 说明 |
|---|---|---|
| `version` | string | 来自 `version.h` 的固件版本号 |
| `buildDate` | string | 来自 `version.h` 的构建日期 |
| `board` | string | PlatformIO 环境名称，由 `FIRMWARE_BOARD` 构建标志设置 |
| `width` | number | 显示屏像素宽度 |
| `height` | number | 显示屏像素高度 |
| `displayDriver` | string | U8g2 驱动名称（例如 `SSD1306`、`SH1106`、`PCD8544`） |
| `bufferSize` | number | 原始帧缓冲大小（字节），计算公式为 `width × height / 8` |

---

## 4. GET /api/elements

返回当前内存中所有元素的完整列表。

**请求**

```bash
curl http://192.168.1.42/api/elements
```

**响应 — 200 OK**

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

数组始终包含所有元素，包括系统元素。顺序与内部元素向量一致
（按插入顺序排列，若系统元素尚不存在，`ensureSystemElements()` 会将其追加到末尾）。

---

## 5. POST /api/elements

创建新元素。

**请求**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**请求体 Schema**

`name` 和 `type` 始终为必填项。其他字段取决于元素类型
（每种类型的默认值和允许值，请参见 [元素参考](elements.md)）。
省略的可选字段将使用固件默认值。

**响应**

| 状态码 | 含义 |
|---|---|
| 201 Created | 元素已创建。响应体：完整的元素 JSON（与 GET /api/elements 中的条目相同）。 |
| 400 Bad Request | 缺少 `name` 或 `type`，或 JSON 无法解析。 |
| 409 Conflict | 同名元素已存在。 |
| 507 Insufficient Storage | 元素列表已达到 `MAX_ELEMENTS`（20 个）上限。 |

**示例 — 创建条形元素**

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

更新现有元素的一个或多个属性。元素通过 URL 路径中的名称进行标识。

**URL 编码：** 元素名称中的空格必须编码为 `%20`。
纯字母数字名称（如 `temp`、`sys_ip`）无需编码。

**请求**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

仅更新请求体中提供的字段，其余属性保持不变。

**响应**

| 状态码 | 含义 |
|---|---|
| 200 OK | 更新已应用。响应体：完整的更新后元素 JSON。 |
| 400 Bad Request | JSON 请求体无法解析。 |
| 404 Not Found | 不存在该名称的元素。 |

---

## 7. DELETE /api/elements/\<name\>

按名称删除元素。

**请求**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**响应**

| 状态码 | 含义 |
|---|---|
| 200 OK | 元素已删除。响应体：`{"ok":true}`。 |
| 404 Not Found | 不存在该名称的元素。 |

**关于系统元素的说明：** 系统元素（`sys_ip`、`sys_rssi`、`sys_uptime`、
`sys_datetime`、`sys_wifi`）可通过此端点删除，将返回 `200 OK`。但是，
它们会在下次重启时由 `ensureSystemElements()` 自动恢复到默认位置。
若要隐藏系统元素而不删除它，请通过 `PUT /api/elements/<name>`
发送 `{"visible":false}` 将 `visible` 设置为 `false`。

---

## 8. POST /api/value/\<name\>

仅更新元素值的快捷端点。比完整的 `PUT` 请求更轻量，
适用于高频传感器数据推送。

**请求**

```bash
# 设置文本元素的值
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# 设置条形元素的填充级别（0.0 – 1.0）
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**值语义**

- **text 元素：** `value` 存储为字符串。JSON 中的数值将格式化为两位小数
  （例如 `22.8` 变为 `"22.80"`）。
- **bar 元素：** `value` 为浮点数，钳制在 `[0.0, 1.0]` 范围内。
  `0.0` 表示空，`1.0` 表示满。

**响应**

| 状态码 | 含义 |
|---|---|
| 200 OK | 值已更新。响应体：`{"ok":true}`。 |
| 404 Not Found | 不存在该名称的元素。 |

**注意：** `/api/value/<name>` **不会**自动保存到 LittleFS。
若需在重启后保留新值，请在一系列值更新后调用 `POST /api/save`。

---

## 9. POST /api/import

批量替换所有元素，使用 JSON 数组提供的新元素集合。

**请求**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

请求体必须为遵循 `POST /api/elements` 相同 Schema 的元素对象 JSON 数组。
允许使用部分元素对象，缺失字段将使用固件默认值。

**行为**

1. 从内存中删除所有现有元素。
2. 按顺序加载请求体中的元素。
3. 运行 `ensureSystemElements()` 以重新创建缺失的系统元素。
4. 立即将最终元素列表保存到 LittleFS。

**响应**

| 状态码 | 含义 |
|---|---|
| 200 OK | 导入完成。响应体：`{"ok":true,"count":<n>}`，其中 `n` 为最终元素数量。 |
| 400 Bad Request | 请求体不是有效的 JSON 数组，或请求体为空。 |

---

## 10. POST /api/save

将当前内存中的元素列表持久化到 LittleFS（`/config.json`）。

**请求**

```bash
curl -X POST http://192.168.1.42/api/save
```

无需请求体。

**响应 — 200 OK**

```json
{"ok":true}
```

**调用时机：** 固件会在 `POST /api/elements`、`PUT /api/elements/<name>`、
`DELETE /api/elements/<name>` 和 `POST /api/import` 时自动保存。
对于 `POST /api/value/<name>` 或 WebSocket 值更新，固件**不会**自动保存。
若希望新值在重启后仍然保留，请在仅更新值的操作后显式调用 `/api/save`。

---

## 11. GET /api/display

以二进制字节流形式返回 OLED 帧缓冲的原始内容。

**请求**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**响应 — 200 OK**

- Content-Type：`application/octet-stream`
- 响应体大小：`bufferSize` 字节（例如，128×64 显示屏为 1024 字节，
  128×48 Nokia 5110 为 768 字节）

**缓冲区布局（U8g2 页式格式）**

缓冲区按水平"页"组织，每页高 8 像素：

```
pages    = height / 8          (e.g. 8 for a 128×64 display)
per page = width bytes         (e.g. 128 bytes)
total    = pages × width bytes (e.g. 1024 bytes)
```

在每一页中，字节索引 `col`（0 … width-1）表示列 `col` 上的 8 个垂直像素。
每个字节的第 0 位是该页顶部的像素，第 7 位是底部的像素。

若显示子系统尚未初始化，将返回 **503 Service Unavailable**。

**示例 — 使用 Python + Pillow 渲染**

仓库根目录中的 `scripts/render_display.py` 是一个开箱即用的脚本，
可获取帧缓冲、解码页式布局并保存为 PNG 文件。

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

**URL：** `ws://<ip>/ws`

WebSocket 端点接受 JSON 编码的消息以更新元素值和属性。Web UI 使用同一端点
进行实时画布更新（固件在每个渲染周期将帧缓冲数据推送至所有已连接的客户端）。

### 消息格式（客户端 → 设备）

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` 始终为必填项。
- `value` 触发快捷值更新（逻辑与 `POST /api/value/<name>` 相同）。
- 任何其他属性键（例如 `x`、`y`、`fontSize`、`visible`）均通过
  `updateFromJson()` 应用——等同于 `PUT /api/elements/<name>` 的请求体。
- 可在单条消息中同时更新值和其他属性。

### 响应（设备 → 客户端）

```json
{"ok": true}
```

或在出错时：

```json
{"error": "<reason>"}
```

可能的错误字符串：`"Invalid JSON"`、`"Missing name"`、`"Element not found"`。

### 浏览器 JavaScript 示例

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

### Python 示例（websocket-client 库）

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

## 13. 集成示例

### ioBroker

仓库根目录包含 `iobroker_example.ts`——一个开箱即用的 ioBroker TypeScript 脚本，
通过 `POST /api/value/<name>` 将数据点值映射到元素更新。在 ioBroker
**Script Engine**（TypeScript 模式）中打开该脚本，并根据实际安装情况
调整 IP 地址和数据点 ID。

该脚本演示了以下功能：
- 在传感器数据点发生变化时读取其值，并通过 REST 推送格式化后的结果。
- 根据数值范围按比例更新条形元素的填充级别。
- 定期调用 `POST /api/save` 以持久化最新已知值。

### Home Assistant

**向显示屏推送值：**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

在温度传感器值变化时，从自动化中调用 `service: rest_command.display_temp`。

**将固件信息读取为传感器：**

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

用于实时显示更新的最简 Node-RED 流程：

1. **MQTT-In**（或 **Inject**）节点——传感器值到达时触发。
2. **Function** 节点——格式化载荷：
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. **HTTP-Request** 节点——方法 `POST`，URL
   `http://192.168.1.42/api/value/temp`。

如需集成 WebSocket，将 HTTP-Request 节点替换为指向
`ws://192.168.1.42/ws` 的 **WebSocket-Out** 节点，
并在载荷中包含元素名称：

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

使用 `requests` 进行 REST 调用、使用 `websocket-client` 进行 WebSocket 调用的完整示例：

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
