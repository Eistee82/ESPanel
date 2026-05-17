# Preguntas frecuentes / Solución de problemas

[← Volver al manual en español](README.md)

---

## La interfaz web no carga / la página está en blanco

La interfaz web está incorporada directamente en el firmware (PROGMEM), por lo que un flasheo
del firmware exitoso siempre la incluye — `http://<ip>/` nunca devuelve un `404`.

Si la página no carga en absoluto:

1. Confirme que el dispositivo está en su red — su IP se muestra en la pantalla OLED. Haga ping.
2. Asegúrese de usar `http://` y no `https://` — el firmware sirve solo HTTP sin cifrar.
3. Algunos navegadores almacenan en caché una página antigua. Recargue con una omisión de caché (Ctrl+F5).

Si la página carga pero el lienzo de vista previa permanece negro, es posible que el subsistema
de pantalla del firmware no se haya inicializado — apague y encienda el dispositivo.

---

## La pantalla permanece en blanco después del flasheo

Posibles causas:

1. **Entorno de PlatformIO incorrecto** — compruebe que el entorno que compiló coincide con su
   hardware. Cada entorno establece el controlador de la pantalla y los números de pines mediante indicadores de compilación.
   Consulte la [tabla de placas compatibles](installation.md#2-placas-compatibles).

2. **Desajuste de pines en una placa genérica** — si está usando un ESP32 básico con una
   pantalla OLED externa, verifique que su cableado SDA y SCL coincide con los valores `PIN_SDA` /
   `PIN_SCL` en `platformio.ini` para el entorno elegido.

3. **Placas Heltec (V2 / V3)** — la pantalla OLED de Heltec requiere un pulso de reinicio de hardware
   y habilitación de alimentación Vext antes de responder. Ambos son gestionados
   automáticamente por el firmware para todos los entornos `heltec-*` — no se requiere ninguna acción
   del usuario. Si está usando un entorno personalizado para una placa Heltec, asegúrese de que
   `BOARD_HELTEC_WIFI_KIT_32_V2` o `BOARD_HELTEC_WIFI_KIT_32_V3` esté
   definido en sus indicadores de compilación para que el firmware aplique la secuencia de inicio correcta.

---

## El WiFi nunca se conecta / el portal cautivo no aparece

1. Conéctese al punto de acceso WiFi abierto `ESP32-Display` desde un teléfono o portátil.
2. Si el portal cautivo no aparece automáticamente, abra un navegador y vaya a
   `http://192.168.4.1`.
3. Seleccione **Configure WiFi**, elija su red, introduzca la contraseña y guarde.

Si el portal ya fue cerrado con credenciales incorrectas, el dispositivo
seguirá intentando conectarse y no volverá a abrir el portal por sí solo. Para
restablecer las credenciales almacenadas, borre la flash y vuelva a flashear:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Un restablecimiento por botón (mantener presionado BOOT/FLASH durante 3 s al encender) está planificado para una
versión futura del firmware.

---

## Un elemento que creé desaparece después de que el dispositivo se reinicia

Los cambios enviados mediante **WebSocket** o **`POST /api/value/<name>`** actualizan la
pantalla en tiempo real, pero no se guardan automáticamente en la memoria flash. Llame a
`POST /api/save` (o haga clic en el botón **Save** de la interfaz web) para persistir el
estado actual:

```bash
curl -X POST http://192.168.1.42/api/save
```

Los cambios realizados mediante `POST /api/elements`, `PUT /api/elements/<name>` y
`DELETE /api/elements/<name>` se guardan en LittleFS automáticamente — no se necesita
ninguna llamada de guardado explícita para esas operaciones.

---

## ¿Cuántos elementos puedo añadir?

El firmware impone un límite de **20 elementos** (`MAX_ELEMENTS` definido en
`include/config_manager.h`). Esto incluye los elementos del sistema (de los cuales hay
5 de forma predeterminada). Por lo tanto, puede añadir hasta **15 elementos definidos por el usuario** junto a los
elementos del sistema predeterminados.

Si `POST /api/elements` devuelve **507 Insufficient Storage**, se ha alcanzado el límite.
Elimine un elemento existente antes de añadir uno nuevo.

---

## ¿Puedo usar una pantalla de 128×32, 64×48 o conectada por SPI?

Sí. Seleccione el entorno de PlatformIO apropiado para su pantalla:

| Pantalla | Entorno |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Consulte la [tabla completa de placas compatibles](installation.md#2-placas-compatibles) para
ver los 14 entornos y sus asignaciones de pines.

---

## ¿Puedo usar una pantalla TFT de color o E-Paper?

No en este momento. El firmware usa el framebuffer monocromático de 1 bpp de U8g2; las pantallas de color
requieren un formato de píxel y un modelo de espacio de color fundamentalmente diferente.
El soporte para E-Paper tampoco está implementado actualmente debido a los diferentes requisitos
del ciclo de refresco.

El soporte para tecnologías de pantalla adicionales está planificado como trabajo futuro. Se aceptan PRs —
consulte [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## ¿Qué idioma es la documentación maestra / autorizada?

**English** (`docs/en/`) es la versión maestra. Todas las demás versiones en otros idiomas en
`docs/<lang>/` están traducidas del inglés y se mantienen sincronizadas en la medida de lo posible.
Si encuentra una discrepancia entre una traducción y la versión en inglés, la versión
en inglés es la correcta.

Se aceptan contribuciones para traducir o actualizar la documentación en otros idiomas
como solicitudes de extracción.

---

## ¿Cómo encuentro la dirección IP del dispositivo después del primer arranque?

Una vez completada la configuración del portal cautivo, el dispositivo se reinicia, se conecta a su
red WiFi y muestra su dirección IP asignada en la pantalla OLED (renderizada por el
elemento del sistema `sys_ip` en la parte superior izquierda de la pantalla, p. ej. `192.168.1.42`).

Abra `http://<esa-ip>/` en un navegador de la misma red para acceder a la interfaz web.

Si la pantalla OLED está dañada o no renderiza, puede encontrar la IP del dispositivo en la
tabla de clientes DHCP de su router — busque un dispositivo llamado `ESP32-Display` o con
el prefijo MAC de Espressif Systems.

---

## La conexión WebSocket se sigue interrumpiendo

El manejador WebSocket del firmware llama a `ws.cleanupClients()` en cada iteración del bucle
principal para liberar las conexiones obsoletas. Si está enviando actualizaciones muy
rápidamente desde un script externo (p. ej. a más de ~10 Hz), pruebe a:

- Agrupar varias actualizaciones de propiedades en un único mensaje JSON en lugar de
  enviar mensajes separados para cada propiedad.
- Añadir un breve retraso entre mensajes (al menos 50–100 ms por mensaje desde un
  único cliente).
- Usar la API REST (`POST /api/value/<name>`) en lugar de WebSocket para
  actualizaciones poco frecuentes — añade un poco más de sobrecarga por llamada, pero es más
  tolerante al tráfico en ráfagas.

---

## ¿Dónde puedo reportar un error o solicitar una función?

Abra una incidencia en el repositorio de GitHub:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Para problemas de seguridad, lea [SECURITY.md](../../SECURITY.md) antes de publicar
de forma pública.
