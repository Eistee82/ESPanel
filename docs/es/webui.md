# Guía de la interfaz web

[← Volver al manual en español](README.md)

> La interfaz web en sí está en alemán. Esta guía proporciona la etiqueta alemana de
> cada control junto con su significado, de modo que la interfaz es utilizable
> independientemente del idioma que lea.

## Tabla de contenidos

1. [Abrir la interfaz web](#1-abrir-la-interfaz-web)
2. [Diseño de la pantalla](#2-diseño-de-la-pantalla)
3. [Lienzo de vista previa en tiempo real](#3-lienzo-de-vista-previa-en-tiempo-real)
4. [Añadir un elemento](#4-añadir-un-elemento)
5. [Seleccionar y editar un elemento](#5-seleccionar-y-editar-un-elemento)
6. [Tipos de elementos](#6-tipos-de-elementos)
7. [Elementos del sistema](#7-elementos-del-sistema)
8. [Diálogo de configuración](#8-diálogo-de-configuración)
9. [Guardar, exportar e importar](#9-guardar-exportar-e-importar)
10. [Comprobador de API integrado](#10-comprobador-de-api-integrado)
11. [Modo pantalla completa](#11-modo-pantalla-completa)

---

## 1. Abrir la interfaz web

Cuando el dispositivo se une a su red WiFi, la pantalla OLED muestra su dirección IP, por
ejemplo `192.168.1.42`. Abra un navegador en cualquier dispositivo de la misma red y
vaya a:

```
http://192.168.1.42/
```

La página está incorporada en el propio firmware (PROGMEM), por lo que siempre coincide con
la versión de firmware instalada y no necesita conexión a internet.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Diseño de la pantalla

La página tiene tres áreas:

- **Encabezado** — el título `ESP32 Display Controller` con la versión del firmware y el
  nombre de la placa junto a él (p. ej. `v1.0.0 / heltec-wifi-kit-32-v3`), seguido de
  cinco botones: **Vollbild** (pantalla completa), **Export** (exportar), **Import**
  (importar), **Einstellungen** (configuración) y **Speichern** (guardar).
- **Panel del lienzo** (centro) — la vista previa en tiempo real, los cinco botones de
  creación de elementos debajo de ella y el comprobador de API integrado debajo de esos.
- **Panel de elemento** (derecha, encabezado **Element**) — un menú desplegable para elegir
  un elemento y el formulario de propiedades del seleccionado.

---

## 3. Lienzo de vista previa en tiempo real

El lienzo refleja la pantalla OLED a escala 4× (una pantalla de 128×64 se muestra como
512×256 px). El navegador sondea `GET /api/display` aproximadamente dos veces por segundo y
redibuja el lienzo, por lo que la vista previa sigue al hardware con un retraso de
aproximadamente medio segundo. Los píxeles se dibujan en cian sobre negro — el mismo
contenido que muestra la pantalla OLED física.

Puede trabajar directamente sobre el lienzo:

- **Clic** en un elemento para seleccionarlo — un contorno rojo marca la selección.
- **Arrastrar** un elemento seleccionado para moverlo. Al soltar, la nueva posición se envía
  al dispositivo con `PUT /api/elements/<name>` y se guarda en la flash.
- **Clic en espacio vacío** para deseleccionar.

![Live preview canvas](../img/webui/04-canvas-preview.png)

---

## 4. Añadir un elemento

Cinco botones debajo del lienzo crean elementos, uno por tipo:

| Botón | Crea |
|---|---|
| **+ Text** | un elemento de texto |
| **+ Balken** | un elemento de barra |
| **+ Rechteck** | un elemento de rectángulo |
| **+ Linie** | un elemento de línea |
| **+ WiFi Icon** | un elemento de icono de señal WiFi |

Haga clic en un botón; el navegador solicita un nombre (`Name des Elements:`). Introduzca
un nombre único y confirme. El elemento se crea mediante `POST /api/elements` con
propiedades predeterminadas, se guarda en la flash, se coloca en la posición (10, 10) y se
selecciona inmediatamente para que pueda editarlo.

Los nombres de elementos deben ser únicos — reutilizar un nombre muestra un error. El
firmware admite como máximo 20 elementos en total, incluidos los 5 elementos del sistema.

---

## 5. Seleccionar y editar un elemento

Seleccione un elemento de una de estas dos formas:

- escójalo en el menú desplegable **Element** en la parte superior del panel derecho, o
- haga clic en él sobre el lienzo.

A continuación aparece el formulario de propiedades:

- **Name**, **Typ** (tipo) — de solo lectura.
- **X**, **Y** — posición en píxeles de la pantalla; (0, 0) es la esquina superior izquierda.
- **Sichtbar** (visible) — desmarque para ocultar el elemento sin eliminarlo.
- **Campos específicos del tipo** — véase la [sección 6](#6-tipos-de-elementos).
- **Loeschen** (eliminar) — elimina el elemento tras una confirmación.

Cada cambio se envía inmediatamente como `PUT /api/elements/<name>` y se persiste en la
flash; el lienzo lo refleja en el siguiente sondeo. No hay un paso "aplicar" separado.

![Element property form](../img/webui/02-element-editor.png)

---

## 6. Tipos de elementos

El formulario de propiedades muestra campos diferentes según el tipo de elemento:

| Tipo | Campos en el formulario de propiedades (etiqueta alemana — significado) |
|---|---|
| `text` | **Schriftgroesse** (tamaño de fuente: tiny / small / medium / large / xlarge), **Ausrichtung** (alineación: Links / Mitte / Rechts), **Wert** (el valor de texto), **Datumsformat** (formato strftime — se muestra para `sys_datetime`) |
| `bar` | **Breite** (anchura), **Hoehe** (altura), **Richtung** (dirección: horizontal / vertical), **Wert (0-1)** (nivel de relleno) |
| `rect` | **Breite** (anchura), **Hoehe** (altura), **Gefuellt** (relleno), **Eckenradius** (radio de esquinas) |
| `line` | **Laenge** (longitud), **Richtung** (dirección) |
| `wifi_icon` | **Breite** (anchura), **Hoehe** (altura) |

Consulte la [Referencia de elementos](elements.md) para cada propiedad, su valor
predeterminado y sus valores permitidos.

---

## 7. Elementos del sistema

Los elementos del sistema se crean automáticamente en el primer arranque y se recrean si
faltan. Sus nombres están reservados; no los reutilice para elementos de usuario.

| Nombre | Tipo | Posición predeterminada | Descripción |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Dirección IP actual del dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Intensidad de la señal WiFi, p. ej. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tiempo transcurrido desde el último reinicio, p. ej. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Fecha y hora actuales desde NTP, formateadas con strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icono de intensidad de señal WiFi |

El elemento `sys_datetime` usa la propiedad `format` (predeterminado: `"%H:%M %d.%m."`)
para controlar cómo se renderizan la fecha y la hora. Puede cambiar el formato en el
formulario de propiedades (campo **Datumsformat**) usando cualquier directiva de strftime,
por ejemplo:

- `"%H:%M"` — solo horas y minutos
- `"%d.%m.%Y"` — día/mes/año
- `"%a %H:%M"` — día de la semana abreviado + hora

Los elementos del sistema aparecen en el menú desplegable **Element** con el sufijo
`(System)`. Pueden reposicionarse u ocultarse, pero si se eliminan se recrean en sus
posiciones predeterminadas en el siguiente reinicio.

---

## 8. Diálogo de configuración

El botón **Einstellungen** abre un pequeño diálogo que muestra:

- el **servidor NTP** usado para la sincronización de hora (`pool.ntp.org`, fijo en el
  firmware), y
- una nota sobre el cambio de las credenciales WiFi.

Ciérrelo con **Schliessen**. Para restablecer realmente las credenciales WiFi almacenadas,
siga [Instalación → Restablecimiento de las credenciales WiFi](installation.md#10-restablecimiento-de-las-credenciales-wifi).

---

## 9. Guardar, exportar e importar

- **Speichern** (guardar) — llama a `POST /api/save`; el botón muestra brevemente
  `Gespeichert!`. Las ediciones realizadas a través del formulario de propiedades y arrastrando
  sobre el lienzo ya se guardan automáticamente — cada `PUT` persiste en la flash. Un
  guardado explícito es principalmente útil después de actualizaciones de valor enviadas desde
  fuera (`POST /api/value/<name>` o el endpoint WebSocket), que no se guardan
  automáticamente.
- **Export** (exportar) — descarga la lista completa de elementos como archivo JSON
  (`esp32_display_config.json`).
- **Import** (importar) — elija un archivo JSON exportado anteriormente. Tras una
  confirmación, reemplaza todos los elementos mediante `POST /api/import`; los elementos del
  sistema que falten se recrean automáticamente.

---

## 10. Comprobador de API integrado

Debajo del lienzo, la página lista los endpoints REST del dispositivo con controles
"pruébalo" en tiempo real — puede enviar una solicitud y ver la respuesta sin ninguna
herramienta externa. La sección general (**Allgemeine API Endpoints**) cubre
`GET /api/elements`, `POST /api/elements` y `POST /api/save`. Cuando hay un elemento
seleccionado, una sección específica del elemento añade `POST /api/value/<name>`,
`PUT /api/elements/<name>` y `DELETE /api/elements/<name>` para ese elemento.

Un cuadro **ioBroker Blockly Tipp** muestra el HTTP POST exacto necesario para
alimentar un valor desde ioBroker.

![Built-in API tester](../img/webui/03-api-tester.png)

Para el protocolo completo consulte la [Referencia de la API](api.md); para configuraciones
listas de automatización del hogar consulte la [Guía de integración](integration.md).

---

## 11. Modo pantalla completa

El botón **Vollbild** oculta el encabezado, los botones de creación y el panel de
propiedades, y escala el lienzo para llenar la ventana — útil cuando el propio navegador
actúa como pantalla. Un botón **Zurueck** (volver) en la esquina sale del modo pantalla
completa. Añadir `?fullscreen` a la URL (`http://192.168.1.42/?fullscreen`) abre la
página directamente en modo pantalla completa.
