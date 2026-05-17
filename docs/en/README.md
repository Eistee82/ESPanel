# ESP.IoT.Display — User Manual (English)

[← Back to repository README](../../README.md)

## Table of Contents

1. [Installation](installation.md) — supported boards, building, flashing, first boot
2. [Web UI Guide](webui.md) — full walkthrough of every screen and control
3. [API Reference](api.md) — REST + WebSocket protocol with examples
4. [Element Reference](elements.md) — every property of every element type
5. [Integration Guide](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Troubleshooting](faq.md)

## What is ESP.IoT.Display?

A configurable monochrome display controller for ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266 microcontrollers with an attached OLED or LCD. Configure what the display
shows entirely from a web browser — no need to re-flash firmware to change content.
Push live updates from any external system over a REST API or WebSocket.

Key features:

- Supported displays: SSD1306, SH1106, SH1107, SSD1309 (I2C) and PCD8544 / Nokia
  5110 (SPI)
- 14 ready-made PlatformIO build profiles covering popular development boards
- Element-based layout: text, bar graph, rectangle, line, and WiFi-signal icon
- Five auto-updating system elements (IP, RSSI, uptime, date/time, WiFi icon)
- Persistent configuration stored in LittleFS — survives reboots and power cycles
- First-boot WiFi setup via captive portal — no hardcoded credentials
- CORS-enabled REST API for integration with ioBroker, Home Assistant, Node-RED,
  Python scripts, and anything that can send HTTP requests
- WebSocket endpoint for low-latency, high-frequency value pushes
- Pixel-accurate live preview canvas in the web UI, updated in real time

## Available languages

🇬🇧 **English** (this document) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Quick start (30 seconds)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# ESP8266 boards only — formats LittleFS so the configuration persists:
# pio run -e ttgo-lora32 -t uploadfs
```

After the first flash, connect to the `ESP32-Display` WiFi access point and
follow the captive-portal setup to join your network. The device IP then appears
on the OLED; open `http://<ip>/` in a browser to start configuring your display.

See [Installation](installation.md) for the full setup guide including supported
boards and display wiring.
