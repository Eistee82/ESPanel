# Web UI-handleiding

[← Terug naar de Nederlandse handleiding](README.md)

> De webinterface zelf is in het Duits. Deze handleiding geeft bij elk bedieningselement
> het Duitse label plus de betekenis ervan, zodat de UI bruikbaar is ongeacht de taal
> die u leest.

## Inhoudsopgave

1. [De web UI openen](#1-de-web-ui-openen)
2. [Schermindeling](#2-schermindeling)
3. [Livepreviewcanvas](#3-livepreviewcanvas)
4. [Een element toevoegen](#4-een-element-toevoegen)
5. [Een element selecteren en bewerken](#5-een-element-selecteren-en-bewerken)
6. [Elementtypen](#6-elementtypen)
7. [Systeemelementen](#7-systeemelementen)
8. [Het instellingendialoogvenster](#8-het-instellingendialoogvenster)
9. [Opslaan, exporteren en importeren](#9-opslaan-exporteren-en-importeren)
10. [Ingebouwde API-tester](#10-ingebouwde-api-tester)
11. [Volledig-schermmodus](#11-volledig-schermmodus)

---

## 1. De web UI openen

Nadat het apparaat verbinding heeft gemaakt met uw WiFi-netwerk, toont de OLED het
IP-adres, bijvoorbeeld `192.168.1.42`. Open een browser op een apparaat in hetzelfde
netwerk en navigeer naar:

```
http://192.168.1.42/
```

De pagina is in de firmware zelf ingebed (PROGMEM), zodat die altijd overeenkomt met
de geïnstalleerde firmwareversie en geen internetverbinding vereist.

![Web UI-overzicht](../img/webui/01-overview.png)

---

## 2. Schermindeling

De pagina bestaat uit drie gebieden:

- **Koptekst** — de titel `ESP32 Display Controller` met de firmwareversie en de boardnaam
  ernaast (bijv. `v1.0.0 / heltec-wifi-kit-32-v3`), gevolgd door vijf knoppen:
  **Vollbild** (volledig scherm), **Export**, **Import**, **Einstellungen** (instellingen)
  en **Speichern** (opslaan).
- **Canvaspaneel** (midden) — het livepreview, de vijf knoppen voor het aanmaken van
  elementen daaronder, en de ingebouwde API-tester eronder.
- **Elementenpaneel** (rechts, met het opschrift **Element**) — een keuzelijst om een
  element te kiezen en het eigenschappenformulier voor het geselecteerde element.

---

## 3. Livepreviewcanvas

Het canvas spiegelt de OLED op 4× schaal (een scherm van 128×64 wordt weergegeven als
512×256 px). De browser raadpleegt `GET /api/display` ongeveer twee keer per seconde en
hertekent het canvas, zodat de preview de hardware binnen ongeveer een halve seconde
volgt. Pixels worden cyaan op zwart weergegeven — dezelfde inhoud als de fysieke OLED.

U kunt rechtstreeks op het canvas werken:

- **Klik** op een element om het te selecteren — een rode omtrek markeert de selectie.
- **Sleep** een geselecteerd element om het te verplaatsen. Bij loslaten wordt de nieuwe
  positie naar het apparaat gestuurd met `PUT /api/elements/<name>` en opgeslagen in flash.
- **Klik op een leeg gebied** om de selectie op te heffen.

![Livepreviewcanvas](../img/webui/04-canvas-preview.png)

---

## 4. Een element toevoegen

Vijf knoppen onder het canvas maken elementen aan, één per type:

| Knop | Maakt aan |
|---|---|
| **+ Text** | een tekstelement |
| **+ Balken** | een balkenelement |
| **+ Rechteck** | een rechthoekelement |
| **+ Linie** | een lijnelement |
| **+ WiFi Icon** | een WiFi-signaalpictogramelement |

Klik op een knop; de browser vraagt om een naam (`Name des Elements:`). Voer een unieke
naam in en bevestig. Het element wordt aangemaakt via `POST /api/elements` met
standaardeigenschappen, opgeslagen in flash, op positie (10, 10) geplaatst en direct
geselecteerd zodat u het kunt bewerken.

Elementnamen moeten uniek zijn — een naam opnieuw gebruiken toont een fout. De firmware
houdt maximaal 20 elementen bij, inclusief de 5 systeemelementen.

---

## 5. Een element selecteren en bewerken

Selecteer een element op een van de twee manieren:

- kies het in de keuzelijst **Element** bovenaan het rechterpaneel, of
- klik erop op het canvas.

Het eigenschappenformulier verschijnt vervolgens:

- **Name**, **Typ** (type) — alleen-lezen.
- **X**, **Y** — positie in beeldschermpixels; (0, 0) is de linkerbovenhoek.
- **Sichtbar** (zichtbaar) — verberg het element zonder het te verwijderen door het
  vinkje te verwijderen.
- **Typespecifieke velden** — zie [sectie 6](#6-elementtypen).
- **Loeschen** (verwijderen) — verwijdert het element na een bevestigingsvraag.

Elke wijziging wordt direct verzonden als `PUT /api/elements/<name>` en opgeslagen in
flash; het canvas weerspiegelt de wijziging bij de volgende polling. Er is geen
afzonderlijke stap "toepassen".

![Eigenschappenformulier voor elementen](../img/webui/02-element-editor.png)

---

## 6. Elementtypen

Het eigenschappenformulier toont verschillende velden afhankelijk van het elementtype:

| Type | Velden in het eigenschappenformulier (Duits label — betekenis) |
|---|---|
| `text` | **Schriftgroesse** (lettergrootte: tiny / small / medium / large / xlarge), **Ausrichtung** (uitlijning: Links / Mitte / Rechts), **Wert** (de tekstwaarde), **Datumsformat** (strftime-opmaak — zichtbaar voor `sys_datetime`) |
| `bar` | **Breite** (breedte), **Hoehe** (hoogte), **Richtung** (richting: horizontal / vertical), **Wert (0-1)** (vulniveau) |
| `rect` | **Breite** (breedte), **Hoehe** (hoogte), **Gefuellt** (gevuld), **Eckenradius** (hoekradius) |
| `line` | **Laenge** (lengte), **Richtung** (richting) |
| `wifi_icon` | **Breite** (breedte), **Hoehe** (hoogte) |

Zie de [Elementreferentie](elements.md) voor elke eigenschap, de standaardwaarde en de
toegestane waarden.

---

## 7. Systeemelementen

Systeemelementen worden automatisch aangemaakt bij de eerste opstart en opnieuw
aangemaakt als ze ontbreken. Hun namen zijn gereserveerd; gebruik ze niet voor
gebruikerselementen.

| Naam | Type | Standaardpositie | Beschrijving |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Huidig IP-adres van het apparaat |
| `sys_rssi` | `text` | x=0, y=12 | WiFi-signaalsterkte, bijv. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Verstreken tijd sinds de laatste herstart, bijv. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Huidige datum en tijd via NTP, opgemaakt met strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | WiFi-signaalsterkepictogram |

Het element `sys_datetime` gebruikt de eigenschap `format` (standaard: `"%H:%M %d.%m."`)
om te bepalen hoe de datum en tijd worden weergegeven. U kunt de opmaak in het
eigenschappenformulier (veld **Datumsformat**) wijzigen met behulp van strftime-aanwijzingen,
bijvoorbeeld:

- `"%H:%M"` — alleen uren en minuten
- `"%d.%m.%Y"` — dag/maand/jaar
- `"%a %H:%M"` — afgekorte weekdag + tijd

Systeemelementen verschijnen in de keuzelijst **Element** met het achtervoegsel `(System)`.
Ze kunnen worden verplaatst of verborgen, maar als ze worden verwijderd worden ze bij de
volgende herstart op hun standaardposities opnieuw aangemaakt.

---

## 8. Het instellingendialoogvenster

De knop **Einstellungen** opent een klein dialoogvenster met:

- de **NTP-server** die wordt gebruikt voor tijdsynchronisatie (`pool.ntp.org`, vast in
  de firmware), en
- een opmerking over het wijzigen van de WiFi-inloggegevens.

Sluit het met **Schliessen**. Om de opgeslagen WiFi-inloggegevens daadwerkelijk te
resetten, volgt u [Installatie → WiFi-inloggegevens resetten](installation.md#10-wifi-inloggegevens-resetten).

---

## 9. Opslaan, exporteren en importeren

- **Speichern** (opslaan) — roept `POST /api/save` aan; de knop toont kort
  `Gespeichert!`. Wijzigingen via het eigenschappenformulier en door slepen op het canvas
  worden *al* automatisch opgeslagen — elke `PUT` slaat op in flash. Een expliciete
  opslagactie is vooral handig na waarde-only-updates die van buiten worden gepusht
  (`POST /api/value/<name>` of het WebSocket-eindpunt), die niet automatisch opslaan.
- **Export** — downloadt de volledige elementenlijst als een JSON-bestand
  (`esp32_display_config.json`).
- **Import** — kies een eerder geëxporteerd JSON-bestand. Na een bevestiging worden alle
  elementen vervangen via `POST /api/import`; ontbrekende systeemelementen worden
  automatisch opnieuw aangemaakt.

---

## 10. Ingebouwde API-tester

Onder het canvas toont de pagina de REST-eindpunten van het apparaat met live
"probeer het"-bedieningselementen — u kunt een verzoek verzenden en de reactie bekijken
zonder een extern hulpmiddel. Het algemene gedeelte (**Allgemeine API Endpoints**) dekt
`GET /api/elements`, `POST /api/elements` en `POST /api/save`. Wanneer een element is
geselecteerd, voegt een elementspecifiek gedeelte `POST /api/value/<name>`,
`PUT /api/elements/<name>` en `DELETE /api/elements/<name>` toe voor dat element.

Een **ioBroker Blockly Tipp**-vak toont de exacte HTTP POST die nodig is om een waarde
vanuit ioBroker door te sturen.

![Ingebouwde API-tester](../img/webui/03-api-tester.png)

Zie de [API-referentie](api.md) voor het volledige protocol; voor kant-en-klare
domotica-integraties zie de [Integratiegids](integration.md).

---

## 11. Volledig-schermmodus

De knop **Vollbild** verbergt de koptekst, de aanmaakknoppen en het elementenpaneel, en
schaalt het canvas zodat het het venster vult — handig wanneer de browser zelf als
scherm fungeert. Een knop **Zurueck** (terug) in de hoek verlaat de volledig-schermmodus.
Door `?fullscreen` toe te voegen aan de URL
(`http://192.168.1.42/?fullscreen`) wordt de pagina direct in volledig scherm geopend.
