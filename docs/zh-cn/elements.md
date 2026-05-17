# 元素参考

[← 返回中文手册](README.md)

## 目录

1. [通用属性](#1-通用属性)
2. [text 元素](#2-text-元素)
3. [bar 元素](#3-bar-元素)
4. [rect 元素](#4-rect-元素)
5. [line 元素](#5-line-元素)
6. [wifi_icon 元素](#6-wifi_icon-元素)
7. [系统元素](#7-系统元素)

---

## 1. 通用属性

以下属性存在于所有元素中，与类型无关：

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `name` | string | —（必填） | 唯一标识符。用作 REST 调用中的 URL 路径段。 |
| `type` | string | —（必填） | 取值之一：`text`、`bar`、`rect`、`line`、`wifi_icon`。 |
| `x` | integer | `0` | 元素在显示像素中的左边界。原点（0, 0）为左上角。 |
| `y` | integer | `0` | 元素在显示像素中的上边界。 |
| `visible` | boolean | `true` | 为 `false` 时，元素占据其位置但不进行渲染。 |
| `isSystem` | boolean | `false` | 系统管理的元素（`sys_*`）设置为 `true`。若启动时缺失，系统元素将自动重新创建。 |

元素名称区分大小写，且在整个元素列表中必须唯一。
以 `sys_` 开头的名称保留给系统元素使用。

---

## 2. `text` 元素

使用 U8g2 提供的五种内置单色位图字体之一，在显示屏上渲染 UTF-8 字符串。

### 属性

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `fontSize` | string | `"small"` | 字体大小标识符，详见下表。 |
| `value` | string | `""` | 要显示的文本字符串。 |
| `format` | string | （缺省） | strftime 格式模板。由 `sys_datetime` 用于渲染当前日期/时间。对用户文本元素无效（请直接设置 `value`）。 |
| `align` | string | `"left"` | 文本对齐方式：`"left"`、`"center"` 或 `"right"`。对齐以元素的 x 坐标为基准。 |

### 字体大小

每个 `fontSize` 值对应固件内置的一种固定 U8g2 位图字体：

| `fontSize` | U8g2 字体 | 字符格大小 | 典型用途 |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | 密集状态行、标签 |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | 默认值；在 64 px 高的显示屏上可容纳约 6 行 |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | 可读性较好的数值 |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | 突出显示的读数 |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px 高 | 单个大值（例如温度） |

`tiny`–`large` 为等宽字体，名称中的数字即像素格尺寸；
`xlarge` 使用大号 `logisoso32` 显示字体。

### JSON 示例

```json
{
  "name": "temp",
  "type": "text",
  "x": 0,
  "y": 48,
  "visible": true,
  "isSystem": false,
  "fontSize": "large",
  "value": "22.4 °C",
  "align": "left"
}
```

### sys_datetime 格式示例

```json
{
  "name": "sys_datetime",
  "type": "text",
  "x": 0,
  "y": 36,
  "visible": true,
  "isSystem": true,
  "fontSize": "small",
  "value": "NTP...",
  "format": "%H:%M %d.%m.",
  "align": "left"
}
```

---

## 3. `bar` 元素

根据归一化浮点值，渲染一个从一端向另一端填充的矩形进度条。

### 属性

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `width` | integer | `20` | 条形图的总宽度（像素）。 |
| `height` | integer | `8` | 条形图的总高度（像素）。 |
| `direction` | string | `"horizontal"` | 填充方向：`"horizontal"`（从左到右）或 `"vertical"`（从下到上）。 |
| `value` | float | `0.0` | 填充级别，钳制在 `[0.0, 1.0]` 范围内。`0.0` 表示空，`1.0` 表示完全填满。 |

条形图的轮廓始终绘制，填充量与 `value` 成比例。

### JSON 示例

```json
{
  "name": "cpu_load",
  "type": "bar",
  "x": 10,
  "y": 55,
  "visible": true,
  "isSystem": false,
  "width": 108,
  "height": 6,
  "direction": "horizontal",
  "value": 0.42
}
```

---

## 4. `rect` 元素

渲染实心或轮廓矩形，可选圆角。

### 属性

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `width` | integer | `20` | 矩形宽度（像素）。 |
| `height` | integer | `10` | 矩形高度（像素）。 |
| `filled` | boolean | `false` | 为 `true` 时，矩形内部用白色像素填充。为 `false` 时，仅绘制轮廓。 |
| `radius` | integer | `0` | 圆角半径（像素）。`0` 表示直角。大于较短边一半的值将被 U8g2 自动钳制。 |

### JSON 示例

```json
{
  "name": "border",
  "type": "rect",
  "x": 0,
  "y": 0,
  "visible": true,
  "isSystem": false,
  "width": 128,
  "height": 64,
  "filled": false,
  "radius": 4
}
```

---

## 5. `line` 元素

渲染固定长度的水平或垂直线段。

### 属性

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `length` | integer | `20` | 线段长度（像素）。 |
| `direction` | string | `"horizontal"` | 方向：`"horizontal"`（从 x,y 向右延伸）或 `"vertical"`（从 x,y 向下延伸）。 |

线段从（x, y）开始沿指定方向绘制，宽度始终为 1 像素（U8g2 最小线宽）。

### JSON 示例

```json
{
  "name": "divider",
  "type": "line",
  "x": 0,
  "y": 46,
  "visible": true,
  "isSystem": false,
  "length": 128,
  "direction": "horizontal"
}
```

---

## 6. `wifi_icon` 元素

渲染 WiFi 信号强度图标，图标的格数根据当前 RSSI 值自动选择。
该元素主要由 `sys_wifi` 系统元素使用，也可手动放置。

### 属性

| 属性 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `width` | integer | `14` | 图标边界框宽度（像素）。 |
| `height` | integer | `12` | 图标边界框高度（像素）。 |

### RSSI 阈值

| RSSI | 图标 |
|---|---|
| > −50 dBm | 4 格（强） |
| > −65 dBm | 3 格（中） |
| > −80 dBm | 2 格（弱） |
| ≤ −80 dBm | 1 格（差/断开） |

图标由固件的显示引擎在渲染时根据实时 RSSI 绘制，元素本身不存储 RSSI 值。

### JSON 示例

```json
{
  "name": "sys_wifi",
  "type": "wifi_icon",
  "x": 114,
  "y": 0,
  "visible": true,
  "isSystem": true,
  "width": 14,
  "height": 12
}
```

---

## 7. 系统元素

系统元素在首次启动时由 `ConfigManager::createDefaults()` 自动创建，
并在每次后续启动时由 `ensureSystemElements()` 确保其存在。
其默认位置和属性如下：

| Name | Type | x | y | Font | 默认值 | 备注 |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | WiFi 连接后更新为设备 IP |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | 实时 RSSI 读数 |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | 自上次重启以来的运行时间 |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | 通过 NTP 获取的日期/时间；格式 `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | 右上角；14×12 px；自动 RSSI 图标 |

完整的行为详情，请参见 [Web UI — 系统元素](webui.md#7-系统元素)。

可通过 `PUT /api/elements/<name>` 移动或隐藏任意系统元素，
而不影响其自动值更新。例如，将 `sys_ip` 移至屏幕底部：

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
