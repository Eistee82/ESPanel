# Veelgestelde vragen / Probleemoplossing

[← Terug naar de Nederlandse handleiding](README.md)

---

## De web UI laadt niet / de pagina is leeg

De web UI is direct in de firmware ingebed (PROGMEM), dus een geslaagde firmware-flash
bevat hem altijd — `http://<ip>/` geeft nooit een `404` terug.

Als de pagina helemaal niet laadt:

1. Bevestig dat het apparaat op uw netwerk staat — het IP-adres is zichtbaar op de OLED.
   Ping het.
2. Zorg dat u `http://` gebruikt en niet `https://` — de firmware gebruikt uitsluitend
   gewoon HTTP.
3. Sommige browsers bewaren een oude pagina in de cache. Laad opnieuw met een cache-bypass
   (Ctrl+F5).

Als de pagina laadt maar het livepreviewcanvas zwart blijft, is het weergavesubsysteem
van de firmware mogelijk niet geïnitialiseerd — schakel het apparaat uit en weer in.

---

## Het scherm blijft leeg na het flashen

Mogelijke oorzaken:

1. **Verkeerde PlatformIO-omgeving** — controleer of de omgeving die u heeft gebouwd
   overeenkomt met uw hardware. Elke omgeving stelt het weergavestuurprogramma en
   pionnummers in via build flags. Zie de [tabel met ondersteunde boards](installation.md#2-ondersteunde-boards).

2. **Pinniet-overeenkomst op een generiek board** — als u een kale ESP32 gebruikt met
   een externe OLED, controleer dan of uw SDA- en SCL-bedrading overeenkomt met de
   waarden `PIN_SDA` / `PIN_SCL` in `platformio.ini` voor uw gekozen omgeving.

3. **Heltec-boards (V2 / V3)** — de Heltec OLED vereist een hardwarereset-puls en
   Vext-inschakeling voordat het reageert. Beide worden automatisch door de firmware
   afgehandeld voor alle `heltec-*`-omgevingen — er is geen gebruikersactie nodig.
   Als u een aangepaste omgeving voor een Heltec-board gebruikt, zorg er dan voor dat
   `BOARD_HELTEC_WIFI_KIT_32_V2` of `BOARD_HELTEC_WIFI_KIT_32_V3` is gedefinieerd
   in uw build flags zodat de firmware de juiste opstartreeks toepast.

---

## WiFi maakt nooit verbinding / de captive portal verschijnt niet

1. Maak verbinding met het open WiFi-toegangspunt `ESP32-Display` via een telefoon of
   laptop.
2. Als de captive portal niet automatisch verschijnt, open dan een browser en ga naar
   `http://192.168.4.1`.
3. Selecteer **Configure WiFi**, kies uw netwerk, voer het wachtwoord in en sla op.

Als de portal al is gesloten met onjuiste inloggegevens, blijft het apparaat proberen
verbinding te maken en opent het de portal niet opnieuw uit zichzelf. Om de opgeslagen
inloggegevens te resetten, wist u de flash en flasht u opnieuw:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Een op een knop geactiveerde reset (houd BOOT/FLASH 3 s ingedrukt bij inschakeling)
is gepland voor een toekomstige firmwarerelease.

---

## Een element dat ik heb aangemaakt verdwijnt na een herstart van het apparaat

Wijzigingen gepusht via **WebSocket** of **`POST /api/value/<name>`** werken het scherm
in realtime bij, maar worden niet automatisch opgeslagen naar flash. Roep
`POST /api/save` aan (of klik op de knop **Opslaan** in de web UI) om de huidige staat
te bewaren:

```bash
curl -X POST http://192.168.1.42/api/save
```

Wijzigingen via `POST /api/elements`, `PUT /api/elements/<name>` en
`DELETE /api/elements/<name>` worden automatisch opgeslagen in LittleFS — er is geen
expliciete opslagaanroep nodig voor deze bewerkingen.

---

## Hoeveel elementen kan ik toevoegen?

De firmware legt een limiet op van **20 elementen** (`MAX_ELEMENTS` gedefinieerd in
`include/config_manager.h`). Dit omvat systeemelementen (waarvan er standaard 5 zijn).
U kunt dus tot **15 gebruikersgedefinieerde elementen** toevoegen naast de standaard
systeemelementen.

Als `POST /api/elements` **507 Insufficient Storage** retourneert, is de limiet bereikt.
Verwijder een bestaand element voordat u een nieuw element toevoegt.

---

## Kan ik een 128×32-, 64×48- of SPI-aangesloten scherm gebruiken?

Ja. Selecteer de geschikte PlatformIO-omgeving voor uw scherm:

| Scherm | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Zie de volledige [tabel met ondersteunde boards](installation.md#2-ondersteunde-boards)
voor alle 14 omgevingen en hun pinoewijzingen.

---

## Kan ik een kleur-TFT- of e-paperscherm gebruiken?

Momenteel niet. De firmware gebruikt de monochrome 1-bpp-framebuffer van U8g2; kleurschermen
vereisen een fundamenteel ander pixelformaat en kleurruimtemodel. E-papierondersteuning
is ook momenteel niet geïmplementeerd vanwege de andere vereisten voor de vernieuwingscyclus.

Ondersteuning voor aanvullende schermtechnologieën wordt bijgehouden als toekomstig werk.
PR's zijn welkom — zie [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Welke taal is de master / gezaghebbende documentatie?

**Engels** (`docs/en/`) is de master. Alle andere taalversies in `docs/<lang>/` zijn
vertaald vanuit het Engels en worden waar mogelijk gesynchroniseerd gehouden. Als u
een discrepantie vindt tussen een vertaling en de Engelse versie, is de Engelse versie
correct.

Bijdragen om documentatie in andere talen te vertalen of bij te werken zijn welkom als
pull requests.

---

## Hoe vind ik het IP-adres van het apparaat na de eerste opstart?

Nadat de captive-portal-instelling is voltooid, start het apparaat opnieuw op, maakt
verbinding met uw WiFi-netwerk en toont het toegewezen IP-adres op de OLED (weergegeven
door het systeemelement `sys_ip` linksboven op het scherm, bijv. `192.168.1.42`).

Open `http://<dat-ip>/` in een browser op hetzelfde netwerk om de web UI te bereiken.

Als de OLED beschadigd is of niet weergeeft, kunt u het IP-adres van het apparaat vinden
via de DHCP-clienttabel van uw router — zoek naar een apparaat met de naam `ESP32-Display`
of met het MAC-adresprefix van Espressif Systems.

---

## De WebSocket-verbinding blijft verbreken

De WebSocket-handler van de firmware roept `ws.cleanupClients()` aan bij elke lus-
iteratie om verouderde verbindingen vrij te geven. Als u updates zeer snel pusht vanuit
een extern script (bijv. sneller dan ~10 Hz), probeer dan het volgende:

- Meerdere eigenschapsupdates samenvoegen in één JSON-bericht in plaats van afzonderlijke
  berichten voor elke eigenschap te verzenden.
- Een korte vertraging toevoegen tussen berichten (minstens 50–100 ms per bericht vanuit
  één client).
- De REST API (`POST /api/value/<name>`) gebruiken in plaats van WebSocket voor
  niet-frequente updates — dit voegt per aanroep iets meer overhead toe, maar is
  toleranter voor stootgewijs verkeer.

---

## Waar kan ik een fout melden of een functie aanvragen?

Open een issue op de GitHub-repository:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Voor beveiligingsproblemen leest u eerst [SECURITY.md](../../SECURITY.md) voordat u
openbaar publiceert.
