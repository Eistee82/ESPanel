# FAQ / Fehlerbehebung

[← Zurück zum Benutzerhandbuch](README.md)

---

## Die Web-Oberfläche lädt nicht / die Seite ist leer

Die Web-Oberfläche ist direkt in die Firmware eingebettet (PROGMEM), sodass
ein erfolgreicher Firmware-Flash sie stets enthält — `http://<ip>/` liefert
niemals einen `404`.

Wenn die Seite überhaupt nicht lädt:

1. Prüfen Sie, ob das Gerät in Ihrem Netzwerk erreichbar ist — die IP-Adresse
   wird auf dem OLED angezeigt. Pingen Sie es an.
2. Stellen Sie sicher, dass Sie `http://` und nicht `https://` verwenden —
   die Firmware verwendet ausschließlich reines HTTP.
3. Manche Browser cachen eine alte Seite. Laden Sie sie mit einem
   Cache-Bypass neu (Strg+F5).

Wenn die Seite lädt, der Live-Vorschau-Canvas aber schwarz bleibt, wurde das
Display-Subsystem der Firmware möglicherweise nicht initialisiert — starten Sie
das Gerät neu (Stromtrennung).

---

## Das Display bleibt nach dem Flashen leer

Mögliche Ursachen:

1. **Falsche PlatformIO-Umgebung** — prüfen Sie, ob die gebaute Umgebung zu
   Ihrer Hardware passt. Jede Umgebung setzt den Display-Treiber und die
   Pin-Nummern über Build-Flags.
   Siehe die [Tabelle der unterstützten Boards](installation.md#2-unterstützte-boards).

2. **Pin-Fehlanpassung bei einem Universalboard** — wenn Sie einen nackten
   ESP32 mit einem externen OLED verwenden, überprüfen Sie, ob Ihre SDA- und
   SCL-Verkabelung mit den Werten `PIN_SDA` / `PIN_SCL` in `platformio.ini`
   für Ihre gewählte Umgebung übereinstimmt.

3. **Heltec-Boards (V2 / V3)** — das Heltec-OLED benötigt einen
   Hardware-Reset-Impuls und Vext-Stromversorgung, bevor es antwortet. Beides
   wird von der Firmware für alle `heltec-*`-Umgebungen automatisch behandelt —
   kein Benutzereingriff erforderlich. Wenn Sie eine benutzerdefinierte Umgebung
   für ein Heltec-Board verwenden, stellen Sie sicher, dass
   `BOARD_HELTEC_WIFI_KIT_32_V2` oder `BOARD_HELTEC_WIFI_KIT_32_V3` in Ihren
   Build-Flags definiert ist, damit die Firmware die korrekte Startsequenz
   anwendet.

---

## WLAN verbindet sich nie / das Captive-Portal erscheint nicht

1. Verbinden Sie sich von einem Smartphone oder Laptop mit dem offenen
   WLAN-Access-Point `ESP32-Display`.
2. Falls das Captive-Portal nicht automatisch erscheint, öffnen Sie einen
   Browser und navigieren zu `http://192.168.4.1`.
3. Wählen Sie **Configure WiFi**, wählen Sie Ihr Netzwerk, geben Sie das
   Passwort ein und speichern Sie.

Falls das Portal bereits mit falschen Zugangsdaten geschlossen wurde, versucht
das Gerät weiterhin eine Verbindung herzustellen und öffnet das Portal nicht
von selbst erneut. Um die gespeicherten Zugangsdaten zurückzusetzen, löschen
Sie den Flash und flashen Sie erneut:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Ein tastengesteuertes Zurücksetzen (BOOT/FLASH beim Einschalten 3 s gedrückt
halten) ist für eine künftige Firmware-Version geplant.

---

## Ein erstelltes Element verschwindet nach dem Neustart des Geräts

Über **WebSocket** oder **`POST /api/value/<name>`** übertragene Änderungen
aktualisieren das Display in Echtzeit, werden aber nicht automatisch im Flash
gespeichert. Rufen Sie `POST /api/save` auf (oder klicken Sie auf die
Schaltfläche **Speichern** in der Web-Oberfläche), um den aktuellen Zustand
zu persistieren:

```bash
curl -X POST http://192.168.1.42/api/save
```

Änderungen über `POST /api/elements`, `PUT /api/elements/<name>` und
`DELETE /api/elements/<name>` werden automatisch in LittleFS gespeichert —
für diese Operationen ist kein expliziter Speicheraufruf notwendig.

---

## Wie viele Elemente kann ich hinzufügen?

Die Firmware erzwingt ein Limit von **20 Elementen** (`MAX_ELEMENTS` definiert
in `include/config_manager.h`). Dies schließt System-Elemente ein (von denen
standardmäßig 5 vorhanden sind). Sie können also bis zu **15 benutzerdefinierte
Elemente** neben den Standard-System-Elementen hinzufügen.

Falls `POST /api/elements` **507 Insufficient Storage** zurückgibt, ist das
Limit erreicht. Löschen Sie ein bestehendes Element, bevor Sie ein neues
hinzufügen.

---

## Kann ich ein 128×32-, 64×48- oder SPI-Display verwenden?

Ja. Wählen Sie die passende PlatformIO-Umgebung für Ihr Display:

| Display | Umgebung |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Die vollständige [Tabelle der unterstützten Boards](installation.md#2-unterstützte-boards)
listet alle 14 Umgebungen und ihre Pin-Zuweisungen auf.

---

## Kann ich ein Farb-TFT- oder E-Paper-Display verwenden?

Derzeit nicht. Die Firmware verwendet U8g2s monochromen 1-bpp-Framebuffer;
Farb-Displays erfordern ein grundlegend anderes Pixelformat und Farbraummodell.
E-Paper-Unterstützung ist aufgrund der unterschiedlichen Anforderungen an den
Aktualisierungszyklus ebenfalls nicht implementiert.

Die Unterstützung weiterer Display-Technologien ist als künftige Arbeit
vorgesehen. Pull Requests sind willkommen — siehe
[CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Welche Sprache ist die maßgebliche Dokumentation?

**Englisch** (`docs/en/`) ist die Referenzsprache. Alle anderen Sprachversionen
in `docs/<lang>/` sind Übersetzungen aus dem Englischen und werden soweit
möglich synchron gehalten. Falls Sie eine Abweichung zwischen einer Übersetzung
und der englischen Version feststellen, ist die englische Version korrekt.

Beiträge zur Übersetzung oder Aktualisierung der Dokumentation in anderen
Sprachen sind als Pull Requests willkommen.

---

## Wie finde ich die IP-Adresse des Geräts nach dem ersten Start?

Nachdem die Captive-Portal-Einrichtung abgeschlossen ist, startet das Gerät
neu, verbindet sich mit Ihrem WLAN-Netzwerk und zeigt die zugewiesene
IP-Adresse auf dem OLED an (dargestellt durch das System-Element `sys_ip` in
der oberen linken Ecke des Bildschirms, z. B. `192.168.1.42`).

Öffnen Sie `http://<diese-ip>/` in einem Browser im selben Netzwerk, um zur
Web-Oberfläche zu gelangen.

Falls das OLED beschädigt ist oder nicht rendert, können Sie die IP-Adresse
des Geräts in der DHCP-Clienttabelle Ihres Routers finden — suchen Sie nach
einem Gerät namens `ESP32-Display` oder mit dem MAC-Präfix von Espressif Systems.

---

## Die WebSocket-Verbindung bricht ständig ab

Der WebSocket-Handler der Firmware ruft bei jeder Loop-Iteration
`ws.cleanupClients()` auf, um veraltete Verbindungen freizugeben. Falls Sie
sehr schnell Updates von einem externen Skript übertragen (z. B. schneller als
~10 Hz), versuchen Sie Folgendes:

- Mehrere Eigenschaftsaktualisierungen in einer einzigen JSON-Nachricht
  bündeln, anstatt separate Nachrichten für jede Eigenschaft zu senden.
- Eine kurze Verzögerung zwischen Nachrichten einbauen (mindestens 50–100 ms
  pro Nachricht von einem einzelnen Client).
- Die REST-API (`POST /api/value/<name>`) statt WebSocket für seltene
  Aktualisierungen verwenden — sie erzeugt etwas mehr Overhead pro Aufruf,
  ist aber toleranter gegenüber stoßweisem Datenverkehr.

---

## Wo kann ich einen Fehler melden oder eine Funktion anfragen?

Öffnen Sie ein Issue im GitHub-Repository:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Bei Sicherheitsproblemen lesen Sie bitte zuerst [SECURITY.md](../../SECURITY.md),
bevor Sie öffentlich posten.
