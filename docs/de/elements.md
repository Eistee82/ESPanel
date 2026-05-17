# Element-Referenz

[← Zurück zum Benutzerhandbuch](README.md)

## Inhaltsverzeichnis

1. [Gemeinsame Eigenschaften](#1-gemeinsame-eigenschaften)
2. [text-Element](#2-text-element)
3. [bar-Element](#3-bar-element)
4. [rect-Element](#4-rect-element)
5. [line-Element](#5-line-element)
6. [wifi_icon-Element](#6-wifi_icon-element)
7. [System-Elemente](#7-system-elemente)

---

## 1. Gemeinsame Eigenschaften

Diese Eigenschaften sind bei jedem Element unabhängig vom Typ vorhanden:

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `name` | string | — (erforderlich) | Eindeutige Bezeichnung. Wird als URL-Segment in REST-Aufrufen verwendet. |
| `type` | string | — (erforderlich) | Einer von: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Linker Rand des Elements in Display-Pixeln. Ursprung (0, 0) ist die obere linke Ecke. |
| `y` | integer | `0` | Oberer Rand des Elements in Display-Pixeln. |
| `visible` | boolean | `true` | Bei `false` nimmt das Element seine Position ein, wird aber nicht gerendert. |
| `isSystem` | boolean | `false` | Bei `true` für systemverwaltete Elemente (`sys_*`). System-Elemente werden beim Start automatisch neu erstellt, wenn sie fehlen. |

Elementnamen unterscheiden Groß- und Kleinschreibung und müssen in der
gesamten Elementliste eindeutig sein. Namen, die mit `sys_` beginnen, sind
für System-Elemente reserviert.

---

## 2. `text`-Element

Rendert eine UTF-8-Zeichenkette auf dem Display mit einer von fünf integrierten
Monochrom-Bitmap-Schriftarten aus U8g2.

### Eigenschaften

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `fontSize` | string | `"small"` | Schriftgrößen-Bezeichner. Siehe Tabelle unten. |
| `value` | string | `""` | Die anzuzeigende Textzeichenkette. |
| `format` | string | (nicht vorhanden) | strftime-Formatvorlage. Wird von `sys_datetime` verwendet, um das aktuelle Datum/die aktuelle Uhrzeit zu rendern. Hat keine Auswirkung auf Benutzer-Textelemente (setzen Sie `value` direkt). |
| `align` | string | `"left"` | Textausrichtung: `"left"`, `"center"` oder `"right"`. Die Ausrichtung bezieht sich auf die x-Position des Elements. |

### Schriftgrößen

Jede `fontSize`-Angabe wählt eine fest eingebaute U8g2-Bitmap-Schriftart aus:

| `fontSize` | U8g2-Schriftart | Zellgröße | Typische Verwendung |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Dichte Statuszeilen, Beschriftungen |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Standard; ca. 6 Zeilen auf einem 64 px hohen Display |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Gut lesbare Werte |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Hervorgehobene Messwerte |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px hoch | Einzelner großer Wert (z. B. Temperatur) |

Die Schriftarten `tiny` bis `large` sind zeichenbreitenfest — der Name kodiert
die Zellgröße in Pixeln; `xlarge` verwendet die große `logisoso32`-Displayschriftart.

### JSON-Beispiel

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

### sys_datetime-Format-Beispiel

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

## 3. `bar`-Element

Rendert einen rechteckigen Fortschrittsbalken, der sich ausgehend von einem
Ende auf Basis eines normierten Float-Werts füllt.

### Eigenschaften

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `width` | integer | `20` | Gesamtbreite des Balkens in Pixeln. |
| `height` | integer | `8` | Gesamthöhe des Balkens in Pixeln. |
| `direction` | string | `"horizontal"` | Füllrichtung: `"horizontal"` (von links nach rechts) oder `"vertical"` (von unten nach oben). |
| `value` | float | `0.0` | Füllstand, begrenzt auf `[0.0, 1.0]`. `0.0` = leer, `1.0` = vollständig gefüllt. |

Der Balkenrahmen wird immer gezeichnet; die Füllung ist proportional zu `value`.

### JSON-Beispiel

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

## 4. `rect`-Element

Rendert ein gefülltes oder umrandetes Rechteck, optional mit abgerundeten Ecken.

### Eigenschaften

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `width` | integer | `20` | Breite des Rechtecks in Pixeln. |
| `height` | integer | `10` | Höhe des Rechtecks in Pixeln. |
| `filled` | boolean | `false` | Bei `true` wird das Innere des Rechtecks mit weißen Pixeln gefüllt. Bei `false` wird nur der Rahmen gezeichnet. |
| `radius` | integer | `0` | Eckenradius in Pixeln. `0` = rechtwinklige Ecken. Werte größer als die Hälfte der kürzeren Seite werden von U8g2 begrenzt. |

### JSON-Beispiel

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

## 5. `line`-Element

Rendert eine horizontale oder vertikale Linie fester Länge.

### Eigenschaften

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `length` | integer | `20` | Länge der Linie in Pixeln. |
| `direction` | string | `"horizontal"` | Ausrichtung: `"horizontal"` (verläuft von x,y nach rechts) oder `"vertical"` (verläuft von x,y nach unten). |

Die Linie wird von (x, y) in der angegebenen Richtung gezeichnet. Sie ist stets
1 Pixel breit (die minimale U8g2-Linienbreite).

### JSON-Beispiel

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

## 6. `wifi_icon`-Element

Rendert eine WLAN-Signalstärke-Glyphe, deren Balkenanzahl automatisch anhand
des aktuellen RSSI-Werts ausgewählt wird. Das Element wird hauptsächlich vom
System-Element `sys_wifi` genutzt, kann aber auch manuell platziert werden.

### Eigenschaften

| Eigenschaft | Typ | Standard | Beschreibung |
|---|---|---|---|
| `width` | integer | `14` | Begrenzungsrahmen-Breite der Glyphe in Pixeln. |
| `height` | integer | `12` | Begrenzungsrahmen-Höhe der Glyphe in Pixeln. |

### RSSI-Schwellenwerte

| RSSI | Glyphe |
|---|---|
| > −50 dBm | 4 Balken (stark) |
| > −65 dBm | 3 Balken (mittel) |
| > −80 dBm | 2 Balken (schwach) |
| ≤ −80 dBm | 1 Balken (schlecht / getrennt) |

Die Glyphe wird vom Display-Engine der Firmware anhand des Live-RSSI zum
Render-Zeitpunkt gezeichnet; das Element selbst speichert keinen RSSI-Wert.

### JSON-Beispiel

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

## 7. System-Elemente

System-Elemente werden beim ersten Start automatisch durch
`ConfigManager::createDefaults()` erstellt und bei jedem nachfolgenden Start
durch `ensureSystemElements()` sichergestellt. Ihre Standardpositionen und
-eigenschaften:

| Name | Typ | x | y | Schrift | Standardwert | Hinweise |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Wird auf Geräte-IP bei WLAN-Verbindung aktualisiert |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Wird mit Live-RSSI-Messung aktualisiert |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Vergangene Zeit seit letztem Neustart |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Datum/Uhrzeit via NTP; Format `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Oben rechts; 14×12 px; automatische RSSI-Glyphe |

Ausführliche Verhaltensdetails finden Sie unter
[Web-Oberfläche — System-Elemente](webui.md#7-system-elemente).

Sie können jedes System-Element über `PUT /api/elements/<name>` verschieben
oder ausblenden, ohne dessen automatische Wertaktualisierungen zu beeinträchtigen.
Beispiel: `sys_ip` an den unteren Bildschirmrand verschieben:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
