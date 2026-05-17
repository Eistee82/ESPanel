# 常见问题 / 故障排查

[← 返回中文手册](README.md)

---

## Web UI 无法加载 / 页面空白

Web UI 直接嵌入在固件中（PROGMEM），因此固件烧录成功后始终包含它——
`http://<ip>/` 永远不会返回 `404`。

若页面完全无法加载：

1. 确认设备已接入您的网络——其 IP 地址显示在 OLED 上。尝试 ping 该地址。
2. 确保使用的是 `http://` 而非 `https://`——固件仅提供纯 HTTP 服务。
3. 部分浏览器可能缓存了旧页面。使用强制刷新（Ctrl+F5）重新加载。

若页面可以加载但实时预览画布保持黑屏，可能是固件的显示子系统尚未初始化——
请对设备进行断电重启。

---

## 烧录后显示屏保持空白

可能的原因：

1. **PlatformIO 环境选择错误** — 检查所选环境是否与您的硬件匹配。
   每个环境通过构建标志设置显示驱动程序和引脚编号。
   请参见 [支持的开发板表格](installation.md#2-支持的开发板)。

2. **通用开发板引脚不匹配** — 若使用带外接 OLED 的通用 ESP32 开发板，
   请验证 SDA 和 SCL 接线是否与 `platformio.ini` 中所选环境的
   `PIN_SDA` / `PIN_SCL` 值一致。

3. **Heltec 系列开发板（V2 / V3）** — Heltec OLED 在响应前需要硬件复位脉冲
   和 Vext 电源使能信号。对于所有 `heltec-*` 环境，固件已自动处理这两项操作，
   无需用户手动操作。若您为 Heltec 开发板使用自定义环境，请确保在构建标志中
   定义了 `BOARD_HELTEC_WIFI_KIT_32_V2` 或 `BOARD_HELTEC_WIFI_KIT_32_V3`，
   以使固件应用正确的启动序列。

---

## WiFi 始终无法连接 / 强制门户未出现

1. 使用手机或笔记本电脑连接 `ESP32-Display` 开放 WiFi 热点。
2. 若强制门户未自动弹出，请打开浏览器并访问 `http://192.168.4.1`。
3. 选择 **Configure WiFi**，选择您的网络，输入密码并保存。

若门户已因凭据错误而关闭，设备将持续尝试连接，不会自动重新打开门户。
要重置已存储的凭据，请擦除 Flash 并重新烧录：

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

计划在未来的固件版本中添加基于按钮的重置功能（上电时按住 BOOT/FLASH 3 秒）。

---

## 设备重启后我创建的元素消失了

通过 **WebSocket** 或 **`POST /api/value/<name>`** 推送的更改会实时更新显示，
但不会自动保存到 Flash。请调用 `POST /api/save`
（或单击 Web UI 中的 **Save** 按钮）以持久化当前状态：

```bash
curl -X POST http://192.168.1.42/api/save
```

通过 `POST /api/elements`、`PUT /api/elements/<name>` 和
`DELETE /api/elements/<name>` 进行的更改会自动保存到 LittleFS，
这些操作无需显式调用保存接口。

---

## 最多可以添加多少个元素？

固件限制最多 **20 个元素**（`MAX_ELEMENTS`，定义于 `include/config_manager.h`）。
这包括系统元素（默认情况下共 5 个）。因此，在默认系统元素的基础上，
最多可添加 **15 个用户自定义元素**。

若 `POST /api/elements` 返回 **507 Insufficient Storage**，说明已达到上限。
请先删除一个现有元素，再添加新元素。

---

## 是否支持 128×32、64×48 或 SPI 连接的显示屏？

支持。请为您的显示屏选择对应的 PlatformIO 环境：

| 显示屏 | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48（Wemos OLED Shield） | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48（SPI） | `esp32-nokia5110-spi` |

全部 14 个环境及其引脚分配，请参见完整的
[支持的开发板表格](installation.md#2-支持的开发板)。

---

## 是否支持彩色 TFT 或电子纸显示屏？

目前不支持。固件使用 U8g2 的单色 1-bpp 帧缓冲；彩色显示屏需要根本不同的
像素格式和色彩空间模型。由于刷新周期要求不同，电子纸支持目前也尚未实现。

对其他显示技术的支持已列为未来工作计划。欢迎提交 PR，详见
[CONTRIBUTING.md](../../CONTRIBUTING.md)。

---

## 哪种语言是主版本/权威文档？

**英语**（`docs/en/`）为主版本。`docs/<lang>/` 中的所有其他语言版本均从英语翻译而来，
并尽可能保持同步。若发现某翻译版本与英语版本存在差异，以英语版本为准。

欢迎以 Pull Request 的形式贡献文档翻译或更新。

---

## 首次启动后如何找到设备的 IP 地址？

强制门户配置完成后，设备重启并连接到 WiFi 网络，
其分配的 IP 地址将显示在 OLED 上（由 `sys_ip` 系统元素渲染于屏幕左上角，
例如 `192.168.1.42`）。

在同一网络中的浏览器中打开 `http://<该ip>/` 即可访问 Web UI。

若 OLED 损坏或无法显示，可通过路由器的 DHCP 客户端列表查找设备 IP——
查找名为 `ESP32-Display` 的设备或具有乐鑫系统（Espressif Systems）MAC 地址前缀的设备。

---

## WebSocket 连接频繁断开

固件的 WebSocket 处理程序在每次循环迭代时调用 `ws.cleanupClients()`
以释放过期连接。若您从外部脚本以极高频率推送更新（例如超过约 10 Hz），请尝试：

- 在单条 JSON 消息中批量发送多个属性更新，而非为每个属性单独发送消息。
- 在消息之间添加短暂延迟（单个客户端每条消息至少间隔 50–100 ms）。
- 对于更新频率较低的场景，改用 REST API（`POST /api/value/<name>`）代替 WebSocket——
  每次调用的开销略高，但对突发流量的容忍度更好。

---

## 如何报告错误或提交功能请求？

请在 GitHub 仓库中提交 Issue：
`https://github.com/Eistee82/ESP.IoT.Display/issues`

对于安全问题，请在公开发帖前先阅读 [SECURITY.md](../../SECURITY.md)。
