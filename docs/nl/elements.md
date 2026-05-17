# Elementreferentie

[← Terug naar de Nederlandse handleiding](README.md)

## Inhoudsopgave

1. [Gemeenschappelijke eigenschappen](#1-gemeenschappelijke-eigenschappen)
2. [text-element](#2-text-element)
3. [bar-element](#3-bar-element)
4. [rect-element](#4-rect-element)
5. [line-element](#5-line-element)
6. [wifi_icon-element](#6-wifi_icon-element)
7. [Systeemelementen](#7-systeemelementen)

---

## 1. Gemeenschappelijke eigenschappen

Deze eigenschappen zijn aanwezig op elk element, ongeacht het type:

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `name` | string | — (vereist) | Unieke identificator. Gebruikt als URL-segment in REST-aanroepen. |
| `type` | string | — (vereist) | Een van: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Linkerrand van het element in beeldschermpixels. Oorsprong (0, 0) is de linkerbovenhoek. |
| `y` | integer | `0` | Bovenrand van het element in beeldschermpixels. |
| `visible` | boolean | `true` | Wanneer `false` neemt het element zijn positie in maar wordt het niet weergegeven. |
| `isSystem` | boolean | `false` | Ingesteld op `true` voor systeembeheerde elementen (`sys_*`). Systeemelementen worden automatisch opnieuw aangemaakt bij opstarten als ze ontbreken. |

Elementnamen zijn hoofdlettergevoelig en moeten uniek zijn in de volledige elementenlijst.
Namen die beginnen met `sys_` zijn gereserveerd voor systeemelementen.

---

## 2. `text`-element

Geeft een UTF-8-reeks weer op het scherm met een van de vijf ingebouwde monochrome
bitmaplettertypen van U8g2.

### Eigenschappen

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `fontSize` | string | `"small"` | Lettergroot-identifier. Zie de onderstaande tabel. |
| `value` | string | `""` | De weer te geven tekstreeks. |
| `format` | string | (afwezig) | strftime-opmaakmjabloon. Gebruikt door `sys_datetime` om de huidige datum/tijd te renderen. Heeft geen effect op gebruikerstekstelementen (stel `value` direct in). |
| `align` | string | `"left"` | Tekstuitlijning: `"left"`, `"center"` of `"right"`. Uitlijning is relatief ten opzichte van de x-positie van het element. |

### Lettergroottes

Elke `fontSize` selecteert een vast U8g2-bitmaplettertype dat in de firmware is ingebouwd:

| `fontSize` | U8g2-lettertype | Celgrootte | Typisch gebruik |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Compacte statusregels, labels |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Standaard; past ~6 rijen op een 64 px hoog scherm |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Leesbare waarden |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Prominente metingen |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px hoog | Één grote waarde (bijv. temperatuur) |

De lettertypen `tiny`–`large` zijn vaste breedte — de naam codeert de celgrootte in pixels;
`xlarge` gebruikt het grote weergavelettertype `logisoso32`.

### JSON-voorbeeld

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

### sys_datetime-opmaakvoor beeld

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

## 3. `bar`-element

Geeft een rechthoekige voortgangsbalk weer die van het ene naar het andere uiteinde
vult op basis van een genormaliseerde float-waarde.

### Eigenschappen

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `width` | integer | `20` | Totale breedte van de balk in pixels. |
| `height` | integer | `8` | Totale hoogte van de balk in pixels. |
| `direction` | string | `"horizontal"` | Vulrichting: `"horizontal"` (van links naar rechts) of `"vertical"` (van onder naar boven). |
| `value` | float | `0.0` | Vulniveau, begrensd tot `[0.0, 1.0]`. `0.0` = leeg, `1.0` = volledig gevuld. |

De balkcontour wordt altijd getekend; de vulling is proportioneel aan `value`.

### JSON-voorbeeld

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

## 4. `rect`-element

Geeft een gevulde of omlijnde rechthoek weer, optioneel met afgeronde hoeken.

### Eigenschappen

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `width` | integer | `20` | Breedte van de rechthoek in pixels. |
| `height` | integer | `10` | Hoogte van de rechthoek in pixels. |
| `filled` | boolean | `false` | Wanneer `true` wordt het binnenste van de rechthoek gevuld met witte pixels. Wanneer `false` wordt alleen de omtrek getekend. |
| `radius` | integer | `0` | Hoekstraal in pixels. `0` = rechte hoeken. Waarden groter dan de helft van de kortere dimensie worden begrensd door U8g2. |

### JSON-voorbeeld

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

## 5. `line`-element

Geeft een horizontale of verticale lijn van vaste lengte weer.

### Eigenschappen

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `length` | integer | `20` | Lengte van de lijn in pixels. |
| `direction` | string | `"horizontal"` | Oriëntatie: `"horizontal"` (strekt zich naar rechts uit vanaf x,y) of `"vertical"` (strekt zich naar beneden uit vanaf x,y). |

De lijn wordt getekend vanuit (x, y) in de opgegeven richting. De lijn is altijd 1 pixel
breed (de minimale U8g2-lijnbreedte).

### JSON-voorbeeld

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

## 6. `wifi_icon`-element

Geeft een WiFi-signaalsterkeglyph weer waarvan het aantal balken automatisch wordt
geselecteerd op basis van de huidige RSSI-waarde. Het element wordt voornamelijk
gebruikt door het systeemelement `sys_wifi`, maar kan ook handmatig worden geplaatst.

### Eigenschappen

| Eigenschap | Type | Standaard | Beschrijving |
|---|---|---|---|
| `width` | integer | `14` | Breedte van het begrenzingskader van de glyph in pixels. |
| `height` | integer | `12` | Hoogte van het begrenzingskader van de glyph in pixels. |

### RSSI-drempelwaarden

| RSSI | Glyph |
|---|---|
| > −50 dBm | 4 balken (sterk) |
| > −65 dBm | 3 balken (gemiddeld) |
| > −80 dBm | 2 balken (zwak) |
| ≤ −80 dBm | 1 balk (slecht / verbroken) |

De glyph wordt door het weergave-engine van de firmware getekend op basis van de live
RSSI op het moment van renderen; het element zelf slaat geen RSSI-waarde op.

### JSON-voorbeeld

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

## 7. Systeemelementen

Systeemelementen worden automatisch aangemaakt bij de eerste opstart door
`ConfigManager::createDefaults()` en opnieuw gewaarborgd bij elke volgende opstart
door `ensureSystemElements()`. Hun standaardposities en -eigenschappen:

| Naam | Type | x | y | Lettertype | Standaardwaarde | Opmerkingen |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Bijgewerkt naar apparaat-IP bij WiFi-verbinding |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Bijgewerkt met live RSSI-waarde |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Verstreken tijd sinds de laatste herstart |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Datum/tijd via NTP; opmaak `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Rechtsboven; 14×12 px; automatische RSSI-glyph |

Voor volledige gedragsdetails, zie [Web UI — Systeemelementen](webui.md#7-systeemelementen).

U kunt elk systeemelement herpositioneren of verbergen via `PUT /api/elements/<name>`
zonder de automatische waarde-updates te beïnvloeden. Om `sys_ip` bijvoorbeeld naar
de onderkant van het scherm te verplaatsen:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
