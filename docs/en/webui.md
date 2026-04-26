# Web UI Guide

[← Back to English manual](README.md)

## Table of Contents

1. [Opening the Web UI](#1-opening-the-web-ui)
2. [Main screen layout](#2-main-screen-layout)
3. [Element list](#3-element-list)
4. [Live preview canvas](#4-live-preview-canvas)
5. [Adding an element](#5-adding-an-element)
6. [Editing an element](#6-editing-an-element)
7. [Element types summary](#7-element-types-summary)
8. [System elements](#8-system-elements)
9. [Saving the configuration](#9-saving-the-configuration)
10. [Import and export](#10-import-and-export)
11. [Live updates over WebSocket](#11-live-updates-over-websocket)

---

## 1. Opening the Web UI

After the device has joined your WiFi network the OLED displays its assigned IP
address, for example `192.168.1.42`. Open any modern web browser on any device
on the same network and navigate to:

```
http://192.168.1.42/
```

The web UI loads from PROGMEM (the firmware itself), so it is always in sync
with the installed firmware version. No internet connection is required.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Main screen layout

The page is divided into four areas:

- **Header** — shows the firmware version (fetched from `GET /api/info`) and a
  connection-status indicator for the WebSocket link to the device.
- **Live preview canvas** — a pixel-accurate, 3× scaled mirror of the physical
  OLED, updated in real time. What you see in the canvas is exactly what the
  hardware is currently displaying.
- **Element list** — a table listing every element on the display. Columns show
  the element name, type, position (x, y), and current value or status. Click
  any row to select and edit that element.
- **Action buttons** — Add (create a new element), Save (persist current config
  to flash), Export (download JSON), Import (upload JSON), and Delete (remove
  the selected element).

---

## 3. Element list

Each row in the element list represents one `DisplayElement`:

| Column | Description |
|---|---|
| Name | Unique identifier string (e.g. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line`, or `wifi_icon` |
| Position | x and y coordinates in display pixels (top-left origin) |
| Value / Status | Current text value for text elements; fill ratio for bars |

**System elements** (names prefixed with `sys_`) are shown with a lock icon.
They cannot be permanently deleted — if removed via the API they are
automatically recreated on the next reboot by `ensureSystemElements()`. All
other elements are user-owned and can be freely added, edited, or removed.

---

## 4. Live preview canvas

The live preview canvas renders the OLED content in the browser at 3× scale
(so a 128×64 display appears as a 384×192 px canvas). The firmware pushes
framebuffer updates to the browser over the WebSocket connection at `/ws`
whenever the display content changes.

Because the rendering pipeline is identical to the hardware, the preview is
pixel-accurate — including font metrics, bar fill level, and element overlap.
There is no simulated rendering separate from the device; the preview is driven
by live data from the hardware.

If the WebSocket connection drops (device reboot, network interruption), the
canvas shows a "disconnected" overlay and reconnects automatically.

---

## 5. Adding an element

1. Click the **Add** button in the action bar.
2. A dialog opens.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Fill in the required fields:
   - **Name** — a unique identifier string. Letters, digits, hyphens, and
     underscores are safe choices. The name is used as the URL path segment in
     REST calls (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — select one of `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — top-left corner of the element in display pixels. (0, 0) is
     the top-left corner of the display.
   - **Type-specific fields** — appear after selecting the type (e.g. font
     size, width/height, direction).
4. Click **Create**. The element is sent to `POST /api/elements`, appears in
   the element list immediately, and is visible on the live preview canvas.

The element is also saved to LittleFS automatically when created through the
dialog (the firmware calls `config.save()` on `POST /api/elements`).

---

## 6. Editing an element

**Via the property panel:**

1. Click an element row in the element list to select it.
2. The property panel opens on the right (or in a modal on narrow screens).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Change any property value. Each change is sent to
   `PUT /api/elements/<name>` immediately and reflected on the live preview
   canvas without a page reload.

**Via drag-and-drop on the canvas:**

1. Click an element on the preview canvas to select it.
2. Drag it to a new position. The x/y values in the property panel update as
   you drag, and the hardware OLED updates in real time.
3. Release to commit the new position. The firmware persists the change to
   LittleFS automatically.

---

## 7. Element types summary

| Type | Purpose |
|---|---|
| `text` | Render a string using one of five built-in bitmap fonts |
| `bar` | Horizontal or vertical progress / level bar |
| `rect` | Filled or outlined rectangle, optionally with rounded corners |
| `line` | Horizontal or vertical line of fixed length |
| `wifi_icon` | Auto-scaling WiFi signal glyph driven by live RSSI |

See [Element Reference](elements.md) for the full property listing of each type.

---

## 8. System elements

System elements are created automatically on first boot and recreated if
missing. Their names are reserved; do not reuse them for user elements.

| Name | Type | Default position | Description |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Current IP address of the device |
| `sys_rssi` | `text` | x=0, y=12 | WiFi signal strength, e.g. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Time elapsed since last boot, e.g. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Current date and time from NTP, formatted with strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi signal-strength icon (4-bar glyph) |

The `sys_datetime` element uses the `format` property (default: `"%H:%M %d.%m."`)
to control how the date and time are rendered. You can change the format in the
property panel using any strftime directives, for example:

- `"%H:%M"` — hours and minutes only
- `"%d.%m.%Y"` — day/month/year
- `"%a %H:%M"` — abbreviated weekday + time

---

## 9. Saving the configuration

Edits made through the **property panel** and **drag-and-drop** are sent to
the firmware immediately over REST and take effect on the hardware OLED without
any save action. However, they are also persisted to LittleFS automatically by
the firmware on each `PUT` call.

Edits pushed directly via **WebSocket** (e.g. from an external script) update
the in-memory element values and the display in real time but are **not**
automatically saved to flash. Call `POST /api/save` (or click the **Save**
button in the web UI) after a series of WebSocket value updates if you want
them to survive a reboot.

The Save button in the web UI calls `POST /api/save` and shows a confirmation
once the firmware responds.

---

## 10. Import and export

### Export

Click **Export** to download the current element list as a JSON file. The file
contains the full serialized state of every element (including system elements).
Example:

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

### Import

Click **Import** and select a previously exported JSON file. The import
operation calls `POST /api/import`, which:

1. Clears all current elements from memory.
2. Loads the elements from the uploaded JSON.
3. Calls `ensureSystemElements()` to re-add any missing system elements.
4. Saves the result to LittleFS.

**Caution:** Import replaces all current elements. Export first if you want a
backup. System elements are always recreated even if absent from the import
file, so the display remains functional.

---

## 11. Live updates over WebSocket

The web UI maintains a persistent WebSocket connection to `ws://<ip>/ws`. This
same endpoint is available to external applications for high-frequency value
pushes without HTTP overhead.

The browser uses the WebSocket to:

- Receive live display updates (pixel data pushed from the device).
- Display a connection-status indicator in the header (green dot = connected,
  red dot = reconnecting).
- Optionally send element updates from the property panel when latency matters.

External code can connect to the same WebSocket:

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

The firmware responds to each inbound message with `{"ok":true}` on success or
`{"error":"<reason>"}` on failure. See [API Reference — WebSocket](api.md#12-websocket)
for the full message protocol.
