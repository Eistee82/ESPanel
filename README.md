<p align="center">
  <img src="docs/img/banner.png" alt="ESP.IoT.Display" width="700">
</p>

# ESP.IoT.Display

[![CI](https://github.com/Eistee82/ESP.IoT.Display/actions/workflows/ci.yml/badge.svg)](https://github.com/Eistee82/ESP.IoT.Display/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Latest Release](https://img.shields.io/github/v/release/Eistee82/ESP.IoT.Display)](https://github.com/Eistee82/ESP.IoT.Display/releases)

A configurable monochrome OLED/LCD display controller for ESP32, ESP32-S3,
ESP32-C3 and ESP8266 microcontrollers — define text, bars, rectangles, lines
and icons in your browser. Push live values via REST or WebSocket. Persists
configuration across reboots in LittleFS. No firmware re-flash needed for
content changes.

## Features
- Configurable layout via Web UI with live preview that mirrors the hardware OLED in real time
- Element types: text, bar, rect, line, wifi_icon — plus auto-managed system elements (IP, RSSI, uptime, time, WiFi indicator)
- REST API and WebSocket for external integration (ioBroker, Home Assistant, Node-RED, ...)
- Persistent configuration in LittleFS — survives reboots
- WiFiManager-based first-time setup — no hard-coded credentials
- NTP time sync with configurable strftime format strings
- 14 ready-to-build PlatformIO profiles for popular boards (TTGO LoRa32, Heltec WiFi Kit / WiFi LoRa V2/V3, Wemos LOLIN32, Wemos D1 Mini + OLED Shield, ESP32 + Nokia 5110, ...)

## Hardware

| Board                       | Display              | Env name |
|-----------------------------|----------------------|----------|
| TTGO LoRa32 v1              | SSD1306 128x64       | `ttgo-lora32` |
| ESP32 generic + SSD1306     | SSD1306 128x64       | `esp32-ssd1306-i2c` |
| ESP32 generic + SH1106      | SH1106 128x64        | `esp32-sh1106-i2c` |
| ESP32 + SSD1306 small       | SSD1306 128x32       | `esp32-ssd1306-128x32` |
| ESP32-S3 generic            | SSD1306 128x64       | `esp32-s3-ssd1306` |
| ESP32-C3 generic            | SSD1306 128x64       | `esp32-c3-ssd1306` |
| Heltec WiFi Kit 32 V2       | SSD1306 128x64       | `heltec-wifi-kit-32-v2` |
| Heltec WiFi Kit 32 V3       | SSD1306 128x64       | `heltec-wifi-kit-32-v3` |
| Heltec WiFi LoRa 32 V2      | SSD1306 128x64       | `heltec-wifi-lora-32-v2` |
| Heltec WiFi LoRa 32 V3      | SSD1306 128x64       | `heltec-wifi-lora-32-v3` |
| Wemos LOLIN32 OLED          | SSD1306 128x64       | `wemos-lolin32-oled` |
| Wemos D1 Mini + ext. OLED   | SSD1306 128x64       | `wemos-d1-mini-ssd1306` |
| Wemos D1 Mini + OLED Shield | SSD1306 64x48        | `wemos-d1-mini-oled-shield` |
| ESP32 + Nokia 5110 (SPI)    | PCD8544 84x48        | `esp32-nokia5110-spi` |

Full pin notes and wiring details: [docs/en/installation.md](docs/en/installation.md).

## Quick Start

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e <your-board-env> -t upload
# ESP8266 boards only — formats LittleFS so the configuration persists:
# pio run -e <your-board-env> -t uploadfs
```

After the first flash, the device opens an open WiFi access point named
`ESP32-Display`. Connect, enter your WiFi credentials in the captive
portal, and the device will reboot and join your network. The OLED then
shows its IP — open `http://<that-ip>/` in your browser.

## Documentation

| | | |
|---|---|---|
| 🇬🇧 [English](docs/en/README.md) | 🇩🇪 [Deutsch](docs/de/README.md) | 🇷🇺 [Русский](docs/ru/README.md) |
| 🇵🇹 [Português](docs/pt/README.md) | 🇳🇱 [Nederlands](docs/nl/README.md) | 🇫🇷 [Français](docs/fr/README.md) |
| 🇮🇹 [Italiano](docs/it/README.md) | 🇪🇸 [Español](docs/es/README.md) | 🇵🇱 [Polski](docs/pl/README.md) |
| 🇺🇦 [Українська](docs/uk/README.md) | 🇨🇳 [中文](docs/zh-cn/README.md) | |

## Screenshots

<p align="center">
  <img src="docs/img/webui/01-overview.png" alt="Web UI overview" width="380">
  <img src="docs/img/display/demo-config.png" alt="OLED demo" width="200">
</p>

## Changelog

### Unreleased

_Future changes will be listed here before next release._

### 1.0.0 (2026-04-26)

- Initial public release. See [CHANGELOG.md](CHANGELOG.md) for full details.

## Contributing

Bug reports and pull requests welcome — see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

MIT — see [LICENSE](LICENSE).
Copyright (C) 2026 Eistee82.
