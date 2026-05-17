# Instalación

[← Volver al manual en español](README.md)

## Tabla de contenidos

1. [Descripción general del hardware](#1-descripción-general-del-hardware)
2. [Placas compatibles](#2-placas-compatibles)
3. [Requisitos de software](#3-requisitos-de-software)
4. [Clonación del repositorio](#4-clonación-del-repositorio)
5. [Compilación del firmware](#5-compilación-del-firmware)
6. [Flasheo del firmware](#6-flasheo-del-firmware)
7. [Flasheo del sistema de archivos](#7-flasheo-del-sistema-de-archivos-opcional)
8. [Primer arranque — Portal cautivo WiFi](#8-primer-arranque--portal-cautivo-wifi)
9. [Acceso a la interfaz web](#9-acceso-a-la-interfaz-web)
10. [Restablecimiento de las credenciales WiFi](#10-restablecimiento-de-las-credenciales-wifi)

---

## 1. Descripción general del hardware

ESP.IoT.Display funciona en una amplia gama de placas de desarrollo de la familia ESP32 equipadas
con una pantalla OLED o LCD monocromática. Todas las asignaciones de pines específicas de cada placa (SDA, SCL,
RST, Vext) se establecen mediante indicadores de compilación en `platformio.ini` — el código fuente del firmware
es independiente de la placa.

Las dos plataformas de referencia probadas con hardware son:

- **TTGO LoRa32 v1** (ESP32, SSD1306 128×64 integrado) — placa de referencia principal de desarrollo y
  producción.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, SSD1306 128×64 integrado) — segunda plataforma probada;
  el manejo del encendido RST y Vext para la pantalla OLED es gestionado por el firmware
  de forma automática.

Diagramas de pines del hardware:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Placas compatibles

Los 14 entornos de PlatformIO definidos en `platformio.ini`:

| Placa | Pantalla | Entorno PlatformIO | Notas |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Entorno predeterminado; placa de prueba principal |
| Placa de desarrollo ESP32 | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | esp32dev genérico, SDA=21 SCL=22 |
| Placa de desarrollo ESP32 | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Común en módulos OLED de 1,3" económicos |
| Placa de desarrollo ESP32 | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Pantalla compacta de 0,91" |
| Placa de desarrollo ESP32-S3 | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC habilitado; SDA=8 SCL=9 |
| Placa de desarrollo ESP32-C3 | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | Núcleo RISC-V; USB CDC habilitado; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Revisión ESP32 más antigua; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST gestionados por el firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | Radio LoRa presente; solo se usa la OLED |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; solo se usa la OLED |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | OLED integrada; SDA=5 SCL=4 |
| Wemos D1 Mini + módulo | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + shield OLED de Wemos |
| Placa de desarrollo ESP32 | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | Pantalla SPI; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> Se aceptan más placas — consulte [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Requisitos de software

| Herramienta | Versión | Necesaria para |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Compilación y flasheo |
| VSCode + extensión PlatformIO | cualquiera | Alternativa gráfica opcional a PIO Core |
| Python | 3.11+ | Scripts de prueba y scripts auxiliares en `scripts/` |
| MinGW / GCC (Windows) | cualquiera | Opcional — pruebas unitarias nativas (`pio test -e native`) |

PlatformIO Core puede instalarse de forma independiente (sin IDE requerido):

```bash
pip install platformio
```

O bien, instale la extensión **PlatformIO IDE** dentro de VSCode y use la terminal
integrada para todos los comandos `pio`.

---

## 4. Clonación del repositorio

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Todos los comandos posteriores asumen la raíz del proyecto como directorio de trabajo.

---

## 5. Compilación del firmware

Compile un entorno específico:

```bash
pio run -e ttgo-lora32
```

Reemplace `ttgo-lora32` con cualquier entorno de la tabla anterior. El resultado de la compilación
(`.pio/build/<env>/firmware.bin`) se crea automáticamente.

Para compilar todos los entornos a la vez:

```bash
pio run
```

El entorno predeterminado (`ttgo-lora32`) se compila cuando ejecuta `pio run` sin
el indicador `-e`.

---

## 6. Flasheo del firmware

```bash
pio run -e <env> -t upload
```

**Windows** — si PlatformIO no detecta el puerto COM automáticamente, especifíquelo
de forma explícita:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — use la ruta del dispositivo:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**Placas ESP32-S3** (p. ej. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) pueden necesitar
entrar en modo de descarga manualmente si el circuito de restablecimiento automático no está presente: mantenga
presionado el botón **BOOT**, pulse **RST** y luego suelte **BOOT**. La carga comienza
automáticamente una vez que el chip está en modo de descarga.

---

## 7. Flasheo del sistema de archivos (opcional)

La interfaz web **no** es un archivo separado en el dispositivo — está comprimida e
incorporada directamente en el firmware (PROGMEM) por `scripts/gen_html_content.py`
en el momento de la compilación. Un flasheo normal del firmware (`-t upload`) ya incluye
la interfaz web completa, y abrir `http://<ip>/` nunca devuelve un `404`.

La partición LittleFS se usa únicamente para almacenar la configuración de elementos
(`/config.json`). En ESP32 / ESP32-S3 / ESP32-C3 el firmware formatea esta partición
automáticamente en el primer arranque (`LittleFS.begin(true)`) — no se requiere ninguna
acción.

En las placas **ESP8266** LittleFS no se formatea automáticamente. Flashear una imagen del
sistema de archivos una vez garantiza que la configuración se pueda guardar desde el primer
arranque:

```bash
pio run -e <env> -t uploadfs
```

Esta es la única situación en la que se requiere `uploadfs`. El contenido del directorio
`data/` son fuentes de tiempo de compilación únicamente y el firmware no los lee en tiempo
de ejecución.

---

## 8. Primer arranque — Portal cautivo WiFi

En el primer encendido (o tras un restablecimiento de credenciales) el dispositivo no puede unirse a
ninguna red WiFi porque aún no se ha configurado ninguna. Entra en modo de punto de acceso
y ejecuta un portal cautivo:

1. El dispositivo abre un **punto de acceso WiFi abierto** llamado **`ESP32-Display`**.
2. Conéctese a él desde su teléfono, portátil o tableta — no se requiere contraseña.
3. La página del portal cautivo se abre automáticamente. Si no aparece en unos pocos
   segundos, abra un navegador y vaya a `http://192.168.4.1`.
4. Pulse **Configure WiFi**.
5. Seleccione su red doméstica o de oficina de la lista de redes detectadas, introduzca la contraseña y
   pulse **Save**.
6. El dispositivo se reinicia y se une a su red WiFi.
7. La pantalla OLED muestra la dirección IP asignada (p. ej. `192.168.1.42`).

---

## 9. Acceso a la interfaz web

Una vez que el dispositivo tiene una dirección IP (visible en la pantalla OLED), abra un navegador web en
cualquier dispositivo de la misma red y vaya a:

```
http://<ip-de-la-oled>/
```

Añada esta URL a favoritos — la IP suele ser estable si su router asigna direcciones
por MAC.

---

## 10. Restablecimiento de las credenciales WiFi

Si necesita mover el dispositivo a una red diferente o las credenciales almacenadas
son incorrectas, el método de restablecimiento más sencillo es **borrar la partición LittleFS** y
volver a flashear tanto el firmware como el sistema de archivos:

```bash
# Borrar la flash completamente (reemplaza todas las particiones)
pio run -e <env> -t erase

# Luego flashear el firmware + el sistema de archivos desde cero
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Tras el borrado, el dispositivo realiza de nuevo la configuración del portal cautivo en el primer arranque.

Un restablecimiento WiFi por botón (mantener presionado FLASH/BOOT durante 3 s al encender) está planificado para
una versión futura. Por ahora, el método de borrado y refasheo es el procedimiento admitido.
