# Guida all'interfaccia Web

[← Torna al manuale italiano](README.md)

> L'interfaccia web è in tedesco. Questa guida riporta l'etichetta tedesca di
> ogni controllo insieme al suo significato, in modo che l'interfaccia sia
> utilizzabile indipendentemente dalla lingua in cui si legge.

## Indice

1. [Apertura dell'interfaccia Web](#1-apertura-dellinterfaccia-web)
2. [Layout della schermata](#2-layout-della-schermata)
3. [Canvas di anteprima in tempo reale](#3-canvas-di-anteprima-in-tempo-reale)
4. [Aggiunta di un elemento](#4-aggiunta-di-un-elemento)
5. [Selezione e modifica di un elemento](#5-selezione-e-modifica-di-un-elemento)
6. [Tipi di elemento](#6-tipi-di-elemento)
7. [Elementi di sistema](#7-elementi-di-sistema)
8. [Finestra di dialogo Impostazioni](#8-finestra-di-dialogo-impostazioni)
9. [Salvataggio, esportazione e importazione](#9-salvataggio-esportazione-e-importazione)
10. [Tester API integrato](#10-tester-api-integrato)
11. [Modalità schermo intero](#11-modalità-schermo-intero)

---

## 1. Apertura dell'interfaccia Web

Dopo che il dispositivo si è unito alla rete WiFi, l'OLED mostra il suo
indirizzo IP, ad esempio `192.168.1.42`. Aprire un browser su qualsiasi
dispositivo nella stessa rete e navigare su:

```
http://192.168.1.42/
```

La pagina è incorporata nel firmware stesso (PROGMEM), quindi corrisponde
sempre alla versione del firmware installata e non richiede una connessione
a Internet.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Layout della schermata

La pagina è divisa in tre aree:

- **Header** — il titolo `ESP32 Display Controller` con la versione del
  firmware e il nome della scheda a fianco (ad es. `v1.0.0 / heltec-wifi-kit-32-v3`),
  seguiti da cinque pulsanti: **Vollbild** (schermo intero), **Export**,
  **Import**, **Einstellungen** (impostazioni) e **Speichern** (salva).
- **Pannello canvas** (al centro) — l'anteprima in tempo reale, i cinque
  pulsanti di creazione degli elementi al di sotto, e il tester API integrato
  ancora più in basso.
- **Pannello elemento** (a destra, con intestazione **Element**) — un menu a
  discesa per scegliere un elemento e il modulo delle proprietà per quello
  selezionato.

---

## 3. Canvas di anteprima in tempo reale

Il canvas riproduce l'OLED a scala 4× (un display 128×64 viene mostrato come
512×256 px). Il browser esegue il polling di `GET /api/display` circa due
volte al secondo e ridisegna il canvas, quindi l'anteprima segue l'hardware
entro circa mezzo secondo. I pixel sono disegnati in ciano su sfondo nero —
lo stesso contenuto che l'OLED fisico sta visualizzando.

È possibile lavorare direttamente sul canvas:

- **Clic** su un elemento per selezionarlo — un contorno rosso indica la
  selezione.
- **Trascinamento** di un elemento selezionato per spostarlo. Al rilascio, la
  nuova posizione viene inviata al dispositivo con `PUT /api/elements/<name>`
  e salvata nel flash.
- **Clic sullo spazio vuoto** per deselezionare.

![Live preview canvas](../img/webui/04-canvas-preview.png)

---

## 4. Aggiunta di un elemento

Cinque pulsanti sotto il canvas creano elementi, uno per tipo:

| Pulsante | Crea |
|---|---|
| **+ Text** | un elemento di testo |
| **+ Balken** | un elemento barra |
| **+ Rechteck** | un elemento rettangolo |
| **+ Linie** | un elemento linea |
| **+ WiFi Icon** | un elemento icona del segnale WiFi |

Fare clic su un pulsante; il browser chiede un nome (`Name des Elements:`).
Inserire un nome univoco e confermare. L'elemento viene creato tramite
`POST /api/elements` con proprietà predefinite, salvato nel flash, posizionato
in (10, 10) e selezionato immediatamente in modo da poterlo modificare.

I nomi degli elementi devono essere univoci — riutilizzare un nome mostra un
errore. Il firmware può contenere al massimo 20 elementi in totale, inclusi i
5 elementi di sistema.

---

## 5. Selezione e modifica di un elemento

Selezionare un elemento in uno dei due modi seguenti:

- sceglierlo dal menu a discesa **Element** in cima al pannello destro, oppure
- fare clic su di esso nel canvas.

Il modulo delle proprietà viene quindi visualizzato:

- **Name**, **Typ** (tipo) — sola lettura.
- **X**, **Y** — posizione in pixel del display; (0, 0) è l'angolo in alto a
  sinistra.
- **Sichtbar** (visibile) — deselezionare per nascondere l'elemento senza
  eliminarlo.
- **Campi specifici del tipo** — vedere la [sezione 6](#6-tipi-di-elemento).
- **Loeschen** (elimina) — rimuove l'elemento dopo una richiesta di conferma.

Ogni modifica viene inviata immediatamente come `PUT /api/elements/<name>` e
persistita nel flash; il canvas la riflette al prossimo polling. Non esiste un
passaggio "applica" separato.

![Element property form](../img/webui/02-element-editor.png)

---

## 6. Tipi di elemento

Il modulo delle proprietà mostra campi diversi in base al tipo di elemento:

| Tipo | Campi nel modulo delle proprietà (etichetta tedesca — significato) |
|---|---|
| `text` | **Schriftgroesse** (dimensione font: tiny / small / medium / large / xlarge), **Ausrichtung** (allineamento: Links / Mitte / Rechts), **Wert** (il valore testuale), **Datumsformat** (formato strftime — mostrato per `sys_datetime`) |
| `bar` | **Breite** (larghezza), **Hoehe** (altezza), **Richtung** (direzione: horizontal / vertical), **Wert (0-1)** (livello di riempimento) |
| `rect` | **Breite** (larghezza), **Hoehe** (altezza), **Gefuellt** (pieno), **Eckenradius** (raggio degli angoli) |
| `line` | **Laenge** (lunghezza), **Richtung** (direzione) |
| `wifi_icon` | **Breite** (larghezza), **Hoehe** (altezza) |

Vedere il [Riferimento Elementi](elements.md) per ogni proprietà, il suo
valore predefinito e i valori consentiti.

---

## 7. Elementi di sistema

Gli elementi di sistema vengono creati automaticamente al primo avvio e
ricreati se mancanti. I loro nomi sono riservati; non riutilizzarli per
elementi utente.

| Name | Type | Posizione predefinita | Descrizione |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Indirizzo IP corrente del dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Potenza del segnale WiFi, ad es. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tempo trascorso dall'ultimo avvio, ad es. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Data e ora correnti da NTP, formattate con strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icona della potenza del segnale WiFi |

L'elemento `sys_datetime` utilizza la proprietà `format` (valore predefinito:
`"%H:%M %d.%m."`) per controllare come vengono visualizzati la data e l'ora.
È possibile modificare il formato nel modulo delle proprietà (campo
**Datumsformat**) usando qualsiasi direttiva strftime, ad esempio:

- `"%H:%M"` — solo ore e minuti
- `"%d.%m.%Y"` — giorno/mese/anno
- `"%a %H:%M"` — giorno della settimana abbreviato + ora

Gli elementi di sistema appaiono nel menu a discesa **Element** con il suffisso
`(System)`. Possono essere riposizionati o nascosti, ma se eliminati vengono
ricreati nelle loro posizioni predefinite al prossimo riavvio.

---

## 8. Finestra di dialogo Impostazioni

Il pulsante **Einstellungen** apre una piccola finestra di dialogo che mostra:

- il **server NTP** utilizzato per la sincronizzazione dell'ora (`pool.ntp.org`,
  fisso nel firmware), e
- una nota sulla modifica delle credenziali WiFi.

Chiuderla con **Schliessen**. Per reimpostare effettivamente le credenziali
WiFi memorizzate, seguire
[Installazione → Reimpostazione delle credenziali WiFi](installation.md#10-reimpostazione-delle-credenziali-wifi).

---

## 9. Salvataggio, esportazione e importazione

- **Speichern** (salva) — chiama `POST /api/save`; il pulsante mostra
  brevemente `Gespeichert!`. Le modifiche apportate tramite il modulo delle
  proprietà e trascinando sul canvas vengono *già* salvate automaticamente —
  ogni `PUT` persiste nel flash. Un salvataggio esplicito è utile principalmente
  dopo aggiornamenti solo-valore inviati dall'esterno (`POST /api/value/<name>`
  o l'endpoint WebSocket), che non si salvano automaticamente.
- **Export** — scarica l'elenco completo degli elementi come file JSON
  (`esp32_display_config.json`).
- **Import** — scegliere un file JSON precedentemente esportato. Dopo una
  conferma, sostituisce tutti gli elementi tramite `POST /api/import`; gli
  elementi di sistema mancanti vengono ricreati automaticamente.

---

## 10. Tester API integrato

Sotto il canvas, la pagina elenca gli endpoint REST del dispositivo con
controlli "prova" interattivi — è possibile inviare una richiesta e vedere la
risposta senza alcuno strumento esterno. La sezione generale (**Allgemeine API
Endpoints**) copre `GET /api/elements`, `POST /api/elements` e
`POST /api/save`. Quando è selezionato un elemento, una sezione specifica
aggiunge `POST /api/value/<name>`, `PUT /api/elements/<name>` e
`DELETE /api/elements/<name>` per quell'elemento.

Un riquadro **ioBroker Blockly Tipp** mostra l'esatto HTTP POST necessario per
inviare un valore da ioBroker.

![Built-in API tester](../img/webui/03-api-tester.png)

Per il protocollo completo vedere il [Riferimento API](api.md); per
configurazioni pronte per la home-automation vedere la
[Guida all'integrazione](integration.md).

---

## 11. Modalità schermo intero

Il pulsante **Vollbild** nasconde l'header, i pulsanti di creazione e il
pannello delle proprietà, e scala il canvas per riempire la finestra — utile
quando il browser stesso funge da display. Un pulsante **Zurueck** (indietro)
nell'angolo permette di uscire dalla modalità schermo intero. Aggiungendo
`?fullscreen` all'URL (`http://192.168.1.42/?fullscreen`) si apre la pagina
direttamente in modalità schermo intero.
