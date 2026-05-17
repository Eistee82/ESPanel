# 集成指南

[← 返回中文手册](README.md)

通过在源数据发生变化时向显示元素推送值，将 ESP.IoT.Display
与家庭自动化系统连接起来。所有集成方案都遵循相同的两个思路：

- **一次性创建元素** — 在 Web UI 中或通过 `POST /api/elements` 创建。
  元素保留其位置、字体和类型。
- **在数据变化时推送值** — 发送 `POST /api/value/<name>`（或 WebSocket 消息）
  携带新值。文本元素接受字符串；条形元素接受 `0.0` 到 `1.0` 之间的数值。

各平台开箱即用的文件位于仓库的
[`examples/`](../../examples/) 目录中。

## 目录

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [关于持久化与更新频率的说明](#4-关于持久化与更新频率的说明)

---

## 1. ioBroker

ioBroker 通过 JavaScript 脚本将状态值推送到显示屏。

**前提条件**

- 已安装 **JavaScript** 适配器（脚本引擎）。
- 您希望推送数据的显示元素已存在——请先在 Web UI 中创建
  （例如名为 `temp` 的 `text` 元素）。

**步骤**

1. 在 ioBroker 管理界面中打开 **Scripts**。
2. 新建一个类型为 **JavaScript** 的脚本。
3. 粘贴 [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js) 的内容。
4. 将 `ESP32_IP` 设置为您设备的 IP 地址。
5. 编辑 `MAPPINGS` 列表——每条对应一个 ioBroker 状态 → 显示元素的映射。
6. 保存并启动脚本。

**最简示例**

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

对于条形元素，发送 `0.0` 到 `1.0` 之间的数值而非字符串：

```javascript
// 电量 0–100 % → 条形填充 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

Web UI 中的内置 API 测试工具还显示了一个 **ioBroker Blockly Tipp** 信息框，
其中包含 Blockly 块所需的精确 HTTP POST 格式。

---

## 2. Home Assistant

Home Assistant 使用 `rest_command` 推送值，并可选配 `rest` 传感器读取设备固件信息。

**推送值 — `configuration.yaml`**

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

**将固件信息读取为传感器 — `configuration.yaml`**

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

**在自动化中调用 — `automation.yaml`**

```yaml
- alias: "ESP Display — living room temperature"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — battery level"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

编辑 YAML 后，在开发者工具 → YAML 中重新加载，或重启 Home Assistant。

---

## 3. Node-RED

Node-RED 流程将任意传入值转换为 `POST /api/value/<name>` 调用。

**流程结构**

```
[ 触发节点 ] → [ function：格式化 ] → [ http request：POST ]
```

- **触发节点** — 测试时使用 `inject` 节点，生产环境中使用 `mqtt in` 或传感器节点。
- **Function 节点** — 将值包装到请求体中：

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request 节点** — 方法 `POST`，URL `http://192.168.1.42/api/value/temp`。

通过 Node-RED 菜单 → **Import** 导入
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) 中的现成流程，
然后调整 IP 地址和元素名称。

对于高频更新，使用指向 `ws://192.168.1.42/ws` 的 **websocket out** 节点，
并发送 `{ "name": "temp", "value": "…" }` 格式的消息。

---

## 4. 关于持久化与更新频率的说明

- **持久化** — `POST /api/value/<name>` 和 WebSocket 更新会立即更新显示，
  但**不会**写入 Flash。重启后，元素将显示其最后一次*保存*的值。
  若希望最新推送的值在重启后保留，请调用 `POST /api/save`——
  但请谨慎使用，因为 Flash 的写入次数有限。
- **更新频率** — 请将值推送频率保持在合理范围内，每秒几次即可。
  对于超过约 10 Hz 的突发更新，优先使用 WebSocket 端点——
  详见 [API 参考 — WebSocket](api.md#12-websocket)。
- **无身份验证** — 设备没有访问控制。请仅在可信的本地网络中使用。
  详见 [SECURITY.md](../../SECURITY.md)。
