# ESP.IoT.Display — 用户手册（中文）

[← 返回仓库 README](../../README.md)

## 目录

1. [安装](installation.md) — 支持的开发板、固件编译、烧录、首次启动
2. [Web UI 指南](webui.md) — 每个界面与控件的完整操作说明
3. [API 参考](api.md) — REST 与 WebSocket 协议及示例
4. [元素参考](elements.md) — 每种元素类型的全部属性
5. [集成指南](integration.md) — ioBroker、Home Assistant、Node-RED
6. [常见问题 / 故障排查](faq.md)

## 什么是 ESP.IoT.Display？

ESP.IoT.Display 是一款面向 ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266 微控制器的可配置单色显示控制器，支持连接 OLED 或 LCD。
完全通过 Web 浏览器配置显示内容，无需重新烧录固件即可更改显示效果。
可通过 REST API 或 WebSocket 从任意外部系统实时推送数据。

主要特性：

- 支持的显示屏：SSD1306、SH1106、SH1107、SSD1309（I2C）以及 PCD8544 / Nokia
  5110（SPI）
- 14 个开箱即用的 PlatformIO 构建配置，覆盖主流开发板
- 基于元素的布局系统：文本、条形图、矩形、线段和 WiFi 信号图标
- 五个自动更新的系统元素（IP、RSSI、运行时间、日期/时间、WiFi 图标）
- 持久化配置存储于 LittleFS，重启和断电后数据不丢失
- 首次启动时通过强制门户完成 WiFi 设置，无需硬编码凭据
- 支持 CORS 的 REST API，可与 ioBroker、Home Assistant、Node-RED、
  Python 脚本以及任何能发送 HTTP 请求的系统集成
- WebSocket 端点，支持低延迟、高频率的数据推送
- Web UI 中具有像素级精度的实时预览画布

## 可用语言

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
[🇫🇷 Français](../fr/README.md) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
🇨🇳 **中文** （本文档）

## 快速开始（30 秒）

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# 仅 ESP8266 开发板需要此步骤——格式化 LittleFS 以确保配置可持久化：
# pio run -e ttgo-lora32 -t uploadfs
```

首次烧录完成后，连接到名为 `ESP32-Display` 的 WiFi 热点，
按照强制门户提示加入您的网络。设备 IP 地址随即显示在 OLED 上；
在浏览器中打开 `http://<ip>/` 即可开始配置显示内容。

完整的安装指南（包括支持的开发板和显示屏接线说明）请参见
[安装](installation.md)。
