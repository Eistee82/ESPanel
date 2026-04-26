# Référence API

[← Retour au manuel français](README.md)

## Table des matières

1. [Aperçu](#1-aperçu)
2. [Authentification](#2-authentification)
3. [GET /api/info](#3-get-apiinfo)
4. [GET /api/elements](#4-get-apielements)
5. [POST /api/elements](#5-post-apielements)
6. [PUT /api/elements/\<name\>](#6-put-apielementsname)
7. [DELETE /api/elements/\<name\>](#7-delete-apielementsname)
8. [POST /api/value/\<name\>](#8-post-apivaluename)
9. [POST /api/import](#9-post-apiimport)
10. [POST /api/save](#10-post-apisave)
11. [GET /api/display](#11-get-apidisplay)
12. [WebSocket](#12-websocket)
13. [Recettes d'intégration](#13-recettes-dintégration)

---

## 1. Aperçu

Tous les points d'accès REST sont servis sur le **port 80** à :

```
http://<device-ip>/api/
```

- **Type de contenu :** tous les corps de requête et de réponse sont `application/json`
  sauf indication contraire.
- **CORS :** toutes les origines sont autorisées (`Access-Control-Allow-Origin: *`). Les requêtes
  de pré-vérification CORS `OPTIONS` sont gérées automatiquement et retournent `204 No
  Content`.
- **Pas de HTTPS / TLS :** le firmware fonctionne en HTTP simple. À utiliser uniquement sur des réseaux
  locaux de confiance. Voir [Sécurité](#2-authentification) ci-dessous.

---

## 2. Authentification

Il n'existe aucun mécanisme d'authentification dans le firmware actuel. Tout appareil sur le
même réseau peut lire et modifier la configuration de l'affichage. N'exposez **pas**
l'appareil directement à internet.

Consultez [../../SECURITY.md](../../SECURITY.md) pour la politique de sécurité du projet
et le contact de divulgation responsable.

---

## 3. GET /api/info

Retourne la version du firmware et les métadonnées du matériel d'affichage.

**Requête**

```bash
curl http://192.168.1.42/api/info
```

**Réponse — 200 OK**

```json
{
  "version": "1.0.0",
  "buildDate": "2025-04-20",
  "board": "ttgo-lora32",
  "width": 128,
  "height": 64,
  "displayDriver": "SSD1306",
  "bufferSize": 1024
}
```

| Champ | Type | Description |
|---|---|---|
| `version` | string | Version du firmware depuis `version.h` |
| `buildDate` | string | Date de compilation depuis `version.h` |
| `board` | string | Nom d'env PlatformIO, défini par le drapeau de compilation `FIRMWARE_BOARD` |
| `width` | number | Largeur de l'affichage en pixels |
| `height` | number | Hauteur de l'affichage en pixels |
| `displayDriver` | string | Nom du pilote U8g2 (p. ex. `SSD1306`, `SH1106`, `PCD8544`) |
| `bufferSize` | number | Taille brute du tampon d'affichage en octets (`largeur × hauteur / 8`) |

---

## 4. GET /api/elements

Retourne la liste complète de tous les éléments actuellement en mémoire.

**Requête**

```bash
curl http://192.168.1.42/api/elements
```

**Réponse — 200 OK**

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
    "name": "sys_wifi",
    "type": "wifi_icon",
    "x": 114,
    "y": 0,
    "visible": true,
    "isSystem": true,
    "width": 14,
    "height": 12
  },
  {
    "name": "temp",
    "type": "bar",
    "x": 0,
    "y": 55,
    "visible": true,
    "isSystem": false,
    "width": 100,
    "height": 6,
    "direction": "horizontal",
    "value": 0.65
  }
]
```

Le tableau contient toujours tous les éléments, y compris les éléments système. L'ordre correspond
au vecteur d'éléments interne (ordre d'insertion, avec les éléments système ajoutés par
`ensureSystemElements()` à la fin s'ils ne sont pas déjà présents).

---

## 5. POST /api/elements

Crée un nouvel élément.

**Requête**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{"name":"temp","type":"text","x":0,"y":50,"fontSize":"medium","value":"--"}'
```

**Schéma du corps**

`name` et `type` sont toujours obligatoires. Les champs supplémentaires dépendent du type
d'élément (voir la [Référence des éléments](elements.md) pour les valeurs par défaut et les
valeurs autorisées par type). Les champs optionnels omis utilisent les valeurs par défaut du firmware.

**Réponses**

| Statut | Signification |
|---|---|
| 201 Created | Élément créé. Corps : JSON complet de l'élément (identique à un élément de GET /api/elements). |
| 400 Bad Request | `name` ou `type` manquant, ou JSON non analysable. |
| 409 Conflict | Un élément avec ce nom existe déjà. |
| 507 Insufficient Storage | La liste d'éléments a atteint `MAX_ELEMENTS` (20). |

**Exemple — créer un élément barre**

```bash
curl -X POST http://192.168.1.42/api/elements \
  -H "Content-Type: application/json" \
  -d '{
    "name": "progress",
    "type": "bar",
    "x": 10,
    "y": 55,
    "width": 108,
    "height": 6,
    "direction": "horizontal",
    "value": 0.0
  }'
```

---

## 6. PUT /api/elements/\<name\>

Met à jour une ou plusieurs propriétés d'un élément existant. L'élément est identifié
par son nom dans le chemin d'URL.

**Encodage d'URL :** les espaces dans les noms d'éléments doivent être encodés en pourcentage sous la forme `%20`.
Les noms alphanumériques (p. ex. `temp`, `sys_ip`) ne nécessitent pas d'encodage.

**Requête**

```bash
curl -X PUT http://192.168.1.42/api/elements/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"23.4 °C","x":4}'
```

Seuls les champs fournis dans le corps sont mis à jour ; toutes les autres propriétés restent
inchangées.

**Réponses**

| Statut | Signification |
|---|---|
| 200 OK | Mise à jour appliquée. Corps : JSON complet de l'élément mis à jour. |
| 400 Bad Request | Corps JSON non analysable. |
| 404 Not Found | Aucun élément avec ce nom n'existe. |

---

## 7. DELETE /api/elements/\<name\>

Supprime un élément par son nom.

**Requête**

```bash
curl -X DELETE http://192.168.1.42/api/elements/temp
```

**Réponses**

| Statut | Signification |
|---|---|
| 200 OK | Élément supprimé. Corps : `{"ok":true}`. |
| 404 Not Found | Aucun élément avec ce nom n'existe. |

**Remarque sur les éléments système :** les éléments système (`sys_ip`, `sys_rssi`,
`sys_uptime`, `sys_datetime`, `sys_wifi`) peuvent être supprimés via ce point d'accès et
retourneront `200 OK`. Cependant, ils sont automatiquement recréés à leurs positions par
défaut au prochain redémarrage par `ensureSystemElements()`. Pour masquer un élément système
sans le supprimer, définissez `visible` à `false` via
`PUT /api/elements/<name>` avec le corps `{"visible":false}`.

---

## 8. POST /api/value/\<name\>

Point d'accès rapide pour mettre à jour uniquement la valeur d'un élément. Plus léger qu'un
`PUT` complet — destiné aux envois de valeurs de capteurs à haute fréquence.

**Requête**

```bash
# Définir la valeur d'un élément texte
curl -X POST http://192.168.1.42/api/value/temp \
  -H "Content-Type: application/json" \
  -d '{"value":"22.8 °C"}'

# Définir le niveau de remplissage d'un élément barre (0.0 – 1.0)
curl -X POST http://192.168.1.42/api/value/progress \
  -H "Content-Type: application/json" \
  -d '{"value":0.73}'
```

**Sémantique des valeurs**

- **éléments texte :** `value` est stockée sous forme de chaîne. Les valeurs JSON numériques sont
  formatées avec deux décimales (p. ex. `22.8` devient `"22.80"`).
- **éléments barre :** `value` est un flottant limité à `[0.0, 1.0]`. `0.0` = vide,
  `1.0` = plein.

**Réponses**

| Statut | Signification |
|---|---|
| 200 OK | Valeur mise à jour. Corps : `{"ok":true}`. |
| 404 Not Found | Aucun élément avec ce nom n'existe. |

**Remarque :** `/api/value/<name>` ne sauvegarde **pas** automatiquement dans LittleFS. Appelez
`POST /api/save` après une série de mises à jour de valeurs si la persistance entre les
redémarrages est requise.

---

## 9. POST /api/import

Remplace en masse tous les éléments par un nouvel ensemble fourni sous forme de tableau JSON.

**Requête**

```bash
curl -X POST http://192.168.1.42/api/import \
  -H "Content-Type: application/json" \
  -d @my-config.json
```

Le corps doit être un tableau JSON d'objets d'éléments suivant le même schéma que
`POST /api/elements`. Les objets d'éléments partiels sont autorisés ; les champs manquants
retombent sur les valeurs par défaut du firmware.

**Comportement**

1. Tous les éléments existants sont retirés de la mémoire.
2. Les éléments du corps de la requête sont chargés dans l'ordre.
3. `ensureSystemElements()` s'exécute pour recréer les éléments système manquants.
4. La liste d'éléments résultante est sauvegardée immédiatement dans LittleFS.

**Réponses**

| Statut | Signification |
|---|---|
| 200 OK | Import terminé. Corps : `{"ok":true,"count":<n>}` où `n` est le nombre final d'éléments. |
| 400 Bad Request | Le corps n'est pas un tableau JSON valide, ou le corps est absent. |

---

## 10. POST /api/save

Persiste la liste d'éléments actuellement en mémoire dans LittleFS (`/config.json`).

**Requête**

```bash
curl -X POST http://192.168.1.42/api/save
```

Aucun corps de requête n'est requis.

**Réponse — 200 OK**

```json
{"ok":true}
```

**Quand l'appeler :** le firmware sauvegarde automatiquement sur `POST /api/elements`,
`PUT /api/elements/<name>`, `DELETE /api/elements/<name>` et
`POST /api/import`. Il ne sauvegarde **pas** automatiquement sur `POST /api/value/<name>`
ni sur les mises à jour de valeurs via WebSocket. Appelez `/api/save` explicitement après des
mises à jour de valeurs uniquement si vous souhaitez que les nouvelles valeurs survivent à un redémarrage.

---

## 11. GET /api/display

Retourne le contenu brut du tampon d'affichage de l'OLED sous forme de flux d'octets binaires.

**Requête**

```bash
curl http://192.168.1.42/api/display --output frame.bin
```

**Réponse — 200 OK**

- Content-Type : `application/octet-stream`
- Taille du corps : `bufferSize` octets (p. ex. 1024 octets pour un affichage 128×64, 768 octets
  pour un Nokia 5110 128×48)

**Disposition du tampon (format U8g2 orienté pages)**

Le tampon est organisé en « pages » horizontales de 8 pixels de hauteur :

```
pages    = height / 8          (e.g. 8 for a 128×64 display)
per page = width bytes         (e.g. 128 bytes)
total    = pages × width bytes (e.g. 1024 bytes)
```

Dans chaque page, l'index d'octet `col` (0 … width-1) représente les 8 pixels verticaux
à la colonne `col`. Le bit 0 de chaque octet est le pixel supérieur de la page, le bit 7
est le pixel inférieur.

**503 Service Unavailable** est retourné si le sous-système d'affichage n'est pas encore
initialisé.

**Exemple — rendu avec Python + Pillow**

Voir `scripts/render_display.py` à la racine du dépôt pour un script prêt à l'emploi
qui récupère le tampon d'affichage, décode la disposition des pages et sauvegarde un PNG.

```python
import requests
from PIL import Image

WIDTH, HEIGHT = 128, 64
r = requests.get("http://192.168.1.42/api/display")
buf = r.content  # 1024 bytes

img = Image.new("1", (WIDTH, HEIGHT), 0)
for page in range(HEIGHT // 8):
    for col in range(WIDTH):
        byte = buf[page * WIDTH + col]
        for bit in range(8):
            if byte & (1 << bit):
                img.putpixel((col, page * 8 + bit), 1)

img.save("display.png")
```

---

## 12. WebSocket

**URL :** `ws://<ip>/ws`

Le point d'accès WebSocket accepte des messages encodés en JSON pour mettre à jour les valeurs
et les propriétés des éléments. Ce même point d'accès est utilisé par l'interface web pour les
mises à jour en direct du canevas (le firmware envoie les données du tampon d'affichage à tous
les clients connectés à chaque cycle de rendu).

### Format de message (client → appareil)

```json
{
  "name": "<element-name>",
  "value": "<new-value>",
  "<property>": "<new-value>"
}
```

- `name` est toujours obligatoire.
- `value` déclenche la mise à jour rapide de valeur (même logique que
  `POST /api/value/<name>`).
- Toute clé de propriété supplémentaire (p. ex. `x`, `y`, `fontSize`, `visible`) est
  appliquée via `updateFromJson()` — équivalent à un corps `PUT /api/elements/<name>`.
- Vous pouvez mettre à jour la valeur et d'autres propriétés dans un seul message.

### Réponse (appareil → client)

```json
{"ok": true}
```

ou, en cas d'erreur :

```json
{"error": "<reason>"}
```

Chaînes d'erreur possibles : `"Invalid JSON"`, `"Missing name"`,
`"Element not found"`.

### Exemple JavaScript pour navigateur

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.addEventListener("open", () => {
  // Push a sensor reading every 2 seconds
  setInterval(() => {
    const reading = (Math.random() * 30 + 15).toFixed(1) + " °C";
    ws.send(JSON.stringify({ name: "temp", value: reading }));
  }, 2000);
});

ws.addEventListener("message", (event) => {
  const msg = JSON.parse(event.data);
  if (msg.error) console.error("WS error:", msg.error);
});
```

### Exemple Python (bibliothèque websocket-client)

```python
import json
import time
import websocket  # pip install websocket-client

def on_message(ws, message):
    print("Response:", message)

def on_open(ws):
    # Send temperature reading
    ws.send(json.dumps({"name": "temp", "value": "22.5 °C"}))
    # Also move the element and change font
    ws.send(json.dumps({"name": "temp", "x": 0, "y": 50, "fontSize": "medium"}))

ws_app = websocket.WebSocketApp(
    "ws://192.168.1.42/ws",
    on_message=on_message,
    on_open=on_open,
)
ws_app.run_forever()
```

---

## 13. Recettes d'intégration

### ioBroker

La racine du dépôt contient `iobroker_example.ts` — un script TypeScript ioBroker prêt à l'emploi
qui mappe les valeurs des points de données sur des mises à jour d'éléments via
`POST /api/value/<name>`. Ouvrez-le dans votre **Moteur de scripts** ioBroker (mode TypeScript)
et ajustez l'adresse IP et les identifiants de points de données pour correspondre à votre installation.

Le script illustre :
- La lecture d'un point de données de capteur lors d'un changement et l'envoi de la valeur formatée via REST.
- La mise à jour du niveau de remplissage d'un élément barre proportionnellement à une plage numérique.
- L'appel de `POST /api/save` périodiquement pour persister les dernières valeurs connues.

### Home Assistant

**Envoyer une valeur à l'affichage :**

```yaml
# configuration.yaml
rest_command:
  display_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value":"{{ states(''sensor.living_room_temperature'') }} °C"}'
```

Appelez `service: rest_command.display_temp` depuis une automatisation chaque fois que le
capteur de température change.

**Lire les informations du firmware comme capteur :**

```yaml
sensor:
  - platform: rest
    name: ESP Display Firmware
    resource: http://192.168.1.42/api/info
    value_template: "{{ value_json.version }}"
    json_attributes:
      - board
      - displayDriver
      - width
      - height
```

### Node-RED

Un flux Node-RED minimal pour les mises à jour en direct de l'affichage :

1. Nœud **MQTT-In** (ou **Inject**) — se déclenche lorsqu'une valeur de capteur arrive.
2. Nœud **Function** — formate la charge utile :
   ```javascript
   msg.payload = JSON.stringify({ value: msg.payload + " °C" });
   msg.headers = { "Content-Type": "application/json" };
   return msg;
   ```
3. Nœud **HTTP-Request** — méthode `POST`, URL
   `http://192.168.1.42/api/value/temp`.

Pour l'intégration WebSocket, remplacez le nœud HTTP-Request par un nœud
**WebSocket-Out** pointant vers `ws://192.168.1.42/ws` et enveloppez la charge utile
avec le nom de l'élément :

```javascript
msg.payload = JSON.stringify({ name: "temp", value: msg.payload + " °C" });
return msg;
```

### Python

Exemple complet utilisant `requests` pour REST et `websocket-client` pour WebSocket :

```python
import requests
import json
import time
import websocket

BASE = "http://192.168.1.42"

# ── REST: create an element ──────────────────────────────────────────────────
resp = requests.post(f"{BASE}/api/elements", json={
    "name": "humidity",
    "type": "text",
    "x": 0,
    "y": 50,
    "fontSize": "small",
    "value": "--"
})
print(resp.status_code, resp.json())  # 201 or 409 if already exists

# ── REST: update a value ──────────────────────────────────────────────────────
for i in range(5):
    humidity = 40 + i * 3
    r = requests.post(f"{BASE}/api/value/humidity",
                      json={"value": f"{humidity} %"})
    print(r.json())
    time.sleep(1)

# ── REST: save to flash ───────────────────────────────────────────────────────
requests.post(f"{BASE}/api/save")

# ── WebSocket: high-frequency updates ────────────────────────────────────────
def on_open(ws):
    for i in range(10):
        ws.send(json.dumps({"name": "humidity", "value": f"{40 + i} %"}))
        time.sleep(0.5)
    ws.close()

websocket.WebSocketApp(
    f"ws://192.168.1.42/ws",
    on_open=on_open,
).run_forever()
```
