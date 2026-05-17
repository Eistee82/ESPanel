# Riferimento Elementi

[← Torna al manuale italiano](README.md)

## Indice

1. [Proprietà comuni](#1-proprietà-comuni)
2. [Elemento text](#2-elemento-text)
3. [Elemento bar](#3-elemento-bar)
4. [Elemento rect](#4-elemento-rect)
5. [Elemento line](#5-elemento-line)
6. [Elemento wifi_icon](#6-elemento-wifi_icon)
7. [Elementi di sistema](#7-elementi-di-sistema)

---

## 1. Proprietà comuni

Queste proprietà sono presenti su ogni elemento indipendentemente dal tipo:

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `name` | string | — (obbligatorio) | Identificatore univoco. Utilizzato come segmento URL nelle chiamate REST. |
| `type` | string | — (obbligatorio) | Uno tra: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Bordo sinistro dell'elemento in pixel del display. L'origine (0, 0) è l'angolo in alto a sinistra. |
| `y` | integer | `0` | Bordo superiore dell'elemento in pixel del display. |
| `visible` | boolean | `true` | Quando è `false` l'elemento occupa la sua posizione ma non viene visualizzato. |
| `isSystem` | boolean | `false` | Impostato su `true` per gli elementi gestiti dal sistema (`sys_*`). Gli elementi di sistema vengono ricreati automaticamente all'avvio se mancanti. |

I nomi degli elementi sono sensibili alle maiuscole/minuscole e devono essere
univoci nell'intero elenco degli elementi. I nomi che iniziano con `sys_` sono
riservati agli elementi di sistema.

---

## 2. Elemento `text`

Visualizza una stringa UTF-8 sul display utilizzando uno dei cinque font bitmap
monocromatici integrati di U8g2.

### Proprietà

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `fontSize` | string | `"small"` | Identificatore della dimensione del font. Vedere la tabella di seguito. |
| `value` | string | `""` | La stringa di testo da visualizzare. |
| `format` | string | (assente) | Template di formato strftime. Utilizzato da `sys_datetime` per visualizzare la data/ora corrente. Non ha effetto sugli elementi di testo utente (impostare direttamente `value`). |
| `align` | string | `"left"` | Allineamento del testo: `"left"`, `"center"`, o `"right"`. L'allineamento è relativo alla posizione x dell'elemento. |

### Dimensioni dei font

Ogni `fontSize` seleziona un font bitmap U8g2 fisso integrato nel firmware:

| `fontSize` | Font U8g2 | Dimensione cella | Uso tipico |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Righe di stato dense, etichette |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Predefinito; si adattano ~6 righe su un display a 64 px |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Valori leggibili |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Letture in evidenza |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px di altezza | Singolo valore grande (ad es. temperatura) |

I font da `tiny` a `large` sono a larghezza fissa — il nome codifica la
dimensione della cella in pixel; `xlarge` utilizza il font display di grandi
dimensioni `logisoso32`.

### Esempio JSON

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

### Esempio di formato sys_datetime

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

## 3. Elemento `bar`

Visualizza una barra di avanzamento rettangolare che si riempie da un'estremità
verso l'altra in base a un valore float normalizzato.

### Proprietà

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `width` | integer | `20` | Larghezza totale della barra in pixel. |
| `height` | integer | `8` | Altezza totale della barra in pixel. |
| `direction` | string | `"horizontal"` | Direzione di riempimento: `"horizontal"` (da sinistra a destra) o `"vertical"` (dal basso verso l'alto). |
| `value` | float | `0.0` | Livello di riempimento, limitato a `[0.0, 1.0]`. `0.0` = vuoto, `1.0` = completamente pieno. |

Il contorno della barra viene sempre disegnato; il riempimento è proporzionale
a `value`.

### Esempio JSON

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

## 4. Elemento `rect`

Visualizza un rettangolo pieno o con contorno, opzionalmente con angoli
arrotondati.

### Proprietà

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `width` | integer | `20` | Larghezza del rettangolo in pixel. |
| `height` | integer | `10` | Altezza del rettangolo in pixel. |
| `filled` | boolean | `false` | Quando è `true`, l'interno del rettangolo viene riempito con pixel bianchi. Quando è `false`, viene disegnato solo il contorno. |
| `radius` | integer | `0` | Raggio degli angoli in pixel. `0` = angoli quadrati. I valori superiori alla metà della dimensione più corta vengono limitati da U8g2. |

### Esempio JSON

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

## 5. Elemento `line`

Visualizza una linea orizzontale o verticale di lunghezza fissa.

### Proprietà

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `length` | integer | `20` | Lunghezza della linea in pixel. |
| `direction` | string | `"horizontal"` | Orientamento: `"horizontal"` (si estende a destra da x,y) o `"vertical"` (si estende verso il basso da x,y). |

La linea viene disegnata da (x, y) nella direzione specificata. È sempre larga
1 pixel (la larghezza minima della linea U8g2).

### Esempio JSON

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

## 6. Elemento `wifi_icon`

Visualizza un simbolo della potenza del segnale WiFi il cui numero di barre
viene selezionato automaticamente in base al valore RSSI corrente. L'elemento
è utilizzato principalmente dall'elemento di sistema `sys_wifi` ma può anche
essere posizionato manualmente.

### Proprietà

| Proprietà | Tipo | Predefinito | Descrizione |
|---|---|---|---|
| `width` | integer | `14` | Larghezza del riquadro di delimitazione del simbolo in pixel. |
| `height` | integer | `12` | Altezza del riquadro di delimitazione del simbolo in pixel. |

### Soglie RSSI

| RSSI | Simbolo |
|---|---|
| > −50 dBm | 4 barre (forte) |
| > −65 dBm | 3 barre (medio) |
| > −80 dBm | 2 barre (debole) |
| ≤ −80 dBm | 1 barra (scarso / disconnesso) |

Il simbolo viene disegnato dal motore di visualizzazione del firmware
utilizzando l'RSSI in tempo reale al momento del rendering; l'elemento stesso
non memorizza alcun valore RSSI.

### Esempio JSON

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

## 7. Elementi di sistema

Gli elementi di sistema vengono creati automaticamente al primo avvio da
`ConfigManager::createDefaults()` e ri-assicurati ad ogni avvio successivo da
`ensureSystemElements()`. Le loro posizioni e proprietà predefinite:

| Name | Type | x | y | Font | Valore predefinito | Note |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Aggiornato all'IP del dispositivo alla connessione WiFi |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Aggiornato con la lettura RSSI in tempo reale |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Tempo trascorso dall'ultimo avvio |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Data/ora tramite NTP; formato `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | In alto a destra; 14×12 px; simbolo RSSI automatico |

Per i dettagli completi sul comportamento, vedere
[Interfaccia Web — Elementi di sistema](webui.md#7-elementi-di-sistema).

È possibile riposizionare o nascondere qualsiasi elemento di sistema tramite
`PUT /api/elements/<name>` senza influire sui suoi aggiornamenti automatici
del valore. Ad esempio, per spostare `sys_ip` in fondo allo schermo:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
