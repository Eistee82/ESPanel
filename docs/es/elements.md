# Referencia de elementos

[← Volver al manual en español](README.md)

## Tabla de contenidos

1. [Propiedades comunes](#1-propiedades-comunes)
2. [Elemento text](#2-elemento-text)
3. [Elemento bar](#3-elemento-bar)
4. [Elemento rect](#4-elemento-rect)
5. [Elemento line](#5-elemento-line)
6. [Elemento wifi_icon](#6-elemento-wifi_icon)
7. [Elementos del sistema](#7-elementos-del-sistema)

---

## 1. Propiedades comunes

Estas propiedades están presentes en cada elemento independientemente del tipo:

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `name` | string | — (obligatorio) | Identificador único. Se usa como segmento URL en las llamadas REST. |
| `type` | string | — (obligatorio) | Uno de: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Borde izquierdo del elemento en píxeles de la pantalla. El origen (0, 0) es la esquina superior izquierda. |
| `y` | integer | `0` | Borde superior del elemento en píxeles de la pantalla. |
| `visible` | boolean | `true` | Cuando es `false`, el elemento ocupa su posición pero no se renderiza. |
| `isSystem` | boolean | `false` | Establecido a `true` para los elementos gestionados por el sistema (`sys_*`). Los elementos del sistema se recrean automáticamente al arrancar si faltan. |

Los nombres de los elementos distinguen mayúsculas de minúsculas y deben ser únicos en toda la lista
de elementos. Los nombres que comienzan con `sys_` están reservados para los elementos del sistema.

---

## 2. Elemento `text`

Renderiza una cadena UTF-8 en la pantalla usando una de las cinco fuentes de mapa de bits monocromáticas
integradas de U8g2.

### Propiedades

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `fontSize` | string | `"small"` | Identificador de tamaño de fuente. Consulte la tabla a continuación. |
| `value` | string | `""` | La cadena de texto a mostrar. |
| `format` | string | (ausente) | Plantilla de formato strftime. Usada por `sys_datetime` para renderizar la fecha/hora actual. No tiene efecto en elementos de texto de usuario (establezca `value` directamente). |
| `align` | string | `"left"` | Alineación del texto: `"left"`, `"center"` o `"right"`. La alineación es relativa a la posición x del elemento. |

### Tamaños de fuente

Cada `fontSize` selecciona una fuente de mapa de bits U8g2 fija incorporada en el firmware:

| `fontSize` | Fuente U8g2 | Tamaño de celda | Uso típico |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Líneas de estado densas, etiquetas |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Predeterminado; cabe en ~6 filas en una pantalla de 64 px |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Valores legibles |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Lecturas destacadas |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px de alto | Valor único grande (p. ej. temperatura) |

Las fuentes de `tiny` a `large` son de ancho fijo — el nombre codifica el tamaño de celda en
píxeles; `xlarge` usa la fuente de pantalla grande `logisoso32`.

### Ejemplo JSON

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

### Ejemplo de formato para sys_datetime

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

Renderiza una barra de progreso rectangular que se llena desde un extremo hacia el otro
en función de un valor flotante normalizado.

### Propiedades

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `width` | integer | `20` | Anchura total de la barra en píxeles. |
| `height` | integer | `8` | Altura total de la barra en píxeles. |
| `direction` | string | `"horizontal"` | Dirección de relleno: `"horizontal"` (de izquierda a derecha) o `"vertical"` (de abajo a arriba). |
| `value` | float | `0.0` | Nivel de relleno, limitado a `[0.0, 1.0]`. `0.0` = vacío, `1.0` = completamente lleno. |

El contorno de la barra siempre se dibuja; el relleno es proporcional a `value`.

### Ejemplo JSON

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

Renderiza un rectángulo relleno o con contorno, opcionalmente con esquinas redondeadas.

### Propiedades

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `width` | integer | `20` | Anchura del rectángulo en píxeles. |
| `height` | integer | `10` | Altura del rectángulo en píxeles. |
| `filled` | boolean | `false` | Cuando es `true`, el interior del rectángulo se rellena con píxeles blancos. Cuando es `false`, solo se dibuja el contorno. |
| `radius` | integer | `0` | Radio de las esquinas en píxeles. `0` = esquinas cuadradas. Los valores mayores que la mitad de la dimensión más corta son limitados por U8g2. |

### Ejemplo JSON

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

Renderiza una línea horizontal o vertical de longitud fija.

### Propiedades

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `length` | integer | `20` | Longitud de la línea en píxeles. |
| `direction` | string | `"horizontal"` | Orientación: `"horizontal"` (se extiende a la derecha desde x,y) o `"vertical"` (se extiende hacia abajo desde x,y). |

La línea se dibuja desde (x, y) en la dirección especificada. Siempre tiene 1 píxel de
ancho (el ancho mínimo de línea de U8g2).

### Ejemplo JSON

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

Renderiza un glifo de intensidad de señal WiFi cuyo número de barras se selecciona automáticamente
en función del valor RSSI actual. El elemento es usado principalmente por el elemento del sistema
`sys_wifi`, pero también puede colocarse manualmente.

### Propiedades

| Propiedad | Tipo | Predeterminado | Descripción |
|---|---|---|---|
| `width` | integer | `14` | Anchura del cuadro delimitador del glifo en píxeles. |
| `height` | integer | `12` | Altura del cuadro delimitador del glifo en píxeles. |

### Umbrales de RSSI

| RSSI | Glifo |
|---|---|
| > −50 dBm | 4 barras (señal fuerte) |
| > −65 dBm | 3 barras (señal media) |
| > −80 dBm | 2 barras (señal débil) |
| ≤ −80 dBm | 1 barra (señal deficiente / desconectado) |

El glifo es dibujado por el motor de pantalla del firmware usando el RSSI en tiempo real en el
momento del renderizado; el elemento en sí no almacena ningún valor RSSI.

### Ejemplo JSON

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

## 7. Elementos del sistema

Los elementos del sistema se crean automáticamente en el primer arranque por
`ConfigManager::createDefaults()` y se garantiza su presencia en cada arranque posterior por
`ensureSystemElements()`. Sus posiciones y propiedades predeterminadas:

| Nombre | Tipo | x | y | Fuente | Valor predeterminado | Notas |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Se actualiza a la IP del dispositivo al conectarse a WiFi |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Se actualiza con la lectura RSSI en tiempo real |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Tiempo transcurrido desde el último reinicio |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Fecha/hora mediante NTP; formato `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Arriba a la derecha; 14×12 px; glifo RSSI automático |

Para obtener detalles completos del comportamiento, consulte [Interfaz web — Elementos del sistema](webui.md#7-elementos-del-sistema).

Puede reposicionar u ocultar cualquier elemento del sistema mediante `PUT /api/elements/<name>`
sin afectar a sus actualizaciones de valor automáticas. Por ejemplo, para mover `sys_ip`
a la parte inferior de la pantalla:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
