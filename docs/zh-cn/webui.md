# Web UI 指南

[← 返回中文手册](README.md)

> Web 界面本身使用德语。本指南列出了每个控件的德语标签及其含义，
> 无论您使用何种语言，都可以顺利操作界面。

## 目录

1. [打开 Web UI](#1-打开-web-ui)
2. [界面布局](#2-界面布局)
3. [实时预览画布](#3-实时预览画布)
4. [添加元素](#4-添加元素)
5. [选择与编辑元素](#5-选择与编辑元素)
6. [元素类型](#6-元素类型)
7. [系统元素](#7-系统元素)
8. [设置对话框](#8-设置对话框)
9. [保存、导出与导入](#9-保存导出与导入)
10. [内置 API 测试工具](#10-内置-api-测试工具)
11. [全屏模式](#11-全屏模式)

---

## 1. 打开 Web UI

设备加入 WiFi 网络后，OLED 将显示其分配的 IP 地址，
例如 `192.168.1.42`。在同一网络中的任意设备上打开浏览器并访问：

```
http://192.168.1.42/
```

页面嵌入在固件本身（PROGMEM）中，因此始终与已安装的固件版本保持一致，
无需互联网连接。

![Web UI overview](../img/webui/01-overview.png)

---

## 2. 界面布局

页面分为三个区域：

- **页眉** — 标题 `ESP32 Display Controller`，旁边显示固件版本和开发板名称
  （例如 `v1.0.0 / heltec-wifi-kit-32-v3`），以及五个按钮：
  **Vollbild**（全屏）、**Export**（导出）、**Import**（导入）、
  **Einstellungen**（设置）和 **Speichern**（保存）。
- **画布面板**（中央）— 实时预览画布、画布下方的五个元素创建按钮，
  以及其下方的内置 API 测试工具。
- **元素面板**（右侧，标题为 **Element**）— 用于选择元素的下拉菜单，
  以及所选元素的属性表单。

---

## 3. 实时预览画布

画布以 4 倍比例镜像 OLED 内容（128×64 的显示屏呈现为 512×256 px）。
浏览器约每秒两次轮询 `GET /api/display` 并重绘画布，
因此预览与硬件的延迟约为半秒以内。像素以青色显示在黑色背景上——
与物理 OLED 所显示的内容完全一致。

您可以直接在画布上操作：

- **单击**元素以选中它——红色轮廓标记当前选中项。
- **拖动**已选中的元素以移动它。松开后，新位置将通过
  `PUT /api/elements/<name>` 发送至设备并保存到 Flash。
- **单击空白区域**以取消选中。

![Live preview canvas](../img/webui/04-canvas-preview.png)

---

## 4. 添加元素

画布下方的五个按钮分别创建一种类型的元素：

| 按钮 | 创建内容 |
|---|---|
| **+ Text** | 文本元素 |
| **+ Balken** | 条形元素 |
| **+ Rechteck** | 矩形元素 |
| **+ Linie** | 线段元素 |
| **+ WiFi Icon** | WiFi 信号图标元素 |

单击按钮后，浏览器提示输入名称（`Name des Elements:`）。
输入唯一名称并确认。元素将通过 `POST /api/elements` 以默认属性创建，
保存到 Flash，置于位置 (10, 10)，并立即进入已选中状态，可直接编辑。

元素名称必须唯一——重复使用已有名称会显示错误。
固件最多支持 20 个元素，包含 5 个系统元素在内。

---

## 5. 选择与编辑元素

选择元素有两种方式：

- 在右侧面板顶部的 **Element** 下拉菜单中选择，或
- 在画布上单击该元素。

属性表单随即显示：

- **Name**（名称）、**Typ**（类型）— 只读。
- **X**、**Y** — 显示像素坐标；(0, 0) 为左上角。
- **Sichtbar**（可见）— 取消勾选以隐藏元素而不删除。
- **类型专属字段** — 详见[第 6 节](#6-元素类型)。
- **Loeschen**（删除）— 弹出确认后移除该元素。

每次修改将立即通过 `PUT /api/elements/<name>` 发送并持久化到 Flash；
画布在下次轮询时反映更改。无需单独的"应用"步骤。

![Element property form](../img/webui/02-element-editor.png)

---

## 6. 元素类型

属性表单根据元素类型显示不同字段：

| 类型 | 属性表单中的字段（德语标签 — 含义） |
|---|---|
| `text` | **Schriftgroesse**（字体大小：tiny / small / medium / large / xlarge），**Ausrichtung**（对齐：Links / Mitte / Rechts），**Wert**（文本值），**Datumsformat**（strftime 格式——仅 `sys_datetime` 显示） |
| `bar` | **Breite**（宽度），**Hoehe**（高度），**Richtung**（方向：horizontal / vertical），**Wert (0-1)**（填充级别） |
| `rect` | **Breite**（宽度），**Hoehe**（高度），**Gefuellt**（是否填充），**Eckenradius**（圆角半径） |
| `line` | **Laenge**（长度），**Richtung**（方向） |
| `wifi_icon` | **Breite**（宽度），**Hoehe**（高度） |

各类型的完整属性列表、默认值及允许值，请参见[元素参考](elements.md)。

---

## 7. 系统元素

系统元素在首次启动时自动创建，若缺失则自动重新创建。
其名称已被保留，请勿将其用于用户自定义元素。

| Name | Type | 默认位置 | 说明 |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | 设备当前 IP 地址 |
| `sys_rssi` | `text` | x=0, y=12 | WiFi 信号强度，例如 `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | 自上次重启以来的运行时间，例如 `14m` |
| `sys_datetime` | `text` | x=0, y=36 | 通过 NTP 获取的当前日期和时间，使用 strftime 格式化 |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi 信号强度图标 |

`sys_datetime` 元素使用 `format` 属性（默认值：`"%H:%M %d.%m."`）
控制日期和时间的渲染格式。可在属性表单的 **Datumsformat** 字段中
使用任意 strftime 指令更改格式，例如：

- `"%H:%M"` — 仅显示小时和分钟
- `"%d.%m.%Y"` — 显示日/月/年
- `"%a %H:%M"` — 显示缩写星期名称和时间

系统元素在 **Element** 下拉菜单中带有 `(System)` 后缀。
可对其进行移位或隐藏操作；若删除，下次重启时会在默认位置重新创建。

---

## 8. 设置对话框

点击 **Einstellungen** 按钮将打开一个小型对话框，其中显示：

- 用于时间同步的 **NTP 服务器**（`pool.ntp.org`，固件中固定不变），以及
- 关于更改 WiFi 凭据的说明。

点击 **Schliessen** 关闭对话框。若需实际重置存储的 WiFi 凭据，
请参见[安装 → 重置 WiFi 凭据](installation.md#10-重置-wifi-凭据)。

---

## 9. 保存、导出与导入

- **Speichern**（保存）— 调用 `POST /api/save`；按钮短暂显示 `Gespeichert!`。
  通过属性表单和画布拖动所做的编辑*已经*自动保存——每次 `PUT` 请求都会持久化到
  Flash。显式保存主要适用于从外部推送的仅值更新
  （`POST /api/value/<name>` 或 WebSocket 端点），这些操作不会自动保存。
- **Export**（导出）— 将完整元素列表下载为 JSON 文件
  （`esp32_display_config.json`）。
- **Import**（导入）— 选择之前导出的 JSON 文件。确认后通过 `POST /api/import`
  替换所有元素；任何缺失的系统元素将自动重新创建。

---

## 10. 内置 API 测试工具

画布下方列出了设备的 REST 端点及实时"试用"控件——
无需任何外部工具即可发送请求并查看响应。
通用部分（**Allgemeine API Endpoints**）涵盖 `GET /api/elements`、
`POST /api/elements` 和 `POST /api/save`。
选中某个元素后，元素专属部分将追加该元素的
`POST /api/value/<name>`、`PUT /api/elements/<name>` 和
`DELETE /api/elements/<name>`。

**ioBroker Blockly Tipp** 信息框显示了从 ioBroker 推送值所需的精确 HTTP POST 格式。

![Built-in API tester](../img/webui/03-api-tester.png)

完整协议请参见 [API 参考](api.md)；完整的家庭自动化集成方案请参见
[集成指南](integration.md)。

---

## 11. 全屏模式

点击 **Vollbild** 按钮将隐藏页眉、创建按钮和属性面板，
并将画布缩放以填满整个窗口——适合将浏览器本身用作显示器的场景。
角落处的 **Zurueck**（返回）按钮可退出全屏。
在 URL 后附加 `?fullscreen`（`http://192.168.1.42/?fullscreen`）
可直接以全屏模式打开页面。
