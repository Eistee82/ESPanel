---
name: 🛠️ New board / display support
about: Request support for an additional ESP board or display
title: '[Hardware] '
labels: hardware, enhancement
---

## Board
- Name + datasheet/product link:
- MCU: <!-- ESP32 / ESP32-S2 / ESP32-S3 / ESP32-C3 / ESP8266 / other -->
- Display controller: <!-- SSD1306 / SH1106 / SH1107 / SSD1309 / PCD8544 / other -->
- Resolution: <!-- e.g. 128x64, 84x48 -->
- Bus: <!-- I2C / SPI -->

## Pinout (OLED side)
- SDA / MOSI:
- SCL / SCK:
- CS (SPI only):
- DC (SPI only):
- RST (if any):
- Power-enable (e.g. Vext, BAT_CTRL):

## Power-on quirks
<!-- e.g. Heltec V3 needs Vext LOW + RST pulse -->

## Have you tested?
- [ ] Yes, on my own hardware
- [ ] No, asking based on documentation
