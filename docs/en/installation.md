# Installation

[← Back to English manual](README.md)

## Table of Contents

1. [Hardware overview](#1-hardware-overview)
2. [Supported boards](#2-supported-boards)
3. [Software prerequisites](#3-software-prerequisites)
4. [Cloning the repository](#4-cloning-the-repository)
5. [Building the firmware](#5-building-the-firmware)
6. [Flashing the firmware](#6-flashing-the-firmware)
7. [Flashing the filesystem (optional)](#7-flashing-the-filesystem-optional)
8. [First boot — WiFi captive portal](#8-first-boot--wifi-captive-portal)
9. [Browsing to the Web UI](#9-browsing-to-the-web-ui)
10. [Resetting WiFi credentials](#10-resetting-wifi-credentials)

---

## 1. Hardware overview

ESP.IoT.Display runs on a wide range of ESP32-family development boards fitted
with a monochrome OLED or LCD. All board-specific pin assignments (SDA, SCL,
RST, Vext) are set via `platformio.ini` build flags — the firmware source is
board-agnostic.

The two hardware-tested reference platforms are:

- **TTGO LoRa32 v1** (ESP32, on-board SSD1306 128×64) — primary development and
  production reference board.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, on-board SSD1306 128×64) — second tested
  platform; RST and Vext power handling for the OLED are managed by the firmware
  automatically.

Hardware pinout diagrams:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Supported boards

All 14 PlatformIO environments defined in `platformio.ini`:

| Board | Display | PlatformIO env | Notes |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Default env; primary test board |
| ESP32 dev board | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | Generic esp32dev, SDA=21 SCL=22 |
| ESP32 dev board | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Common on cheap 1.3" OLED modules |
| ESP32 dev board | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | 0.91" compact display |
| ESP32-S3 dev board | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC enabled; SDA=8 SCL=9 |
| ESP32-C3 dev board | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | RISC-V core; USB CDC enabled; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Older ESP32 revision; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST handled by firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | LoRa radio present; only OLED used |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; only OLED used |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | On-board OLED; SDA=5 SCL=4 |
| Wemos D1 Mini + module | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos OLED shield |
| ESP32 dev board | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | SPI display; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> More boards welcome — see [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Software prerequisites

| Tool | Version | Required for |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Building and flashing |
| VSCode + PlatformIO extension | any | Optional GUI alternative to PIO Core |
| Python | 3.11+ | Test scripts and helper scripts in `scripts/` |
| MinGW / GCC (Windows) | any | Optional — native unit tests (`pio test -e native`) |

PlatformIO Core can be installed stand-alone (no IDE required):

```bash
pip install platformio
```

Or install the **PlatformIO IDE** extension inside VSCode and use the built-in
terminal for all `pio` commands.

---

## 4. Cloning the repository

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

All subsequent commands assume the project root as the working directory.

---

## 5. Building the firmware

Build a specific environment:

```bash
pio run -e ttgo-lora32
```

Replace `ttgo-lora32` with any environment from the table above. The build
output (`.pio/build/<env>/firmware.bin`) is created automatically.

To build all environments at once:

```bash
pio run
```

The default environment (`ttgo-lora32`) is built when you run `pio run` without
the `-e` flag.

---

## 6. Flashing the firmware

```bash
pio run -e <env> -t upload
```

**Windows** — if PlatformIO does not detect the COM port automatically, specify
it explicitly:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — use the device path:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**ESP32-S3 boards** (e.g. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) may need
to enter download mode manually if the auto-reset circuit is not present: hold
the **BOOT** button, tap **RST**, then release **BOOT**. The upload starts
automatically once the chip is in download mode.

---

## 7. Flashing the filesystem (optional)

The web UI is **not** a separate file on the device — it is compressed and
embedded directly into the firmware (PROGMEM) by `scripts/gen_html_content.py`
at build time. A normal firmware flash (`-t upload`) therefore already includes
the complete web UI, and opening `http://<ip>/` never returns a `404`.

The LittleFS partition is used only to store the element configuration
(`/config.json`). On ESP32 / ESP32-S3 / ESP32-C3 the firmware formats this
partition automatically on first boot (`LittleFS.begin(true)`) — no action is
needed.

On **ESP8266** boards LittleFS is not auto-formatted. Flashing a filesystem
image once ensures the configuration can be saved from the very first boot:

```bash
pio run -e <env> -t uploadfs
```

This is the only situation in which `uploadfs` is required. The contents of the
`data/` directory are build-time sources only and are not read by the firmware
at runtime.

---

## 8. First boot — WiFi captive portal

On the very first power-on (or after a credential reset) the device cannot join
any WiFi network because none has been configured yet. It falls back to an
access-point mode and runs a captive portal:

1. The device opens an **open WiFi access point** named **`ESP32-Display`**.
2. Connect to it from your phone, laptop, or tablet — no password required.
3. A captive-portal page opens automatically. If it does not appear within a few
   seconds, open a browser and navigate to `http://192.168.4.1`.
4. Tap **Configure WiFi**.
5. Select your home/office network from the scan list, enter the password, and
   tap **Save**.
6. The device reboots and joins your WiFi network.
7. The OLED shows the assigned IP address (e.g. `192.168.1.42`).

![OLED showing the device IP after first boot](../img/display/heltec-default.png)

---

## 9. Browsing to the Web UI

Once the device has an IP address (visible on the OLED), open a web browser on
any device on the same network and navigate to:

```
http://<ip-from-oled>/
```

Bookmark this URL — the IP is typically stable if your router assigns addresses
by MAC.

---

## 10. Resetting WiFi credentials

If you need to move the device to a different network or the stored credentials
are incorrect, the easiest reset path is to **erase the LittleFS partition** and
re-flash both firmware and filesystem:

```bash
# Erase flash completely (replaces all partitions)
pio run -e <env> -t erase

# Then flash firmware + filesystem fresh
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

After the erase the device performs a first-boot captive-portal setup again.

A button-based WiFi reset (hold FLASH/BOOT for 3 s on power-on) is planned for
a future release. For now, the erase-and-reflash method is the supported
approach.
