# 安装

[← 返回中文手册](README.md)

## 目录

1. [硬件概述](#1-硬件概述)
2. [支持的开发板](#2-支持的开发板)
3. [软件前提条件](#3-软件前提条件)
4. [克隆仓库](#4-克隆仓库)
5. [编译固件](#5-编译固件)
6. [烧录固件](#6-烧录固件)
7. [烧录文件系统](#7-烧录文件系统可选)
8. [首次启动 — WiFi 强制门户](#8-首次启动--wifi-强制门户)
9. [访问 Web UI](#9-访问-web-ui)
10. [重置 WiFi 凭据](#10-重置-wifi-凭据)

---

## 1. 硬件概述

ESP.IoT.Display 可在各种 ESP32 系列开发板上运行，这些开发板需连接单色 OLED 或 LCD。
所有特定于开发板的引脚分配（SDA、SCL、RST、Vext）均通过 `platformio.ini`
构建标志进行设置——固件源码与具体开发板无关。

两个经过硬件测试的参考平台为：

- **TTGO LoRa32 v1**（ESP32，板载 SSD1306 128×64）——主要开发和生产参考板。
- **Heltec WiFi Kit 32 V3**（ESP32-S3，板载 SSD1306 128×64）——第二个测试平台；
  OLED 的 RST 和 Vext 电源管理由固件自动处理。

硬件引脚图：

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. 支持的开发板

`platformio.ini` 中定义的全部 14 个 PlatformIO 环境：

| 开发板 | 显示屏 | PlatformIO env | 备注 |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | 默认环境；主要测试板 |
| ESP32 通用开发板 | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | 通用 esp32dev，SDA=21 SCL=22 |
| ESP32 通用开发板 | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | 常见于廉价 1.3" OLED 模块 |
| ESP32 通用开发板 | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | 0.91" 紧凑型显示屏 |
| ESP32-S3 开发板 | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | 启用 USB CDC；SDA=8 SCL=9 |
| ESP32-C3 开发板 | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | RISC-V 内核；启用 USB CDC；SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | 旧版 ESP32；SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3；Vext 和 RST 由固件处理 |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | 含 LoRa 射频；仅使用 OLED |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262；仅使用 OLED |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | 板载 OLED；SDA=5 SCL=4 |
| Wemos D1 Mini + 模块 | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266；SDA=4 SCL=5 |
| Wemos D1 Mini + 扩展板 | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos OLED 扩展板 |
| ESP32 通用开发板 | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | SPI 显示屏；SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> 欢迎添加更多开发板支持，详见 [CONTRIBUTING.md](../../CONTRIBUTING.md)。

---

## 3. 软件前提条件

| 工具 | 版本 | 用途 |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | 编译与烧录 |
| VSCode + PlatformIO 扩展 | 任意 | 可选的图形界面替代 PIO Core |
| Python | 3.11+ | `scripts/` 目录中的测试脚本和辅助脚本 |
| MinGW / GCC（Windows） | 任意 | 可选——原生单元测试（`pio test -e native`） |

PlatformIO Core 可单独安装（无需 IDE）：

```bash
pip install platformio
```

或在 VSCode 中安装 **PlatformIO IDE** 扩展，并在内置终端中执行所有 `pio` 命令。

---

## 4. 克隆仓库

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

后续所有命令均以项目根目录作为工作目录。

---

## 5. 编译固件

编译指定环境：

```bash
pio run -e ttgo-lora32
```

将 `ttgo-lora32` 替换为上表中的任意环境名称。构建输出
（`.pio/build/<env>/firmware.bin`）将自动生成。

一次性编译所有环境：

```bash
pio run
```

不带 `-e` 参数运行 `pio run` 时，将编译默认环境（`ttgo-lora32`）。

---

## 6. 烧录固件

```bash
pio run -e <env> -t upload
```

**Windows** — 若 PlatformIO 无法自动检测到 COM 端口，请手动指定：

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — 使用设备路径：

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**ESP32-S3 开发板**（如 `heltec-wifi-kit-32-v3`、`esp32-s3-ssd1306`）在没有
自动复位电路的情况下，可能需要手动进入下载模式：按住 **BOOT** 键，
点按 **RST** 键，然后松开 **BOOT** 键。芯片进入下载模式后，烧录将自动开始。

---

## 7. 烧录文件系统（可选）

Web UI **并非**设备上的独立文件——它在构建时由
`scripts/gen_html_content.py` 压缩后直接嵌入到固件中（PROGMEM）。
因此，普通固件烧录（`-t upload`）已包含完整的 Web UI，
访问 `http://<ip>/` 不会出现 `404`。

LittleFS 分区仅用于存储元素配置（`/config.json`）。
在 ESP32 / ESP32-S3 / ESP32-C3 上，固件会在首次启动时自动格式化该分区
（`LittleFS.begin(true)`），无需任何手动操作。

在 **ESP8266** 开发板上，LittleFS 不会自动格式化。
烧录一次文件系统镜像可确保配置从第一次启动起就能正常保存：

```bash
pio run -e <env> -t uploadfs
```

这是唯一需要使用 `uploadfs` 的情况。`data/` 目录的内容仅为构建时的源文件，
固件在运行时不会读取它们。

---

## 8. 首次启动 — WiFi 强制门户

设备首次上电（或凭据重置后），由于尚未配置任何 WiFi 网络，
将无法连接。此时设备会切换到接入点模式并运行强制门户：

1. 设备开启一个名为 **`ESP32-Display`** 的**开放 WiFi 热点**。
2. 使用手机、笔记本电脑或平板电脑连接该热点，无需密码。
3. 强制门户页面将自动弹出。若几秒内未弹出，请打开浏览器并访问 `http://192.168.4.1`。
4. 点击 **Configure WiFi**。
5. 从扫描列表中选择您的家庭或办公网络，输入密码，然后点击 **Save**。
6. 设备重启并加入您的 WiFi 网络。
7. OLED 上将显示分配的 IP 地址（例如 `192.168.1.42`）。

![首次启动后 OLED 显示设备 IP](../img/display/heltec-default.png)

---

## 9. 访问 Web UI

设备获得 IP 地址（显示在 OLED 上）后，在同一网络中的任意设备上打开
Web 浏览器并访问：

```
http://<oled上显示的ip>/
```

建议将此 URL 加入书签——若路由器按 MAC 地址分配 IP，该地址通常保持不变。

---

## 10. 重置 WiFi 凭据

若需将设备迁移至其他网络，或存储的凭据不正确，最简便的重置方式是
**擦除 LittleFS 分区**，然后重新烧录固件和文件系统：

```bash
# 完全擦除 Flash（替换所有分区）
pio run -e <env> -t erase

# 然后重新烧录固件和文件系统
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

擦除完成后，设备将再次执行首次启动的强制门户配置流程。

计划在后续版本中添加基于按钮的 WiFi 重置功能（上电时按住 FLASH/BOOT 3 秒）。
目前，擦除后重新烧录是官方支持的方式。
