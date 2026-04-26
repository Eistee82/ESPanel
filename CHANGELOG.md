# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

_Future changes will be listed here before next release._

## [1.0.0] - 2026-04-26

### Added
- Initial public release.
- Configurable OLED display controller for ESP32.
- Element types: text, bar, rect, line, wifi_icon.
- WebUI with live preview and drag-and-drop element placement.
- REST API + WebSocket for external integration (ioBroker, Home Assistant, ...).
- Persistent configuration in LittleFS.
- WiFiManager-based first-time setup.
- NTP time sync with configurable strftime format.
- Multi-board build support: 14 PlatformIO profiles
  (ESP32, ESP32-S3, ESP32-C3, ESP8266; SSD1306, SH1106, SH1107, SSD1309,
  PCD8544 displays).
- Full documentation in 11 languages.

[Unreleased]: https://github.com/Eistee82/ESP.IoT.Display/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/Eistee82/ESP.IoT.Display/releases/tag/v1.0.0
