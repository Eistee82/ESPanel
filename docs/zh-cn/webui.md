# Web UI 指南

[← 返回中文手册](README.md)

## 目录

1. [打开 Web UI](#1-打开-web-ui)
2. [主界面布局](#2-主界面布局)
3. [元素列表](#3-元素列表)
4. [实时预览画布](#4-实时预览画布)
5. [添加元素](#5-添加元素)
6. [编辑元素](#6-编辑元素)
7. [元素类型概览](#7-元素类型概览)
8. [系统元素](#8-系统元素)
9. [保存配置](#9-保存配置)
10. [导入与导出](#10-导入与导出)
11. [通过 WebSocket 实时更新](#11-通过-websocket-实时更新)

---

## 1. 打开 Web UI

设备加入 WiFi 网络后，OLED 将显示其分配的 IP 地址，例如 `192.168.1.42`。
在同一网络中的任意设备上打开现代 Web 浏览器并访问：

```
http://192.168.1.42/
```

Web UI 从 PROGMEM（固件本身）加载，因此始终与已安装的固件版本保持同步。
无需互联网连接。

![Web UI overview](../img/webui/01-overview.png)

---

## 2. 主界面布局

页面分为四个区域：

- **页眉** — 显示固件版本（从 `GET /api/info` 获取）以及与设备的 WebSocket 连接状态指示器。
- **实时预览画布** — 以 3 倍缩放比例像素级镜像物理 OLED 的内容，实时更新。
  画布中显示的内容与硬件当前输出完全一致。
- **元素列表** — 列出显示屏上所有元素的表格。各列显示元素名称、类型、位置（x、y）
  及当前值或状态。单击任意行可选中并编辑该元素。
- **操作按钮** — 添加（创建新元素）、保存（将当前配置持久化到 Flash）、
  导出（下载 JSON）、导入（上传 JSON）和删除（移除选中的元素）。

---

## 3. 元素列表

元素列表中的每一行代表一个 `DisplayElement`：

| 列 | 说明 |
|---|---|
| Name | 唯一标识符字符串（例如 `temp`、`sys_ip`） |
| Type | `text`、`bar`、`rect`、`line` 或 `wifi_icon` |
| Position | 显示像素中的 x 和 y 坐标（以左上角为原点） |
| Value / Status | 文本元素的当前文本值；条形元素的填充比例 |

**系统元素**（名称以 `sys_` 为前缀）带有锁形图标。它们无法被永久删除——
若通过 API 删除，`ensureSystemElements()` 将在下次重启时自动重新创建。
其余元素为用户自定义元素，可自由添加、编辑或删除。

---

## 4. 实时预览画布

实时预览画布以 3 倍比例（128×64 的显示屏将呈现为 384×192 px 的画布）
在浏览器中渲染 OLED 内容。每当显示内容发生变化时，固件便通过
`/ws` 上的 WebSocket 连接将帧缓冲更新推送到浏览器。

由于渲染管线与硬件完全相同，预览画面具有像素级精度——包括字体尺寸、
条形填充级别和元素重叠效果。预览并非独立于设备的模拟渲染，而是由
硬件的实时数据驱动。

若 WebSocket 连接断开（设备重启或网络中断），画布将显示"已断开"覆盖层
并自动重新连接。

---

## 5. 添加元素

1. 单击操作栏中的 **Add** 按钮。
2. 弹出对话框。

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. 填写必填字段：
   - **Name** — 唯一标识符字符串。建议使用字母、数字、连字符和下划线。
     该名称用作 REST 调用的 URL 路径段（`/api/elements/<name>`、`/api/value/<name>`）。
   - **Type** — 选择 `text`、`bar`、`rect`、`line` 或 `wifi_icon` 之一。
   - **X / Y** — 元素在显示像素中的左上角坐标。（0, 0）为显示屏左上角。
   - **类型专属字段** — 选择类型后显示（例如字体大小、宽度/高度、方向）。
4. 单击 **Create**。该元素将发送至 `POST /api/elements`，立即出现在元素列表中，
   并在实时预览画布上可见。

通过对话框创建元素时，固件会自动将其保存到 LittleFS
（固件在 `POST /api/elements` 时调用 `config.save()`）。

---

## 6. 编辑元素

**通过属性面板：**

1. 在元素列表中单击某行以选中该元素。
2. 属性面板在右侧打开（在窄屏上以模态框形式显示）。

   ![Element editor panel](../img/webui/03-element-editor.png)

3. 修改任意属性值。每次修改将立即发送至 `PUT /api/elements/<name>`，
   并在实时预览画布上反映，无需刷新页面。

**通过在画布上拖放：**

1. 在预览画布上单击某个元素以选中它。
2. 将其拖动到新位置。拖动过程中，属性面板中的 x/y 值实时更新，
   硬件 OLED 也同步更新。
3. 松开以确认新位置。固件将自动把更改持久化到 LittleFS。

---

## 7. 元素类型概览

| 类型 | 用途 |
|---|---|
| `text` | 使用五种内置位图字体之一渲染字符串 |
| `bar` | 水平或垂直进度条/电平条 |
| `rect` | 实心或轮廓矩形，可选圆角 |
| `line` | 固定长度的水平或垂直线段 |
| `wifi_icon` | 由实时 RSSI 驱动的自动缩放 WiFi 信号图标 |

各类型的完整属性列表，请参见 [元素参考](elements.md)。

---

## 8. 系统元素

系统元素在首次启动时自动创建，若缺失则自动重新创建。
其名称已被保留，请勿将其用于用户自定义元素。

| Name | Type | 默认位置 | 说明 |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | 设备当前 IP 地址 |
| `sys_rssi` | `text` | x=0, y=12 | WiFi 信号强度，例如 `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | 自上次重启以来的运行时间，例如 `14m` |
| `sys_datetime` | `text` | x=0, y=36 | 通过 NTP 获取的当前日期和时间，使用 strftime 格式化 |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi 信号强度图标（4 格图标） |

`sys_datetime` 元素使用 `format` 属性（默认值：`"%H:%M %d.%m."`）
控制日期和时间的渲染格式。可在属性面板中使用任意 strftime 指令更改格式，例如：

- `"%H:%M"` — 仅显示小时和分钟
- `"%d.%m.%Y"` — 显示日/月/年
- `"%a %H:%M"` — 显示缩写星期名称和时间

---

## 9. 保存配置

通过**属性面板**和**拖放**进行的编辑会立即通过 REST 发送至固件，
无需任何保存操作即可在硬件 OLED 上生效。固件还会在每次 `PUT` 调用时
自动将更改持久化到 LittleFS。

通过 **WebSocket** 直接推送的编辑（例如来自外部脚本）会实时更新内存中的
元素值和显示内容，但**不会**自动保存到 Flash。若希望在重启后保留这些更改，
请在一系列 WebSocket 值更新后调用 `POST /api/save`
（或单击 Web UI 中的 **Save** 按钮）。

Web UI 中的 Save 按钮将调用 `POST /api/save`，固件响应后显示确认信息。

---

## 10. 导入与导出

### 导出

单击 **Export** 以将当前元素列表下载为 JSON 文件。该文件包含所有元素
（包括系统元素）的完整序列化状态。示例：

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
    "name": "temp",
    "type": "text",
    "x": 0,
    "y": 50,
    "visible": true,
    "isSystem": false,
    "fontSize": "medium",
    "value": "21.5 °C",
    "align": "left"
  }
]
```

### 导入

单击 **Import** 并选择之前导出的 JSON 文件。导入操作将调用
`POST /api/import`，该操作将：

1. 从内存中清除所有当前元素。
2. 从上传的 JSON 中加载元素。
3. 调用 `ensureSystemElements()` 以重新添加缺失的系统元素。
4. 将结果保存到 LittleFS。

**注意：** 导入将替换所有当前元素。如需备份，请先导出。
即使导入文件中不包含系统元素，系统元素也会始终被重新创建，
以确保显示屏正常运行。

---

## 11. 通过 WebSocket 实时更新

Web UI 与 `ws://<ip>/ws` 保持持久的 WebSocket 连接。该端点同样可供
外部应用程序使用，以便在不产生 HTTP 开销的情况下进行高频数据推送。

浏览器通过 WebSocket 实现以下功能：

- 接收实时显示更新（设备推送的像素数据）。
- 在页眉中显示连接状态指示器（绿点 = 已连接，红点 = 重新连接中）。
- 在延迟敏感的场景下，从属性面板发送元素更新。

外部代码可连接到同一 WebSocket：

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Update element "temp" to a new value
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update accepted");
  if (msg.error) console.error("Error:", msg.error);
};
```

固件对每条入站消息的响应为：成功时返回 `{"ok":true}`，失败时返回
`{"error":"<reason>"}`。完整的消息协议请参见
[API 参考 — WebSocket](api.md#12-websocket)。
