# FAQ / Troubleshooting

[← Back to English manual](README.md)

---

## The web UI does not load / the page is blank

The web UI is embedded directly in the firmware (PROGMEM), so a successful
firmware flash always includes it — `http://<ip>/` never returns a `404`.

If the page does not load at all:

1. Confirm the device is on your network — its IP is shown on the OLED. Ping it.
2. Make sure you are using `http://` and not `https://` — the firmware serves
   plain HTTP only.
3. Some browsers cache an old page. Reload with a cache bypass (Ctrl+F5).

If the page loads but the live preview canvas stays black, the firmware's
display subsystem may not have initialised — power-cycle the device.

---

## The display stays blank after flashing

Possible causes:

1. **Wrong PlatformIO environment** — check that the env you built matches your
   hardware. Each env sets the display driver and pin numbers via build flags.
   See the [supported boards table](installation.md#2-supported-boards).

2. **Pin mismatch on a generic board** — if you are using a bare ESP32 with an
   external OLED, verify that your SDA and SCL wiring matches the `PIN_SDA` /
   `PIN_SCL` values in `platformio.ini` for your chosen env.

3. **Heltec boards (V2 / V3)** — the Heltec OLED requires a hardware reset
   pulse and Vext power-enable before it responds. Both are handled
   automatically by the firmware for all `heltec-*` environments — no user
   action is needed. If you are using a custom env for a Heltec board, make
   sure `BOARD_HELTEC_WIFI_KIT_32_V2` or `BOARD_HELTEC_WIFI_KIT_32_V3` is
   defined in your build flags so the firmware applies the correct startup
   sequence.

---

## WiFi never connects / the captive portal does not appear

1. Connect to the `ESP32-Display` open WiFi AP from a phone or laptop.
2. If the captive portal does not pop up automatically, open a browser and go to
   `http://192.168.4.1`.
3. Select **Configure WiFi**, choose your network, enter the password, and save.

If the portal has already been dismissed with incorrect credentials, the device
will keep attempting to connect and will not reopen the portal by itself. To
reset the stored credentials, erase the flash and re-flash:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

A button-triggered reset (hold BOOT/FLASH for 3 s on power-on) is planned for a
future firmware release.

---

## An element I created disappears after the device reboots

Changes pushed via **WebSocket** or **`POST /api/value/<name>`** update the
display in real time but are not automatically saved to flash. Call
`POST /api/save` (or click the **Save** button in the web UI) to persist the
current state:

```bash
curl -X POST http://192.168.1.42/api/save
```

Changes made through `POST /api/elements`, `PUT /api/elements/<name>`, and
`DELETE /api/elements/<name>` are saved to LittleFS automatically — no
explicit save call is needed for those operations.

---

## How many elements can I add?

The firmware enforces a limit of **20 elements** (`MAX_ELEMENTS` defined in
`include/config_manager.h`). This includes system elements (of which there are
5 by default). So you can add up to **15 user-defined elements** alongside the
default system elements.

If `POST /api/elements` returns **507 Insufficient Storage**, the limit has been
reached. Delete an existing element before adding a new one.

---

## Can I use a 128×32, 64×48, or SPI-connected display?

Yes. Select the appropriate PlatformIO environment for your display:

| Display | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

See the full [supported boards table](installation.md#2-supported-boards) for
all 14 environments and their pin assignments.

---

## Can I use a colour TFT or E-Paper display?

Not at this time. The firmware uses U8g2's monochrome 1-bpp framebuffer; colour
displays require a fundamentally different pixel format and colour-space model.
E-Paper support is also not currently implemented due to the different refresh
cycle requirements.

Support for additional display technologies is tracked as future work. PRs are
welcome — see [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Which language is the master / authoritative documentation?

**English** (`docs/en/`) is the master. All other language versions in
`docs/<lang>/` are translated from English and kept in sync where possible.
If you find a discrepancy between a translation and the English version, the
English version is correct.

Contributions to translate or update documentation in other languages are
welcome as pull requests.

---

## How do I find the device's IP address after first boot?

After the captive-portal setup completes, the device reboots, connects to your
WiFi network, and displays its assigned IP address on the OLED (rendered by the
`sys_ip` system element at the top-left of the screen, e.g. `192.168.1.42`).

Open `http://<that-ip>/` in a browser on the same network to reach the web UI.

If the OLED is damaged or not rendering, you can find the device's IP via your
router's DHCP client table — look for a device named `ESP32-Display` or with
the MAC prefix of Espressif Systems.

---

## The WebSocket connection keeps dropping

The firmware's WebSocket handler calls `ws.cleanupClients()` on every loop
iteration to release stale connections. If you are pushing updates very
rapidly from an external script (e.g. faster than ~10 Hz), try:

- Batching multiple property updates in a single JSON message rather than
  sending separate messages for each property.
- Adding a short delay between messages (at least 50–100 ms per message from a
  single client).
- Using the REST API (`POST /api/value/<name>`) instead of WebSocket for
  infrequent updates — it adds slightly more overhead per call but is more
  tolerant of bursty traffic.

---

## Where can I report a bug or request a feature?

Open an issue on the GitHub repository:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

For security issues, read [SECURITY.md](../../SECURITY.md) before posting
publicly.
