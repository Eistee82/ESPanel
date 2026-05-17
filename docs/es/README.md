# ESP.IoT.Display — Manual de usuario (Español)

[← Volver al README del repositorio](../../README.md)

## Tabla de contenidos

1. [Instalación](installation.md) — placas compatibles, compilación, flasheo, primer arranque
2. [Guía de la interfaz web](webui.md) — descripción completa de todas las pantallas y controles
3. [Referencia de la API](api.md) — protocolo REST + WebSocket con ejemplos
4. [Referencia de elementos](elements.md) — todas las propiedades de cada tipo de elemento
5. [Guía de integración](integration.md) — ioBroker, Home Assistant, Node-RED
6. [Preguntas frecuentes / Solución de problemas](faq.md)

## ¿Qué es ESP.IoT.Display?

Un controlador de pantalla monocromática configurable para microcontroladores ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266 con una pantalla OLED o LCD conectada. Configure lo que muestra la pantalla
completamente desde un navegador web — sin necesidad de volver a flashear el firmware para cambiar el contenido.
Envíe actualizaciones en tiempo real desde cualquier sistema externo a través de una API REST o WebSocket.

Características principales:

- Pantallas compatibles: SSD1306, SH1106, SH1107, SSD1309 (I2C) y PCD8544 / Nokia
  5110 (SPI)
- 14 perfiles de compilación de PlatformIO listos para usar, que cubren las placas de desarrollo más populares
- Diseño basado en elementos: texto, gráfico de barras, rectángulo, línea e icono de señal WiFi
- Cinco elementos del sistema con actualización automática (IP, RSSI, tiempo activo, fecha/hora, icono WiFi)
- Configuración persistente almacenada en LittleFS — sobrevive a reinicios y ciclos de alimentación
- Configuración WiFi en el primer arranque mediante portal cautivo — sin credenciales codificadas
- API REST con CORS habilitado para integración con ioBroker, Home Assistant, Node-RED,
  scripts de Python y cualquier sistema que pueda enviar solicitudes HTTP
- Endpoint de WebSocket para envíos de valores de baja latencia y alta frecuencia
- Lienzo de vista previa en tiempo real con precisión de píxeles en la interfaz web, actualizado en tiempo real

## Idiomas disponibles

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
🇪🇸 **Español** (este documento) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Inicio rápido (30 segundos)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# Solo placas ESP8266 — formatea LittleFS para que la configuración persista:
# pio run -e ttgo-lora32 -t uploadfs
```

Tras el primer flasheo, conéctese al punto de acceso WiFi `ESP32-Display` y
siga la configuración del portal cautivo para unirse a su red. La dirección IP del dispositivo
aparecerá en la pantalla OLED; abra `http://<ip>/` en un navegador para comenzar a configurar su pantalla.

Consulte [Instalación](installation.md) para obtener la guía de configuración completa, incluidas las placas
compatibles y el cableado de la pantalla.
