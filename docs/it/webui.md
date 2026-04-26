# Guida all'interfaccia Web

[← Torna al manuale italiano](README.md)

## Indice

1. [Apertura dell'interfaccia Web](#1-apertura-dellinterfaccia-web)
2. [Layout della schermata principale](#2-layout-della-schermata-principale)
3. [Elenco degli elementi](#3-elenco-degli-elementi)
4. [Canvas di anteprima in tempo reale](#4-canvas-di-anteprima-in-tempo-reale)
5. [Aggiunta di un elemento](#5-aggiunta-di-un-elemento)
6. [Modifica di un elemento](#6-modifica-di-un-elemento)
7. [Riepilogo dei tipi di elemento](#7-riepilogo-dei-tipi-di-elemento)
8. [Elementi di sistema](#8-elementi-di-sistema)
9. [Salvataggio della configurazione](#9-salvataggio-della-configurazione)
10. [Importazione ed esportazione](#10-importazione-ed-esportazione)
11. [Aggiornamenti in tempo reale tramite WebSocket](#11-aggiornamenti-in-tempo-reale-tramite-websocket)

---

## 1. Apertura dell'interfaccia Web

Dopo che il dispositivo si è unito alla rete WiFi, l'OLED mostra il suo
indirizzo IP assegnato, ad esempio `192.168.1.42`. Aprire un browser web
moderno su qualsiasi dispositivo sulla stessa rete e navigare su:

```
http://192.168.1.42/
```

L'interfaccia web viene caricata dalla PROGMEM (il firmware stesso), quindi è
sempre sincronizzata con la versione del firmware installata. Non è richiesta
alcuna connessione a Internet.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Layout della schermata principale

La pagina è suddivisa in quattro aree:

- **Header** — mostra la versione del firmware (recuperata da `GET /api/info`)
  e un indicatore di stato della connessione per il link WebSocket al
  dispositivo.
- **Canvas di anteprima in tempo reale** — uno specchio a scala 3× e con
  precisione al pixel dell'OLED fisico, aggiornato in tempo reale. Ciò che si
  vede nel canvas corrisponde esattamente a ciò che l'hardware sta
  attualmente visualizzando.
- **Elenco degli elementi** — una tabella che elenca ogni elemento sul
  display. Le colonne mostrano il nome dell'elemento, il tipo, la posizione
  (x, y) e il valore o lo stato corrente. Fare clic su qualsiasi riga per
  selezionare e modificare quell'elemento.
- **Pulsanti di azione** — Aggiungi (crea un nuovo elemento), Salva (persiste
  la configurazione corrente nel flash), Esporta (scarica JSON), Importa
  (carica JSON) e Elimina (rimuove l'elemento selezionato).

---

## 3. Elenco degli elementi

Ogni riga nell'elenco degli elementi rappresenta un `DisplayElement`:

| Colonna | Descrizione |
|---|---|
| Name | Stringa identificativa univoca (ad es. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line`, o `wifi_icon` |
| Position | Coordinate x e y in pixel del display (origine in alto a sinistra) |
| Value / Status | Valore testuale corrente per gli elementi di testo; rapporto di riempimento per le barre |

Gli **elementi di sistema** (nomi con prefisso `sys_`) sono mostrati con
un'icona a lucchetto. Non possono essere eliminati in modo permanente — se
rimossi tramite API vengono ricreati automaticamente al prossimo riavvio da
`ensureSystemElements()`. Tutti gli altri elementi sono di proprietà
dell'utente e possono essere aggiunti, modificati o rimossi liberamente.

---

## 4. Canvas di anteprima in tempo reale

Il canvas di anteprima in tempo reale esegue il rendering del contenuto
dell'OLED nel browser a scala 3× (quindi un display 128×64 appare come un
canvas di 384×192 px). Il firmware invia gli aggiornamenti del framebuffer al
browser tramite la connessione WebSocket su `/ws` ogni volta che il contenuto
del display cambia.

Poiché la pipeline di rendering è identica a quella hardware, l'anteprima ha
precisione al pixel — incluse le metriche dei font, il livello di riempimento
delle barre e la sovrapposizione degli elementi. Non esiste un rendering
simulato separato dal dispositivo; l'anteprima è guidata da dati in tempo
reale provenienti dall'hardware.

Se la connessione WebSocket cade (riavvio del dispositivo, interruzione di
rete), il canvas mostra una sovrapposizione "disconnected" e si riconnette
automaticamente.

---

## 5. Aggiunta di un elemento

1. Fare clic sul pulsante **Add** nella barra delle azioni.
2. Si apre una finestra di dialogo.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Compilare i campi richiesti:
   - **Name** — una stringa identificativa univoca. Lettere, cifre, trattini e
     trattini bassi sono scelte sicure. Il nome viene utilizzato come segmento
     del percorso URL nelle chiamate REST
     (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — selezionare uno tra `text`, `bar`, `rect`, `line`,
     `wifi_icon`.
   - **X / Y** — angolo in alto a sinistra dell'elemento in pixel del display.
     (0, 0) è l'angolo in alto a sinistra del display.
   - **Campi specifici del tipo** — appaiono dopo aver selezionato il tipo
     (ad es. dimensione del font, larghezza/altezza, direzione).
4. Fare clic su **Create**. L'elemento viene inviato a `POST /api/elements`,
   appare immediatamente nell'elenco degli elementi ed è visibile nel canvas
   di anteprima in tempo reale.

L'elemento viene anche salvato automaticamente in LittleFS quando viene creato
tramite la finestra di dialogo (il firmware chiama `config.save()` su
`POST /api/elements`).

---

## 6. Modifica di un elemento

**Tramite il pannello delle proprietà:**

1. Fare clic su una riga di un elemento nell'elenco degli elementi per
   selezionarlo.
2. Il pannello delle proprietà si apre a destra (o in una modale su schermi
   stretti).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Modificare il valore di qualsiasi proprietà. Ogni modifica viene inviata
   a `PUT /api/elements/<name>` immediatamente e viene riflessa nel canvas
   di anteprima in tempo reale senza ricaricare la pagina.

**Tramite drag-and-drop sul canvas:**

1. Fare clic su un elemento nel canvas di anteprima per selezionarlo.
2. Trascinarlo in una nuova posizione. I valori x/y nel pannello delle
   proprietà si aggiornano durante il trascinamento, e l'OLED hardware si
   aggiorna in tempo reale.
3. Rilasciare per confermare la nuova posizione. Il firmware persiste la
   modifica in LittleFS automaticamente.

---

## 7. Riepilogo dei tipi di elemento

| Tipo | Scopo |
|---|---|
| `text` | Visualizza una stringa utilizzando uno dei cinque font bitmap integrati |
| `bar` | Barra di avanzamento/livello orizzontale o verticale |
| `rect` | Rettangolo pieno o con contorno, opzionalmente con angoli arrotondati |
| `line` | Linea orizzontale o verticale di lunghezza fissa |
| `wifi_icon` | Simbolo del segnale WiFi con scala automatica basata sull'RSSI in tempo reale |

Vedere [Riferimento Elementi](elements.md) per l'elenco completo delle
proprietà di ogni tipo.

---

## 8. Elementi di sistema

Gli elementi di sistema vengono creati automaticamente al primo avvio e
ricreati se mancanti. I loro nomi sono riservati; non utilizzarli per elementi
utente.

| Name | Type | Posizione predefinita | Descrizione |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Indirizzo IP corrente del dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Potenza del segnale WiFi, ad es. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tempo trascorso dall'ultimo avvio, ad es. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Data e ora correnti da NTP, formattate con strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icona della potenza del segnale WiFi (simbolo a 4 barre) |

L'elemento `sys_datetime` utilizza la proprietà `format` (predefinita:
`"%H:%M %d.%m."`) per controllare come vengono visualizzati la data e l'ora.
È possibile modificare il formato nel pannello delle proprietà utilizzando
qualsiasi direttiva strftime, ad esempio:

- `"%H:%M"` — solo ore e minuti
- `"%d.%m.%Y"` — giorno/mese/anno
- `"%a %H:%M"` — giorno della settimana abbreviato + ora

---

## 9. Salvataggio della configurazione

Le modifiche apportate tramite il **pannello delle proprietà** e il
**drag-and-drop** vengono inviate al firmware immediatamente tramite REST e
hanno effetto sull'OLED hardware senza alcuna azione di salvataggio. Tuttavia,
vengono anche persiste automaticamente in LittleFS dal firmware ad ogni
chiamata `PUT`.

Le modifiche inviate direttamente tramite **WebSocket** (ad es. da uno script
esterno) aggiornano i valori degli elementi in memoria e il display in tempo
reale, ma **non** vengono salvate automaticamente nel flash. Chiamare
`POST /api/save` (o fare clic sul pulsante **Save** nell'interfaccia web) dopo
una serie di aggiornamenti dei valori tramite WebSocket se si desidera che
sopravvivano a un riavvio.

Il pulsante Save nell'interfaccia web chiama `POST /api/save` e mostra una
conferma una volta che il firmware risponde.

---

## 10. Importazione ed esportazione

### Esportazione

Fare clic su **Export** per scaricare l'elenco corrente degli elementi come
file JSON. Il file contiene lo stato serializzato completo di ogni elemento
(inclusi gli elementi di sistema). Esempio:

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

### Importazione

Fare clic su **Import** e selezionare un file JSON precedentemente esportato.
L'operazione di importazione chiama `POST /api/import`, che:

1. Rimuove tutti gli elementi correnti dalla memoria.
2. Carica gli elementi dal JSON caricato.
3. Chiama `ensureSystemElements()` per aggiungere nuovamente gli elementi di
   sistema mancanti.
4. Salva il risultato in LittleFS.

**Attenzione:** l'importazione sostituisce tutti gli elementi correnti.
Esportare prima se si desidera un backup. Gli elementi di sistema vengono
sempre ricreati anche se assenti dal file di importazione, in modo che il
display rimanga funzionale.

---

## 11. Aggiornamenti in tempo reale tramite WebSocket

L'interfaccia web mantiene una connessione WebSocket persistente a
`ws://<ip>/ws`. Questo stesso endpoint è disponibile per le applicazioni
esterne per invii di valori ad alta frequenza senza overhead HTTP.

Il browser utilizza il WebSocket per:

- Ricevere aggiornamenti del display in tempo reale (dati pixel inviati dal
  dispositivo).
- Mostrare un indicatore di stato della connessione nell'header (punto verde =
  connesso, punto rosso = riconnessione in corso).
- Inviare facoltativamente aggiornamenti degli elementi dal pannello delle
  proprietà quando la latenza è importante.

Il codice esterno può connettersi allo stesso WebSocket:

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Update element "temp" to a new value
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update accepted");
  if (msg.error) console.error("Error:", msg.error);
};
```

Il firmware risponde a ogni messaggio in entrata con `{"ok":true}` in caso di
successo o `{"error":"<reason>"}` in caso di errore. Vedere
[Riferimento API — WebSocket](api.md#12-websocket) per il protocollo completo
dei messaggi.
