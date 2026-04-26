# Leitfaden zur Web-Oberfläche

[← Zurück zum Benutzerhandbuch](README.md)

## Inhaltsverzeichnis

1. [Web-Oberfläche öffnen](#1-web-oberfläche-öffnen)
2. [Hauptansicht](#2-hauptansicht)
3. [Elementliste](#3-elementliste)
4. [Live-Vorschau](#4-live-vorschau)
5. [Element hinzufügen](#5-element-hinzufügen)
6. [Element bearbeiten](#6-element-bearbeiten)
7. [Elementtypen — Übersicht](#7-elementtypen--übersicht)
8. [System-Elemente](#8-system-elemente)
9. [Konfiguration speichern](#9-konfiguration-speichern)
10. [Import und Export](#10-import-und-export)
11. [Live-Aktualisierungen über WebSocket](#11-live-aktualisierungen-über-websocket)

---

## 1. Web-Oberfläche öffnen

Nachdem das Gerät Ihrem WLAN-Netzwerk beigetreten ist, zeigt das OLED die
zugewiesene IP-Adresse an, zum Beispiel `192.168.1.42`. Öffnen Sie einen
modernen Webbrowser auf einem Gerät im selben Netzwerk und navigieren zu:

```
http://192.168.1.42/
```

Die Web-Oberfläche wird aus dem PROGMEM (der Firmware selbst) bereitgestellt
und ist daher stets mit der installierten Firmware-Version synchron.
Eine Internetverbindung ist nicht erforderlich.

![Web-Oberfläche — Übersicht](../img/webui/01-overview.png)

---

## 2. Hauptansicht

Die Seite ist in vier Bereiche unterteilt:

- **Header** — zeigt die Firmware-Version (abgerufen von `GET /api/info`) und
  einen Verbindungsstatusindikator für den WebSocket-Link zum Gerät.
- **Live-Vorschau** — ein pixelgenaues, 3-fach skaliertes Spiegelbild des
  physischen OLEDs, in Echtzeit aktualisiert. Was Sie in der Vorschau sehen,
  ist exakt das, was die Hardware aktuell anzeigt.
- **Elementliste** — eine Tabelle mit allen Elementen auf dem Display. Die
  Spalten zeigen den Elementnamen, den Typ, die Position (x, y) sowie den
  aktuellen Wert oder Status. Klicken Sie auf eine Zeile, um das jeweilige
  Element auszuwählen und zu bearbeiten.
- **Aktionsschaltflächen** — Hinzufügen (neues Element erstellen), Speichern
  (aktuelle Konfiguration in den Flash schreiben), Exportieren (JSON
  herunterladen), Importieren (JSON hochladen) und Löschen (ausgewähltes
  Element entfernen).

---

## 3. Elementliste

Jede Zeile in der Elementliste repräsentiert ein `DisplayElement`:

| Spalte | Beschreibung |
|---|---|
| Name | Eindeutige Bezeichner-Zeichenkette (z. B. `temp`, `sys_ip`) |
| Typ | `text`, `bar`, `rect`, `line` oder `wifi_icon` |
| Position | x- und y-Koordinaten in Display-Pixeln (Ursprung oben links) |
| Wert / Status | Aktueller Textwert für Text-Elemente; Füllverhältnis für Balken |

**System-Elemente** (Namen mit Präfix `sys_`) werden mit einem Schloss-Symbol
angezeigt. Sie können nicht dauerhaft gelöscht werden — falls sie über die API
entfernt werden, werden sie beim nächsten Neustart automatisch durch
`ensureSystemElements()` neu erstellt. Alle anderen Elemente gehören dem Benutzer
und können frei hinzugefügt, bearbeitet oder entfernt werden.

---

## 4. Live-Vorschau

Die Live-Vorschau stellt den OLED-Inhalt im Browser in 3-facher Vergrößerung
dar (ein 128×64-Display erscheint als 384×192-Pixel-Canvas). Die Firmware
überträgt Framebuffer-Aktualisierungen über die WebSocket-Verbindung an `/ws`
an den Browser, sobald sich der Displayinhalt ändert.

Da die Rendering-Pipeline identisch mit der Hardware ist, ist die Vorschau
pixelgenau — einschließlich Schriftmetriken, Balken-Füllstand und
Elementüberlappungen. Es gibt kein separates simuliertes Rendering losgelöst
vom Gerät; die Vorschau wird durch Live-Daten der Hardware angetrieben.

Wenn die WebSocket-Verbindung abbricht (Gerätenneustart, Netzwerkunterbrechung),
zeigt die Vorschau einen „Getrennt"-Hinweis und stellt die Verbindung automatisch
wieder her.

---

## 5. Element hinzufügen

1. Klicken Sie auf die Schaltfläche **Hinzufügen** in der Aktionsleiste.
2. Ein Dialog öffnet sich.

   ![Element-Hinzufügen-Dialog](../img/webui/02-add-dialog.png)

3. Füllen Sie die erforderlichen Felder aus:
   - **Name** — eine eindeutige Bezeichner-Zeichenkette. Buchstaben, Ziffern,
     Bindestriche und Unterstriche sind sichere Wahlmöglichkeiten. Der Name
     wird als URL-Pfadsegment in REST-Aufrufen verwendet
     (`/api/elements/<name>`, `/api/value/<name>`).
   - **Typ** — wählen Sie einen der Typen `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — obere linke Ecke des Elements in Display-Pixeln. (0, 0) ist
     die obere linke Ecke des Displays.
   - **Typspezifische Felder** — erscheinen nach Auswahl des Typs (z. B.
     Schriftgröße, Breite/Höhe, Richtung).
4. Klicken Sie auf **Erstellen**. Das Element wird an `POST /api/elements`
   gesendet, erscheint sofort in der Elementliste und ist in der Live-Vorschau
   sichtbar.

Das Element wird beim Erstellen über den Dialog auch automatisch in LittleFS
gespeichert (die Firmware ruft `config.save()` bei `POST /api/elements` auf).

---

## 6. Element bearbeiten

**Über das Eigenschaften-Panel:**

1. Klicken Sie auf eine Elementzeile in der Elementliste, um sie auszuwählen.
2. Das Eigenschaften-Panel öffnet sich rechts (oder in einem Modal auf
   schmalen Bildschirmen).

   ![Element-Editor-Panel](../img/webui/03-element-editor.png)

3. Ändern Sie einen Eigenschaftswert. Jede Änderung wird sofort an
   `PUT /api/elements/<name>` gesendet und in der Live-Vorschau
   reflektiert — ohne Seitenneuladen.

**Per Drag-and-Drop auf der Vorschau:**

1. Klicken Sie auf ein Element in der Live-Vorschau, um es auszuwählen.
2. Ziehen Sie es an eine neue Position. Die x/y-Werte im Eigenschaften-Panel
   aktualisieren sich während des Ziehens, und das Hardware-OLED aktualisiert
   sich in Echtzeit.
3. Lassen Sie die Maustaste los, um die neue Position zu bestätigen. Die
   Firmware speichert die Änderung automatisch in LittleFS.

---

## 7. Elementtypen — Übersicht

| Typ | Zweck |
|---|---|
| `text` | Zeichenkette mit einer von fünf integrierten Bitmap-Schriftarten rendern |
| `bar` | Horizontaler oder vertikaler Fortschritts-/Pegelbalken |
| `rect` | Gefülltes oder umrandetes Rechteck, optional mit abgerundeten Ecken |
| `line` | Horizontale oder vertikale Linie fester Länge |
| `wifi_icon` | Automatisch skalierendes WLAN-Signal-Symbol, gesteuert durch Live-RSSI |

Die vollständige Eigenschaftsliste jedes Typs finden Sie in der
[Element-Referenz](elements.md).

---

## 8. System-Elemente

System-Elemente werden beim ersten Start automatisch erstellt und bei Fehlen
neu erstellt. Ihre Namen sind reserviert; verwenden Sie sie nicht für
Benutzerelemente.

| Name | Typ | Standardposition | Beschreibung |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Aktuelle IP-Adresse des Geräts |
| `sys_rssi` | `text` | x=0, y=12 | WLAN-Signalstärke, z. B. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Zeit seit dem letzten Neustart, z. B. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Aktuelles Datum und Uhrzeit via NTP, formatiert mit strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WLAN-Signalstärke-Symbol (4-Balken-Glyphe) |

Das Element `sys_datetime` nutzt die Eigenschaft `format`
(Standard: `"%H:%M %d.%m."`) um Datum und Uhrzeit darzustellen. Sie können
das Format im Eigenschaften-Panel mit beliebigen strftime-Direktiven ändern,
zum Beispiel:

- `"%H:%M"` — nur Stunden und Minuten
- `"%d.%m.%Y"` — Tag/Monat/Jahr
- `"%a %H:%M"` — abgekürzter Wochentag + Uhrzeit

---

## 9. Konfiguration speichern

Änderungen über das **Eigenschaften-Panel** und per **Drag-and-Drop** werden
sofort über REST an die Firmware gesendet und wirken sich ohne Speicheraktion
auf das Hardware-OLED aus. Sie werden außerdem automatisch von der Firmware
bei jedem `PUT`-Aufruf in LittleFS gespeichert.

Änderungen, die direkt über **WebSocket** übertragen werden (z. B. von einem
externen Skript), aktualisieren die Elementwerte im Arbeitsspeicher und das
Display in Echtzeit, werden aber **nicht** automatisch im Flash gespeichert.
Rufen Sie `POST /api/save` auf (oder klicken Sie auf die Schaltfläche
**Speichern** in der Web-Oberfläche), nachdem Sie mehrere WebSocket-Wertaktualisierungen
vorgenommen haben, damit diese einen Neustart überstehen.

Die Speichern-Schaltfläche in der Web-Oberfläche ruft `POST /api/save` auf
und zeigt eine Bestätigung an, sobald die Firmware antwortet.

---

## 10. Import und Export

### Export

Klicken Sie auf **Exportieren**, um die aktuelle Elementliste als JSON-Datei
herunterzuladen. Die Datei enthält den vollständig serialisierten Zustand
aller Elemente (einschließlich System-Elemente). Beispiel:

```json
[
  {
    "name": "sys_ip",
    "type": "text",
    "x": 0,
    "y": 0,
    "visible": true,
    "isSystem": true,
    "fontSize": "small",
    "value": "192.168.1.42",
    "align": "left"
  },
  {
    "name": "temp",
    "type": "text",
    "x": 0,
    "y": 50,
    "visible": true,
    "isSystem": false,
    "fontSize": "medium",
    "value": "21.5 °C",
    "align": "left"
  }
]
```

### Import

Klicken Sie auf **Importieren** und wählen Sie eine zuvor exportierte
JSON-Datei aus. Der Importvorgang ruft `POST /api/import` auf, der:

1. Alle aktuellen Elemente aus dem Arbeitsspeicher löscht.
2. Die Elemente aus der hochgeladenen JSON-Datei lädt.
3. `ensureSystemElements()` aufruft, um fehlende System-Elemente neu hinzuzufügen.
4. Das Ergebnis in LittleFS speichert.

**Achtung:** Der Import ersetzt alle aktuellen Elemente. Exportieren Sie
zuerst, wenn Sie eine Sicherungskopie möchten. System-Elemente werden stets
neu erstellt, auch wenn sie in der Import-Datei fehlen — das Display bleibt
damit funktionsfähig.

---

## 11. Live-Aktualisierungen über WebSocket

Die Web-Oberfläche unterhält eine dauerhafte WebSocket-Verbindung zu
`ws://<ip>/ws`. Derselbe Endpunkt steht externen Anwendungen für
hochfrequente Wertübertragungen ohne HTTP-Overhead zur Verfügung.

Der Browser nutzt den WebSocket um:

- Live-Display-Aktualisierungen zu empfangen (Pixeldaten, die vom Gerät
  übertragen werden).
- Einen Verbindungsstatusindikator im Header anzuzeigen (grüner Punkt =
  verbunden, roter Punkt = Wiederverbindung läuft).
- Optional Element-Aktualisierungen vom Eigenschaften-Panel zu senden, wenn
  Latenz eine Rolle spielt.

Externer Code kann sich mit demselben WebSocket verbinden:

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Element "temp" auf einen neuen Wert setzen
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update accepted");
  if (msg.error) console.error("Error:", msg.error);
};
```

Die Firmware antwortet auf jede eingehende Nachricht mit `{"ok":true}` bei
Erfolg oder `{"error":"<Grund>"}` bei Fehler. Das vollständige
Nachrichtenprotokoll finden Sie unter
[API-Referenz — WebSocket](api.md#12-websocket).
