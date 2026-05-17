# Leitfaden zur Web-Oberfläche

[← Zurück zum Benutzerhandbuch](README.md)

> Die Web-Oberfläche selbst ist auf Deutsch. Dieser Leitfaden erklärt jedes
> Steuerelement mit seiner deutschen Bezeichnung und dessen Bedeutung.

## Inhaltsverzeichnis

1. [Web-Oberfläche öffnen](#1-web-oberfläche-öffnen)
2. [Seitenaufbau](#2-seitenaufbau)
3. [Live-Vorschau-Canvas](#3-live-vorschau-canvas)
4. [Element hinzufügen](#4-element-hinzufügen)
5. [Element auswählen und bearbeiten](#5-element-auswählen-und-bearbeiten)
6. [Elementtypen](#6-elementtypen)
7. [System-Elemente](#7-system-elemente)
8. [Einstellungen-Dialog](#8-einstellungen-dialog)
9. [Speichern, Export und Import](#9-speichern-export-und-import)
10. [Integrierter API-Tester](#10-integrierter-api-tester)
11. [Vollbildmodus](#11-vollbildmodus)

---

## 1. Web-Oberfläche öffnen

Nachdem das Gerät Ihrem WLAN-Netzwerk beigetreten ist, zeigt das OLED die
zugewiesene IP-Adresse an, zum Beispiel `192.168.1.42`. Öffnen Sie einen
Browser auf einem Gerät im selben Netzwerk und navigieren zu:

```
http://192.168.1.42/
```

Die Seite ist direkt in der Firmware selbst eingebettet (PROGMEM) und ist daher
stets mit der installierten Firmware-Version synchron. Eine Internetverbindung
ist nicht erforderlich.

![Web-Oberfläche — Übersicht](../img/webui/01-overview.png)

---

## 2. Seitenaufbau

Die Seite gliedert sich in drei Bereiche:

- **Header** — Titel `ESP32 Display Controller` mit Firmware-Version und
  Board-Bezeichnung daneben (z. B. `v1.0.0 / heltec-wifi-kit-32-v3`), gefolgt
  von fünf Schaltflächen: **Vollbild** (Vollbild), **Export**, **Import**,
  **Einstellungen** (Einstellungen) und **Speichern** (Speichern).
- **Canvas-Bereich** (Mitte) — die Live-Vorschau, die fünf
  Element-Erstellungsschaltflächen darunter sowie der integrierte API-Tester
  unterhalb davon.
- **Element-Panel** (rechts, mit der Überschrift **Element**) — ein
  Dropdown zur Elementauswahl und das Eigenschaftsformular für das aktuell
  ausgewählte Element.

---

## 3. Live-Vorschau-Canvas

Das Canvas spiegelt das OLED in 4-facher Vergrößerung (ein 128×64-Display
wird als 512×256 px dargestellt). Der Browser ruft `GET /api/display` etwa
zweimal pro Sekunde ab und zeichnet das Canvas neu, sodass die Vorschau der
Hardware mit etwa einer halben Sekunde Verzögerung folgt. Pixel werden in Cyan
auf Schwarz dargestellt — derselbe Inhalt, den das physische OLED anzeigt.

Sie können direkt auf dem Canvas arbeiten:

- **Klicken** Sie auf ein Element, um es auszuwählen — eine rote Umrandung
  markiert die Auswahl.
- **Ziehen** Sie ein ausgewähltes Element, um es zu verschieben. Beim Loslassen
  wird die neue Position per `PUT /api/elements/<name>` an das Gerät gesendet
  und im Flash gespeichert.
- **Klicken** Sie auf eine leere Stelle, um die Auswahl aufzuheben.

![Live-Vorschau-Canvas](../img/webui/04-canvas-preview.png)

---

## 4. Element hinzufügen

Fünf Schaltflächen unterhalb des Canvas erstellen je ein Element eines bestimmten
Typs:

| Schaltfläche | Erstellt |
|---|---|
| **+ Text** | ein Text-Element |
| **+ Balken** | ein Balken-Element |
| **+ Rechteck** | ein Rechteck-Element |
| **+ Linie** | ein Linien-Element |
| **+ WiFi Icon** | ein WLAN-Signal-Symbol-Element |

Klicken Sie auf eine Schaltfläche; der Browser fragt nach einem Namen
(`Name des Elements:`). Geben Sie einen eindeutigen Namen ein und bestätigen
Sie. Das Element wird per `POST /api/elements` mit Standardeigenschaften
erstellt, im Flash gespeichert, an Position (10, 10) platziert und sofort
ausgewählt, damit Sie es bearbeiten können.

Elementnamen müssen eindeutig sein — ein bereits vorhandener Name löst eine
Fehlermeldung aus. Die Firmware hält insgesamt höchstens 20 Elemente, einschließlich
der 5 System-Elemente.

---

## 5. Element auswählen und bearbeiten

Wählen Sie ein Element auf eine von zwei Arten aus:

- Wählen Sie es aus dem **Element**-Dropdown oben im rechten Panel, oder
- klicken Sie darauf im Canvas.

Daraufhin erscheint das Eigenschaftsformular:

- **Name**, **Typ** (Typ) — schreibgeschützt.
- **X**, **Y** — Position in Display-Pixeln; (0, 0) ist die obere linke Ecke.
- **Sichtbar** (sichtbar) — deaktivieren, um das Element auszublenden, ohne
  es zu löschen.
- **Typspezifische Felder** — siehe [Abschnitt 6](#6-elementtypen).
- **Loeschen** (löschen) — entfernt das Element nach einer Bestätigungsabfrage.

Jede Änderung wird sofort als `PUT /api/elements/<name>` gesendet und im Flash
gespeichert; das Canvas spiegelt die Änderung beim nächsten Abruf wider. Es
gibt keinen separaten „Übernehmen"-Schritt.

![Elementeigenschaftsformular](../img/webui/02-element-editor.png)

---

## 6. Elementtypen

Das Eigenschaftsformular zeigt je nach Elementtyp unterschiedliche Felder:

| Typ | Felder im Eigenschaftsformular (deutsche Bezeichnung — Bedeutung) |
|---|---|
| `text` | **Schriftgroesse** (Schriftgröße: tiny / small / medium / large / xlarge), **Ausrichtung** (Ausrichtung: Links / Mitte / Rechts), **Wert** (der Textwert), **Datumsformat** (strftime-Format — wird für `sys_datetime` angezeigt) |
| `bar` | **Breite** (Breite), **Hoehe** (Höhe), **Richtung** (Richtung: horizontal / vertical), **Wert (0-1)** (Füllstand) |
| `rect` | **Breite** (Breite), **Hoehe** (Höhe), **Gefuellt** (gefüllt), **Eckenradius** (Eckenradius) |
| `line` | **Laenge** (Länge), **Richtung** (Richtung) |
| `wifi_icon` | **Breite** (Breite), **Hoehe** (Höhe) |

Die vollständige Eigenschaftsliste jedes Typs mit Standardwerten und erlaubten
Werten finden Sie in der [Element-Referenz](elements.md).

---

## 7. System-Elemente

System-Elemente werden beim ersten Start automatisch erstellt und bei Fehlen
neu erstellt. Ihre Namen sind reserviert; verwenden Sie sie nicht für
Benutzerelemente.

| Name | Typ | Standardposition | Beschreibung |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Aktuelle IP-Adresse des Geräts |
| `sys_rssi` | `text` | x=0, y=12 | WLAN-Signalstärke, z. B. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Zeit seit dem letzten Neustart, z. B. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Aktuelles Datum und Uhrzeit via NTP, formatiert mit strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WLAN-Signalstärke-Symbol |

Das Element `sys_datetime` nutzt die Eigenschaft `format`
(Standard: `"%H:%M %d.%m."`) um Datum und Uhrzeit darzustellen. Sie können
das Format im Eigenschaftsformular (Feld **Datumsformat**) mit beliebigen
strftime-Direktiven ändern, zum Beispiel:

- `"%H:%M"` — nur Stunden und Minuten
- `"%d.%m.%Y"` — Tag/Monat/Jahr
- `"%a %H:%M"` — abgekürzter Wochentag + Uhrzeit

System-Elemente erscheinen im **Element**-Dropdown mit dem Zusatz `(System)`.
Sie können verschoben oder ausgeblendet werden; werden sie gelöscht, werden sie
beim nächsten Neustart an ihren Standardpositionen neu erstellt.

---

## 8. Einstellungen-Dialog

Die Schaltfläche **Einstellungen** öffnet einen kleinen Dialog mit:

- dem verwendeten **NTP-Server** für die Zeitsynchronisierung
  (`pool.ntp.org`, in der Firmware festgelegt), und
- einem Hinweis zum Ändern der WLAN-Zugangsdaten.

Schließen Sie ihn mit **Schliessen**. Um die gespeicherten WLAN-Zugangsdaten
tatsächlich zurückzusetzen, folgen Sie
[Installation → WLAN-Zugangsdaten zurücksetzen](installation.md#10-wlan-zugangsdaten-zurücksetzen).

---

## 9. Speichern, Export und Import

- **Speichern** — ruft `POST /api/save` auf; die Schaltfläche zeigt kurz
  `Gespeichert!`. Bearbeitungen über das Eigenschaftsformular und durch Ziehen
  auf dem Canvas werden *bereits* automatisch gespeichert — jeder `PUT`-Aufruf
  persistiert im Flash. Ein explizites Speichern ist hauptsächlich nach
  wertbezogenen Aktualisierungen von außen sinnvoll
  (`POST /api/value/<name>` oder der WebSocket-Endpunkt), die nicht automatisch
  gespeichert werden.
- **Export** — lädt die vollständige Elementliste als JSON-Datei herunter
  (`esp32_display_config.json`).
- **Import** — wählen Sie eine zuvor exportierte JSON-Datei aus. Nach einer
  Bestätigung werden alle Elemente per `POST /api/import` ersetzt; fehlende
  System-Elemente werden automatisch neu erstellt.

---

## 10. Integrierter API-Tester

Unterhalb des Canvas listet die Seite die REST-Endpunkte des Geräts mit
„Ausprobieren"-Steuerelementen auf — Sie können eine Anfrage senden und die
Antwort sehen, ohne ein externes Werkzeug zu benötigen. Der allgemeine Bereich
(**Allgemeine API Endpoints**) umfasst `GET /api/elements`, `POST /api/elements`
und `POST /api/save`. Wenn ein Element ausgewählt ist, ergänzt ein
elementspezifischer Bereich `POST /api/value/<name>`,
`PUT /api/elements/<name>` und `DELETE /api/elements/<name>` für dieses Element.

Ein **ioBroker Blockly Tipp**-Kasten zeigt den genauen HTTP-POST, der zum
Übertragen eines Werts aus ioBroker benötigt wird.

![Integrierter API-Tester](../img/webui/03-api-tester.png)

Das vollständige Protokoll finden Sie in der [API-Referenz](api.md); für
fertige Heimautomatisierungs-Einrichtungen siehe den
[Integrationsleitfaden](integration.md).

---

## 11. Vollbildmodus

Die Schaltfläche **Vollbild** blendet den Header, die Erstellungsschaltflächen
und das Element-Panel aus und skaliert das Canvas auf die gesamte Fenstergröße —
nützlich, wenn der Browser selbst als Display dient. Eine Schaltfläche
**Zurueck** in der Ecke verlässt den Vollbildmodus wieder. Durch Anhängen von
`?fullscreen` an die URL (`http://192.168.1.42/?fullscreen`) öffnet sich die
Seite direkt im Vollbildmodus.
