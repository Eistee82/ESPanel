# Guía de la interfaz web

[← Volver al manual en español](README.md)

## Tabla de contenidos

1. [Apertura de la interfaz web](#1-apertura-de-la-interfaz-web)
2. [Diseño de la pantalla principal](#2-diseño-de-la-pantalla-principal)
3. [Lista de elementos](#3-lista-de-elementos)
4. [Lienzo de vista previa en tiempo real](#4-lienzo-de-vista-previa-en-tiempo-real)
5. [Añadir un elemento](#5-añadir-un-elemento)
6. [Editar un elemento](#6-editar-un-elemento)
7. [Resumen de tipos de elementos](#7-resumen-de-tipos-de-elementos)
8. [Elementos del sistema](#8-elementos-del-sistema)
9. [Guardar la configuración](#9-guardar-la-configuración)
10. [Importar y exportar](#10-importar-y-exportar)
11. [Actualizaciones en tiempo real mediante WebSocket](#11-actualizaciones-en-tiempo-real-mediante-websocket)

---

## 1. Apertura de la interfaz web

Una vez que el dispositivo se ha unido a su red WiFi, la pantalla OLED muestra su dirección IP
asignada, por ejemplo `192.168.1.42`. Abra cualquier navegador web moderno en cualquier dispositivo
de la misma red y vaya a:

```
http://192.168.1.42/
```

La interfaz web se carga desde PROGMEM (el propio firmware), por lo que siempre está sincronizada
con la versión del firmware instalado. No se requiere conexión a internet.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Diseño de la pantalla principal

La página está dividida en cuatro áreas:

- **Encabezado** — muestra la versión del firmware (obtenida de `GET /api/info`) y un
  indicador del estado de la conexión del enlace WebSocket con el dispositivo.
- **Lienzo de vista previa en tiempo real** — una réplica a escala 3× con precisión de píxeles de la pantalla OLED
  física, actualizada en tiempo real. Lo que ve en el lienzo es exactamente lo que el
  hardware está mostrando en ese momento.
- **Lista de elementos** — una tabla con todos los elementos de la pantalla. Las columnas muestran
  el nombre del elemento, el tipo, la posición (x, y) y el valor o estado actual. Haga clic
  en cualquier fila para seleccionar y editar ese elemento.
- **Botones de acción** — Add (crear un nuevo elemento), Save (guardar la configuración actual
  en la memoria flash), Export (descargar JSON), Import (cargar JSON) y Delete (eliminar
  el elemento seleccionado).

---

## 3. Lista de elementos

Cada fila de la lista de elementos representa un `DisplayElement`:

| Columna | Descripción |
|---|---|
| Name | Cadena de identificador único (p. ej. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line` o `wifi_icon` |
| Position | Coordenadas x e y en píxeles de la pantalla (origen en la esquina superior izquierda) |
| Value / Status | Valor de texto actual para elementos de texto; nivel de relleno para barras |

Los **elementos del sistema** (nombres con prefijo `sys_`) se muestran con un icono de candado.
No pueden eliminarse de forma permanente — si se eliminan mediante la API, se
recrean automáticamente en el siguiente reinicio mediante `ensureSystemElements()`. Todos
los demás elementos son propiedad del usuario y pueden añadirse, editarse o eliminarse libremente.

---

## 4. Lienzo de vista previa en tiempo real

El lienzo de vista previa en tiempo real renderiza el contenido de la pantalla OLED en el navegador a escala 3×
(de modo que una pantalla de 128×64 aparece como un lienzo de 384×192 px). El firmware envía
actualizaciones del framebuffer al navegador a través de la conexión WebSocket en `/ws`
cada vez que cambia el contenido de la pantalla.

Como el proceso de renderizado es idéntico al del hardware, la vista previa es
de precisión de píxeles — incluidas las métricas de fuente, el nivel de relleno de las barras y la superposición de elementos.
No existe un renderizado simulado independiente del dispositivo; la vista previa está impulsada
por datos en tiempo real del hardware.

Si la conexión WebSocket se interrumpe (reinicio del dispositivo, interrupción de red), el
lienzo muestra una superposición de "desconectado" y se reconecta automáticamente.

---

## 5. Añadir un elemento

1. Haga clic en el botón **Add** de la barra de acciones.
2. Se abre un cuadro de diálogo.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Rellene los campos obligatorios:
   - **Name** — una cadena de identificador único. Las letras, dígitos, guiones y
     guiones bajos son opciones seguras. El nombre se usa como segmento de ruta URL en
     las llamadas REST (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — seleccione uno de `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — esquina superior izquierda del elemento en píxeles de la pantalla. (0, 0) es
     la esquina superior izquierda de la pantalla.
   - **Campos específicos del tipo** — aparecen tras seleccionar el tipo (p. ej., tamaño de fuente,
     anchura/altura, dirección).
4. Haga clic en **Create**. El elemento se envía a `POST /api/elements`, aparece en
   la lista de elementos de inmediato y es visible en el lienzo de vista previa en tiempo real.

El elemento también se guarda en LittleFS automáticamente cuando se crea a través del
cuadro de diálogo (el firmware llama a `config.save()` en `POST /api/elements`).

---

## 6. Editar un elemento

**Mediante el panel de propiedades:**

1. Haga clic en una fila de elemento en la lista de elementos para seleccionarlo.
2. El panel de propiedades se abre a la derecha (o en un modal en pantallas estrechas).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Cambie cualquier valor de propiedad. Cada cambio se envía a
   `PUT /api/elements/<name>` de inmediato y se refleja en el lienzo de vista previa en tiempo real
   sin recargar la página.

**Mediante arrastrar y soltar en el lienzo:**

1. Haga clic en un elemento en el lienzo de vista previa para seleccionarlo.
2. Arrástrelo a una nueva posición. Los valores de x/y en el panel de propiedades se actualizan mientras
   arrastra, y la pantalla OLED del hardware se actualiza en tiempo real.
3. Suelte para confirmar la nueva posición. El firmware persiste el cambio en
   LittleFS automáticamente.

---

## 7. Resumen de tipos de elementos

| Tipo | Propósito |
|---|---|
| `text` | Renderiza una cadena usando una de las cinco fuentes de mapa de bits integradas |
| `bar` | Barra de progreso o nivel horizontal o vertical |
| `rect` | Rectángulo relleno o con contorno, opcionalmente con esquinas redondeadas |
| `line` | Línea horizontal o vertical de longitud fija |
| `wifi_icon` | Glifo de señal WiFi de escala automática impulsado por el RSSI en tiempo real |

Consulte la [Referencia de elementos](elements.md) para obtener la lista completa de propiedades de cada tipo.

---

## 8. Elementos del sistema

Los elementos del sistema se crean automáticamente en el primer arranque y se recrean si
faltan. Sus nombres están reservados; no los reutilice para elementos de usuario.

| Nombre | Tipo | Posición predeterminada | Descripción |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Dirección IP actual del dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Intensidad de la señal WiFi, p. ej. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tiempo transcurrido desde el último reinicio, p. ej. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Fecha y hora actuales desde NTP, formateadas con strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icono de intensidad de señal WiFi (glifo de 4 barras) |

El elemento `sys_datetime` usa la propiedad `format` (predeterminado: `"%H:%M %d.%m."`)
para controlar cómo se renderizan la fecha y la hora. Puede cambiar el formato en el
panel de propiedades usando cualquier directiva de strftime, por ejemplo:

- `"%H:%M"` — solo horas y minutos
- `"%d.%m.%Y"` — día/mes/año
- `"%a %H:%M"` — día de la semana abreviado + hora

---

## 9. Guardar la configuración

Las ediciones realizadas a través del **panel de propiedades** y el **arrastrar y soltar** se envían al
firmware de inmediato mediante REST y surten efecto en la pantalla OLED del hardware sin
ninguna acción de guardado. Sin embargo, el firmware también las persiste en LittleFS automáticamente
en cada llamada `PUT`.

Las ediciones enviadas directamente mediante **WebSocket** (p. ej., desde un script externo) actualizan
los valores de los elementos en memoria y la pantalla en tiempo real, pero **no** se
guardan automáticamente en la memoria flash. Llame a `POST /api/save` (o haga clic en el botón **Save**
de la interfaz web) después de una serie de actualizaciones de valores por WebSocket si desea
que sobrevivan a un reinicio.

El botón Save de la interfaz web llama a `POST /api/save` y muestra una confirmación
una vez que el firmware responde.

---

## 10. Importar y exportar

### Exportar

Haga clic en **Export** para descargar la lista de elementos actual como archivo JSON. El archivo
contiene el estado serializado completo de cada elemento (incluidos los elementos del sistema).
Ejemplo:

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

### Importar

Haga clic en **Import** y seleccione un archivo JSON exportado previamente. La operación de importación
llama a `POST /api/import`, que:

1. Elimina todos los elementos actuales de la memoria.
2. Carga los elementos del JSON cargado.
3. Llama a `ensureSystemElements()` para volver a añadir los elementos del sistema que falten.
4. Guarda el resultado en LittleFS.

**Precaución:** La importación reemplaza todos los elementos actuales. Exporte primero si desea una
copia de seguridad. Los elementos del sistema siempre se recrean aunque no estén en el archivo de importación,
por lo que la pantalla sigue siendo funcional.

---

## 11. Actualizaciones en tiempo real mediante WebSocket

La interfaz web mantiene una conexión WebSocket persistente a `ws://<ip>/ws`. Este
mismo endpoint está disponible para aplicaciones externas para envíos de valores de alta frecuencia
sin la sobrecarga de HTTP.

El navegador usa el WebSocket para:

- Recibir actualizaciones de pantalla en tiempo real (datos de píxeles enviados desde el dispositivo).
- Mostrar un indicador del estado de la conexión en el encabezado (punto verde = conectado,
  punto rojo = reconectando).
- Opcionalmente enviar actualizaciones de elementos desde el panel de propiedades cuando la latencia es importante.

El código externo puede conectarse al mismo WebSocket:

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

El firmware responde a cada mensaje entrante con `{"ok":true}` en caso de éxito o
`{"error":"<reason>"}` en caso de error. Consulte [Referencia de la API — WebSocket](api.md#12-websocket)
para el protocolo de mensajes completo.
