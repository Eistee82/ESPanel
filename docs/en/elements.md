# Element Reference

[← Back to English manual](README.md)

## Table of Contents

1. [Common properties](#1-common-properties)
2. [text element](#2-text-element)
3. [bar element](#3-bar-element)
4. [rect element](#4-rect-element)
5. [line element](#5-line-element)
6. [wifi_icon element](#6-wifi_icon-element)
7. [System elements](#7-system-elements)

---

## 1. Common properties

These properties are present on every element regardless of type:

| Property | Type | Default | Description |
|---|---|---|---|
| `name` | string | — (required) | Unique identifier. Used as URL segment in REST calls. |
| `type` | string | — (required) | One of: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Left edge of the element in display pixels. Origin (0, 0) is the top-left corner. |
| `y` | integer | `0` | Top edge of the element in display pixels. |
| `visible` | boolean | `true` | When `false` the element occupies its position but is not rendered. |
| `isSystem` | boolean | `false` | Set to `true` for system-managed elements (`sys_*`). System elements are recreated automatically on boot if missing. |

Element names are case-sensitive and must be unique across the full element
list. Names starting with `sys_` are reserved for system elements.

---

## 2. `text` element

Renders a UTF-8 string on the display using one of five built-in monochrome
bitmap fonts from U8g2.

### Properties

| Property | Type | Default | Description |
|---|---|---|---|
| `fontSize` | string | `"small"` | Font size identifier. See table below. |
| `value` | string | `""` | The text string to display. |
| `format` | string | (absent) | strftime format template. Used by `sys_datetime` to render the current date/time. Has no effect on user text elements (set `value` directly). |
| `align` | string | `"left"` | Text alignment: `"left"`, `"center"`, or `"right"`. Alignment is relative to the element's x position. |

### Font sizes

Each `fontSize` selects a fixed U8g2 bitmap font built into the firmware:

| `fontSize` | U8g2 font | Cell size | Typical use |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Dense status lines, labels |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Default; fits ~6 rows on a 64 px display |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Readable values |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Prominent readings |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px tall | Single large value (e.g. temperature) |

The `tiny`–`large` fonts are fixed-width — the name encodes the cell size in
pixels; `xlarge` uses the large `logisoso32` display font.

### JSON example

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

### sys_datetime format example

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

## 3. `bar` element

Renders a rectangular progress bar that fills from one end toward the other
based on a normalised float value.

### Properties

| Property | Type | Default | Description |
|---|---|---|---|
| `width` | integer | `20` | Total width of the bar in pixels. |
| `height` | integer | `8` | Total height of the bar in pixels. |
| `direction` | string | `"horizontal"` | Fill direction: `"horizontal"` (left-to-right) or `"vertical"` (bottom-to-top). |
| `value` | float | `0.0` | Fill level, clamped to `[0.0, 1.0]`. `0.0` = empty, `1.0` = completely filled. |

The bar outline is always drawn; the fill is proportional to `value`.

### JSON example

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

## 4. `rect` element

Renders a filled or outlined rectangle, optionally with rounded corners.

### Properties

| Property | Type | Default | Description |
|---|---|---|---|
| `width` | integer | `20` | Width of the rectangle in pixels. |
| `height` | integer | `10` | Height of the rectangle in pixels. |
| `filled` | boolean | `false` | When `true`, the rectangle interior is filled with white pixels. When `false`, only the outline is drawn. |
| `radius` | integer | `0` | Corner radius in pixels. `0` = square corners. Values greater than half the shorter dimension are clamped by U8g2. |

### JSON example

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

## 5. `line` element

Renders a horizontal or vertical line of fixed length.

### Properties

| Property | Type | Default | Description |
|---|---|---|---|
| `length` | integer | `20` | Length of the line in pixels. |
| `direction` | string | `"horizontal"` | Orientation: `"horizontal"` (extends right from x,y) or `"vertical"` (extends downward from x,y). |

The line is drawn from (x, y) in the specified direction. It is always 1 pixel
wide (the minimum U8g2 line width).

### JSON example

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

## 6. `wifi_icon` element

Renders a WiFi signal-strength glyph whose bar count is automatically selected
based on the current RSSI value. The element is primarily used by the
`sys_wifi` system element but can also be placed manually.

### Properties

| Property | Type | Default | Description |
|---|---|---|---|
| `width` | integer | `14` | Bounding-box width of the glyph in pixels. |
| `height` | integer | `12` | Bounding-box height of the glyph in pixels. |

### RSSI thresholds

| RSSI | Glyph |
|---|---|
| > −50 dBm | 4 bars (strong) |
| > −65 dBm | 3 bars (medium) |
| > −80 dBm | 2 bars (weak) |
| ≤ −80 dBm | 1 bar (poor / disconnected) |

The glyph is drawn by the firmware's display engine using the live RSSI at
render time; the element itself stores no RSSI value.

### JSON example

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

## 7. System elements

System elements are created automatically on first boot by
`ConfigManager::createDefaults()` and re-ensured on every subsequent boot by
`ensureSystemElements()`. Their default positions and properties:

| Name | Type | x | y | Font | Default value | Notes |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Updated to device IP on WiFi connect |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Updated with live RSSI reading |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Elapsed time since last boot |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Date/time via NTP; format `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Top-right; 14×12 px; auto RSSI glyph |

For full behaviour details, see [Web UI — System elements](webui.md#7-system-elements).

You can reposition or hide any system element via `PUT /api/elements/<name>`
without affecting its automatic value updates. For example, to move `sys_ip`
to the bottom of the screen:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
