# Web UI Guide

[← Back to English manual](README.md)

> The web interface itself is in German. This guide gives the German label of
> every control together with its meaning, so the UI is usable whatever
> language you read.

## Table of Contents

1. [Opening the web UI](#1-opening-the-web-ui)
2. [Screen layout](#2-screen-layout)
3. [Live preview canvas](#3-live-preview-canvas)
4. [Adding an element](#4-adding-an-element)
5. [Selecting and editing an element](#5-selecting-and-editing-an-element)
6. [Element types](#6-element-types)
7. [System elements](#7-system-elements)
8. [Settings dialog](#8-settings-dialog)
9. [Saving, export and import](#9-saving-export-and-import)
10. [Built-in API tester](#10-built-in-api-tester)
11. [Fullscreen mode](#11-fullscreen-mode)

---

## 1. Opening the web UI

After the device joins your WiFi network the OLED shows its IP address, for
example `192.168.1.42`. Open a browser on any device in the same network and
navigate to:

```
http://192.168.1.42/
```

The page is embedded in the firmware itself (PROGMEM), so it always matches the
installed firmware version and needs no internet connection.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Screen layout

The page has three areas:

- **Header** — the title `ESP32 Display Controller` with the firmware version
  and board name beside it (e.g. `v1.0.0 / heltec-wifi-kit-32-v3`), followed by
  five buttons: **Vollbild** (fullscreen), **Export**, **Import**,
  **Einstellungen** (settings) and **Speichern** (save).
- **Canvas panel** (centre) — the live preview, the five element-creation
  buttons beneath it, and the built-in API tester below those.
- **Element panel** (right, headed **Element**) — a dropdown to choose an
  element and the property form for the selected one.

---

## 3. Live preview canvas

The canvas mirrors the OLED at 4× scale (a 128×64 display is shown as
512×256 px). The browser polls `GET /api/display` about twice per second and
redraws the canvas, so the preview follows the hardware within roughly half a
second. Pixels are drawn cyan on black — the same content the physical OLED
shows.

You can work directly on the canvas:

- **Click** an element to select it — a red outline marks the selection.
- **Drag** a selected element to move it. On release the new position is sent
  to the device with `PUT /api/elements/<name>` and saved to flash.
- **Click empty space** to deselect.

![Live preview canvas](../img/webui/04-canvas-preview.png)

---

## 4. Adding an element

Five buttons below the canvas create elements, one per type:

| Button | Creates |
|---|---|
| **+ Text** | a text element |
| **+ Balken** | a bar element |
| **+ Rechteck** | a rectangle element |
| **+ Linie** | a line element |
| **+ WiFi Icon** | a WiFi-signal icon element |

Click a button; the browser prompts for a name (`Name des Elements:`). Enter a
unique name and confirm. The element is created via `POST /api/elements` with
default properties, saved to flash, placed at position (10, 10) and selected
straight away so you can edit it.

Element names must be unique — reusing a name shows an error. The firmware
holds at most 20 elements in total, including the 5 system elements.

---

## 5. Selecting and editing an element

Select an element in one of two ways:

- pick it from the **Element** dropdown at the top of the right-hand panel, or
- click it on the canvas.

The property form then appears:

- **Name**, **Typ** (type) — read-only.
- **X**, **Y** — position in display pixels; (0, 0) is the top-left corner.
- **Sichtbar** (visible) — uncheck to hide the element without deleting it.
- **Type-specific fields** — see [section 6](#6-element-types).
- **Loeschen** (delete) — removes the element after a confirmation prompt.

Every change is sent immediately as `PUT /api/elements/<name>` and persisted to
flash; the canvas reflects it on the next poll. There is no separate "apply"
step.

![Element property form](../img/webui/02-element-editor.png)

---

## 6. Element types

The property form shows different fields depending on the element type:

| Type | Fields in the property form (German label — meaning) |
|---|---|
| `text` | **Schriftgroesse** (font size: tiny / small / medium / large / xlarge), **Ausrichtung** (alignment: Links / Mitte / Rechts), **Wert** (the text value), **Datumsformat** (strftime format — shown for `sys_datetime`) |
| `bar` | **Breite** (width), **Hoehe** (height), **Richtung** (direction: horizontal / vertical), **Wert (0-1)** (fill level) |
| `rect` | **Breite** (width), **Hoehe** (height), **Gefuellt** (filled), **Eckenradius** (corner radius) |
| `line` | **Laenge** (length), **Richtung** (direction) |
| `wifi_icon` | **Breite** (width), **Hoehe** (height) |

See the [Element Reference](elements.md) for every property, its default value
and its allowed values.

---

## 7. System elements

System elements are created automatically on first boot and recreated if
missing. Their names are reserved; do not reuse them for user elements.

| Name | Type | Default position | Description |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Current IP address of the device |
| `sys_rssi` | `text` | x=0, y=12 | WiFi signal strength, e.g. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Time elapsed since last boot, e.g. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Current date and time from NTP, formatted with strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi signal-strength icon |

The `sys_datetime` element uses the `format` property (default: `"%H:%M %d.%m."`)
to control how the date and time are rendered. You can change the format in the
property form (field **Datumsformat**) using any strftime directives, for
example:

- `"%H:%M"` — hours and minutes only
- `"%d.%m.%Y"` — day/month/year
- `"%a %H:%M"` — abbreviated weekday + time

System elements appear in the **Element** dropdown with a `(System)` suffix.
They can be repositioned or hidden, but if deleted they are recreated at their
default positions on the next reboot.

---

## 8. Settings dialog

The **Einstellungen** button opens a small dialog showing:

- the **NTP server** used for time synchronisation (`pool.ntp.org`, fixed in
  the firmware), and
- a note about changing the WiFi credentials.

Close it with **Schliessen**. To actually reset the stored WiFi credentials,
follow [Installation → Resetting WiFi credentials](installation.md#10-resetting-wifi-credentials).

---

## 9. Saving, export and import

- **Speichern** (save) — calls `POST /api/save`; the button briefly shows
  `Gespeichert!`. Edits made through the property form and by dragging on the
  canvas are *already* saved automatically — every `PUT` persists to flash. An
  explicit save is mainly useful after value-only updates pushed from outside
  (`POST /api/value/<name>` or the WebSocket endpoint), which do not auto-save.
- **Export** — downloads the full element list as a JSON file
  (`esp32_display_config.json`).
- **Import** — choose a previously exported JSON file. After a confirmation it
  replaces all elements via `POST /api/import`; any missing system elements are
  recreated automatically.

---

## 10. Built-in API tester

Below the canvas the page lists the device's REST endpoints with live
"try it" controls — you can send a request and see the response without any
external tool. The general section (**Allgemeine API Endpoints**) covers
`GET /api/elements`, `POST /api/elements` and `POST /api/save`. When an element
is selected, an element-specific section adds `POST /api/value/<name>`,
`PUT /api/elements/<name>` and `DELETE /api/elements/<name>` for that element.

An **ioBroker Blockly Tipp** box shows the exact HTTP POST needed to feed a
value from ioBroker.

![Built-in API tester](../img/webui/03-api-tester.png)

For the full protocol see the [API Reference](api.md); for ready-made
home-automation setups see the [Integration Guide](integration.md).

---

## 11. Fullscreen mode

The **Vollbild** button hides the header, the creation buttons and the property
panel, and scales the canvas to fill the window — useful when the browser
itself is the display. A **Zurueck** (back) button in the corner leaves
fullscreen again. Appending `?fullscreen` to the URL
(`http://192.168.1.42/?fullscreen`) opens the page directly in fullscreen.
