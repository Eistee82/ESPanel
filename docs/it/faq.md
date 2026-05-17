# FAQ / Risoluzione dei problemi

[← Torna al manuale italiano](README.md)

---

## L'interfaccia web non si carica / la pagina è bianca

L'interfaccia web è incorporata direttamente nel firmware (PROGMEM), quindi un
flash del firmware riuscito la include sempre — `http://<ip>/` non restituisce
mai un `404`.

Se la pagina non si carica affatto:

1. Verificare che il dispositivo sia sulla rete — il suo IP è mostrato sull'OLED. Eseguire un ping.
2. Assicurarsi di usare `http://` e non `https://` — il firmware serve solo
   HTTP semplice.
3. Alcuni browser memorizzano nella cache una vecchia pagina. Ricaricare con
   bypass della cache (Ctrl+F5).

Se la pagina si carica ma il canvas dell'anteprima in tempo reale rimane nero,
il sottosistema di visualizzazione del firmware potrebbe non essersi
inizializzato — spegnere e riaccendere il dispositivo.

---

## Il display rimane vuoto dopo il flashing

Possibili cause:

1. **Ambiente PlatformIO errato** — verificare che l'env compilato corrisponda
   al proprio hardware. Ogni env imposta il driver del display e i numeri dei
   pin tramite flag di compilazione. Vedere la
   [tabella delle schede supportate](installation.md#2-schede-supportate).

2. **Mancata corrispondenza dei pin su una scheda generica** — se si utilizza
   un ESP32 generico con un OLED esterno, verificare che il cablaggio SDA e
   SCL corrisponda ai valori `PIN_SDA` / `PIN_SCL` in `platformio.ini` per
   l'env scelto.

3. **Schede Heltec (V2 / V3)** — l'OLED Heltec richiede un impulso di reset
   hardware e l'abilitazione dell'alimentazione Vext prima di rispondere.
   Entrambi vengono gestiti automaticamente dal firmware per tutti gli ambienti
   `heltec-*` — non è richiesta alcuna azione da parte dell'utente. Se si
   utilizza un env personalizzato per una scheda Heltec, assicurarsi che
   `BOARD_HELTEC_WIFI_KIT_32_V2` o `BOARD_HELTEC_WIFI_KIT_32_V3` sia definito
   nei flag di compilazione in modo che il firmware applichi la corretta
   sequenza di avvio.

---

## Il WiFi non si connette mai / il captive portal non appare

1. Connettersi all'AP WiFi aperto `ESP32-Display` da un telefono o laptop.
2. Se il captive portal non si apre automaticamente, aprire un browser e
   andare su `http://192.168.4.1`.
3. Selezionare **Configure WiFi**, scegliere la propria rete, inserire la
   password e salvare.

Se il portale è già stato chiuso con credenziali errate, il dispositivo
continuerà a tentare di connettersi e non riaprirà il portale da solo. Per
reimpostare le credenziali memorizzate, cancellare il flash e ri-flashare:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Un ripristino tramite pulsante (tenere premuto BOOT/FLASH per 3 s
all'accensione) è pianificato per una futura release del firmware.

---

## Un elemento che ho creato scompare dopo il riavvio del dispositivo

Le modifiche inviate tramite **WebSocket** o **`POST /api/value/<name>`**
aggiornano il display in tempo reale ma non vengono salvate automaticamente
nel flash. Chiamare `POST /api/save` (o fare clic sul pulsante **Save**
nell'interfaccia web) per persistere lo stato corrente:

```bash
curl -X POST http://192.168.1.42/api/save
```

Le modifiche apportate tramite `POST /api/elements`,
`PUT /api/elements/<name>` e `DELETE /api/elements/<name>` vengono salvate
automaticamente in LittleFS — non è necessaria alcuna chiamata di salvataggio
esplicita per queste operazioni.

---

## Quanti elementi posso aggiungere?

Il firmware applica un limite di **20 elementi** (`MAX_ELEMENTS` definito in
`include/config_manager.h`). Questo include gli elementi di sistema (di cui ce
ne sono 5 per impostazione predefinita). È quindi possibile aggiungere fino a
**15 elementi definiti dall'utente** accanto agli elementi di sistema
predefiniti.

Se `POST /api/elements` restituisce **507 Insufficient Storage**, il limite è
stato raggiunto. Eliminare un elemento esistente prima di aggiungerne uno
nuovo.

---

## Posso usare un display 128×32, 64×48 o con connessione SPI?

Sì. Selezionare l'ambiente PlatformIO appropriato per il proprio display:

| Display | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Vedere la [tabella completa delle schede supportate](installation.md#2-schede-supportate)
per tutti i 14 ambienti e le loro assegnazioni dei pin.

---

## Posso usare un display TFT a colori o E-Paper?

Non al momento. Il firmware utilizza il framebuffer monocromatico a 1 bpp di
U8g2; i display a colori richiedono un formato pixel e un modello di spazio
colore fondamentalmente diversi. Il supporto E-Paper non è attualmente
implementato nemmeno a causa dei diversi requisiti del ciclo di aggiornamento.

Il supporto per tecnologie di display aggiuntive è monitorato come lavoro
futuro. Le PR sono benvenute — vedere
[CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Quale lingua è la documentazione principale / autorevole?

**English** (`docs/en/`) è la versione principale. Tutte le altre versioni
linguistiche in `docs/<lang>/` sono tradotte dall'inglese e mantenute
sincronizzate ove possibile. Se si riscontra una discrepanza tra una
traduzione e la versione inglese, la versione inglese è quella corretta.

I contributi per tradurre o aggiornare la documentazione in altre lingue sono
benvenuti come pull request.

---

## Come trovo l'indirizzo IP del dispositivo dopo il primo avvio?

Al termine della configurazione tramite captive portal, il dispositivo si
riavvia, si connette alla rete WiFi e visualizza il suo indirizzo IP assegnato
sull'OLED (visualizzato dall'elemento di sistema `sys_ip` in alto a sinistra
dello schermo, ad es. `192.168.1.42`).

Aprire `http://<quell-ip>/` in un browser sulla stessa rete per raggiungere
l'interfaccia web.

Se l'OLED è danneggiato o non funziona, è possibile trovare l'IP del
dispositivo tramite la tabella dei client DHCP del router — cercare un
dispositivo denominato `ESP32-Display` o con il prefisso MAC di Espressif
Systems.

---

## La connessione WebSocket continua a cadere

Il gestore WebSocket del firmware chiama `ws.cleanupClients()` ad ogni
iterazione del loop per rilasciare le connessioni obsolete. Se si inviano
aggiornamenti molto rapidamente da uno script esterno (ad es. più velocemente
di ~10 Hz), provare a:

- Raggruppare più aggiornamenti di proprietà in un singolo messaggio JSON
  invece di inviare messaggi separati per ogni proprietà.
- Aggiungere un breve ritardo tra i messaggi (almeno 50–100 ms per messaggio
  da un singolo client).
- Utilizzare l'API REST (`POST /api/value/<name>`) invece di WebSocket per
  aggiornamenti poco frequenti — aggiunge un overhead leggermente maggiore
  per chiamata ma è più tollerante al traffico a raffiche.

---

## Dove posso segnalare un bug o richiedere una funzionalità?

Aprire un issue sul repository GitHub:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Per i problemi di sicurezza, leggere [SECURITY.md](../../SECURITY.md) prima
di pubblicare pubblicamente.
