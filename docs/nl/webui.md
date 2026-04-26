# Web UI-handleiding

[← Terug naar de Nederlandse handleiding](README.md)

## Inhoudsopgave

1. [De web UI openen](#1-de-web-ui-openen)
2. [Lay-out van het hoofdscherm](#2-lay-out-van-het-hoofdscherm)
3. [Elementenlijst](#3-elementenlijst)
4. [Livepreviewcanvas](#4-livepreviewcanvas)
5. [Een element toevoegen](#5-een-element-toevoegen)
6. [Een element bewerken](#6-een-element-bewerken)
7. [Overzicht van elementtypen](#7-overzicht-van-elementtypen)
8. [Systeemelementen](#8-systeemelementen)
9. [De configuratie opslaan](#9-de-configuratie-opslaan)
10. [Importeren en exporteren](#10-importeren-en-exporteren)
11. [Live updates via WebSocket](#11-live-updates-via-websocket)

---

## 1. De web UI openen

Nadat het apparaat verbinding heeft gemaakt met uw WiFi-netwerk, toont de OLED het
toegewezen IP-adres, bijvoorbeeld `192.168.1.42`. Open een moderne webbrowser op een
apparaat in hetzelfde netwerk en navigeer naar:

```
http://192.168.1.42/
```

De web UI wordt geladen vanuit PROGMEM (de firmware zelf) en is daardoor altijd gesynchroniseerd
met de geïnstalleerde firmwareversie. Er is geen internetverbinding vereist.

![Web UI-overzicht](../img/webui/01-overview.png)

---

## 2. Lay-out van het hoofdscherm

De pagina is verdeeld in vier gebieden:

- **Koptekst** — toont de firmwareversie (opgehaald via `GET /api/info`) en een
  verbindingsstatusindicator voor de WebSocket-verbinding met het apparaat.
- **Livepreviewcanvas** — een pixelnauwkeurige spiegel van de fysieke OLED op 3× schaal,
  in realtime bijgewerkt. Wat u in het canvas ziet, is precies wat de hardware momenteel weergeeft.
- **Elementenlijst** — een tabel met elk element op het scherm. Kolommen tonen de naam,
  het type, de positie (x, y) en de huidige waarde of status van het element. Klik op een
  rij om dat element te selecteren en te bewerken.
- **Actieknoppen** — Toevoegen (nieuw element aanmaken), Opslaan (huidige configuratie
  naar flash opslaan), Exporteren (JSON downloaden), Importeren (JSON uploaden) en
  Verwijderen (geselecteerd element verwijderen).

---

## 3. Elementenlijst

Elke rij in de elementenlijst vertegenwoordigt één `DisplayElement`:

| Kolom | Beschrijving |
|---|---|
| Naam | Unieke identificatiereeks (bijv. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line` of `wifi_icon` |
| Positie | x- en y-coördinaten in beeldschermpixels (oorsprong linksboven) |
| Waarde / Status | Huidige tekstwaarde voor tekstelementen; vulverhouding voor staafdiagrammen |

**Systeemelementen** (namen beginnend met `sys_`) worden weergegeven met een slotpictogram.
Ze kunnen niet permanent worden verwijderd — als ze via de API worden verwijderd, worden ze
automatisch opnieuw aangemaakt bij de volgende herstart door `ensureSystemElements()`. Alle
andere elementen zijn in eigendom van de gebruiker en kunnen vrij worden toegevoegd,
bewerkt of verwijderd.

---

## 4. Livepreviewcanvas

Het livepreviewcanvas geeft de OLED-inhoud in de browser weer op 3× schaal
(zodat een 128×64-scherm als een canvas van 384×192 px verschijnt). De firmware stuurt
framebuffer-updates naar de browser via de WebSocket-verbinding op `/ws` telkens wanneer
de scherminhoud verandert.

Omdat de renderingpijplijn identiek is aan die van de hardware, is het voorbeeld
pixelnauwkeurig — inclusief lettertypematen, vulniveau van staafdiagrammen en
overlapping van elementen. Er is geen gesimuleerde weergave los van het apparaat;
het voorbeeld wordt aangestuurd door live gegevens van de hardware.

Als de WebSocket-verbinding wegvalt (apparaat herstart, netwerkonderbreking), toont
het canvas een overlay "verbroken verbinding" en maakt het automatisch opnieuw verbinding.

---

## 5. Een element toevoegen

1. Klik op de knop **Toevoegen** in de actiebalk.
2. Er wordt een dialoogvenster geopend.

   ![Dialoogvenster element toevoegen](../img/webui/02-add-dialog.png)

3. Vul de vereiste velden in:
   - **Naam** — een unieke identificatiereeks. Letters, cijfers, koppeltekens en
     onderstrepingstekens zijn veilige keuzes. De naam wordt gebruikt als URL-padsegment
     in REST-aanroepen (`/api/elements/<naam>`, `/api/value/<naam>`).
   - **Type** — selecteer een van `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — linkerbovenhoek van het element in beeldschermpixels. (0, 0) is
     de linkerbovenhoek van het scherm.
   - **Typespecifieke velden** — verschijnen na het selecteren van het type (bijv.
     lettergrootte, breedte/hoogte, richting).
4. Klik op **Aanmaken**. Het element wordt naar `POST /api/elements` gestuurd, verschijnt
   direct in de elementenlijst en is zichtbaar op het livepreviewcanvas.

Het element wordt ook automatisch opgeslagen in LittleFS wanneer het via het dialoogvenster
wordt aangemaakt (de firmware roept `config.save()` aan bij `POST /api/elements`).

---

## 6. Een element bewerken

**Via het eigenschappenvenster:**

1. Klik op een elementrij in de elementenlijst om deze te selecteren.
2. Het eigenschappenvenster opent rechts (of in een modaal venster op smalle schermen).

   ![Elementbewerkingsvenster](../img/webui/03-element-editor.png)

3. Wijzig een eigenschapswaarde. Elke wijziging wordt onmiddellijk naar
   `PUT /api/elements/<naam>` gestuurd en weerspiegeld in het livepreviewcanvas
   zonder de pagina opnieuw te laden.

**Via slepen op het canvas:**

1. Klik op een element in het previewcanvas om het te selecteren.
2. Sleep het naar een nieuwe positie. De x/y-waarden in het eigenschappenvenster worden
   bijgewerkt terwijl u sleept, en de hardware-OLED wordt in realtime bijgewerkt.
3. Laat los om de nieuwe positie te bevestigen. De firmware slaat de wijziging
   automatisch op in LittleFS.

---

## 7. Overzicht van elementtypen

| Type | Doel |
|---|---|
| `text` | Een reeks weergeven met een van de vijf ingebouwde bitmaplettertypen |
| `bar` | Horizontale of verticale voortgangs-/niveaubalk |
| `rect` | Gevulde of omlijndrechthoek, optioneel met afgeronde hoeken |
| `line` | Horizontale of verticale lijn van vaste lengte |
| `wifi_icon` | Automatisch schakelend WiFi-signaalpictogram aangestuurd door live RSSI |

Zie [Elementreferentie](elements.md) voor de volledige eigenschappenlijst van elk type.

---

## 8. Systeemelementen

Systeemelementen worden automatisch aangemaakt bij de eerste opstart en opnieuw aangemaakt
als ze ontbreken. Hun namen zijn gereserveerd; gebruik ze niet opnieuw voor gebruikerselementen.

| Naam | Type | Standaardpositie | Beschrijving |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Huidig IP-adres van het apparaat |
| `sys_rssi` | `text` | x=0, y=12 | WiFi-signaalsterkte, bijv. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Verstreken tijd sinds de laatste herstart, bijv. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Huidige datum en tijd via NTP, opgemaakt met strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi-signaalsterkepictogram (4-balk glyph) |

Het element `sys_datetime` gebruikt de eigenschap `format` (standaard: `"%H:%M %d.%m."`)
om te bepalen hoe de datum en tijd worden weergegeven. U kunt de opmaak in het
eigenschappenvenster wijzigen met behulp van strftime-aanwijzingen, bijvoorbeeld:

- `"%H:%M"` — alleen uren en minuten
- `"%d.%m.%Y"` — dag/maand/jaar
- `"%a %H:%M"` — afgekorte weekdag + tijd

---

## 9. De configuratie opslaan

Wijzigingen via het **eigenschappenvenster** en **slepen** worden onmiddellijk via REST
naar de firmware gestuurd en worden van kracht op de hardware-OLED zonder enige
opslagactie. Ze worden echter ook automatisch opgeslagen in LittleFS door de firmware
bij elke `PUT`-aanroep.

Wijzigingen die rechtstreeks via **WebSocket** worden gepusht (bijv. vanuit een extern
script) werken de in-memory elementwaarden en het scherm in realtime bij, maar worden
**niet** automatisch opgeslagen naar flash. Roep `POST /api/save` aan (of klik op de
knop **Opslaan** in de web UI) na een reeks WebSocket-waarde-updates als u wilt dat
ze een herstart overleven.

De knop Opslaan in de web UI roept `POST /api/save` aan en toont een bevestiging zodra
de firmware reageert.

---

## 10. Importeren en exporteren

### Exporteren

Klik op **Exporteren** om de huidige elementenlijst als JSON-bestand te downloaden. Het
bestand bevat de volledige geserialiseerde toestand van elk element (inclusief systeemelementen).
Voorbeeld:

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

### Importeren

Klik op **Importeren** en selecteer een eerder geëxporteerd JSON-bestand. De
importbewerking roept `POST /api/import` aan, die:

1. Alle huidige elementen uit het geheugen verwijdert.
2. De elementen laadt vanuit de geüploade JSON.
3. `ensureSystemElements()` aanroept om ontbrekende systeemelementen opnieuw toe te voegen.
4. Het resultaat opslaat in LittleFS.

**Let op:** Importeren vervangt alle huidige elementen. Exporteer eerst als u een
back-up wilt maken. Systeemelementen worden altijd opnieuw aangemaakt, ook als ze
ontbreken in het importbestand, zodat het scherm functioneel blijft.

---

## 11. Live updates via WebSocket

De web UI onderhoudt een permanente WebSocket-verbinding met `ws://<ip>/ws`. Dit
zelfde eindpunt is beschikbaar voor externe toepassingen voor het pushen van waarden
met hoge frequentie zonder HTTP-overhead.

De browser gebruikt de WebSocket om:

- Live scherm-updates te ontvangen (pixelgegevens die vanuit het apparaat worden gepusht).
- Een verbindingsstatusindicator in de koptekst te tonen (groene stip = verbonden,
  rode stip = opnieuw verbinden).
- Optioneel elementupdates te verzenden vanuit het eigenschappenvenster wanneer
  latentie van belang is.

Externe code kan verbinding maken met hetzelfde WebSocket:

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Update element "temp" naar een nieuwe waarde
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update geaccepteerd");
  if (msg.error) console.error("Fout:", msg.error);
};
```

De firmware reageert op elk binnenkomend bericht met `{"ok":true}` bij succes of
`{"error":"<reden>"}` bij een fout. Zie [API-referentie — WebSocket](api.md#12-websocket)
voor het volledige berichtprotocol.
