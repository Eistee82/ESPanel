# Guide de l'interface Web

[← Retour au manuel français](README.md)

## Table des matières

1. [Ouverture de l'interface Web](#1-ouverture-de-linterface-web)
2. [Disposition de l'écran principal](#2-disposition-de-lécran-principal)
3. [Liste des éléments](#3-liste-des-éléments)
4. [Aperçu en direct](#4-aperçu-en-direct)
5. [Ajout d'un élément](#5-ajout-dun-élément)
6. [Modification d'un élément](#6-modification-dun-élément)
7. [Résumé des types d'éléments](#7-résumé-des-types-déléments)
8. [Éléments système](#8-éléments-système)
9. [Sauvegarde de la configuration](#9-sauvegarde-de-la-configuration)
10. [Import et export](#10-import-et-export)
11. [Mises à jour en direct via WebSocket](#11-mises-à-jour-en-direct-via-websocket)

---

## 1. Ouverture de l'interface Web

Après que l'appareil a rejoint votre réseau WiFi, l'OLED affiche son adresse IP attribuée,
par exemple `192.168.1.42`. Ouvrez n'importe quel navigateur web moderne sur n'importe quel
appareil du même réseau et accédez à :

```
http://192.168.1.42/
```

L'interface web se charge depuis PROGMEM (le firmware lui-même), elle est donc toujours
synchronisée avec la version du firmware installé. Aucune connexion internet n'est requise.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Disposition de l'écran principal

La page est divisée en quatre zones :

- **En-tête** — affiche la version du firmware (récupérée depuis `GET /api/info`) et un
  indicateur d'état de connexion pour le lien WebSocket vers l'appareil.
- **Aperçu en direct** — un miroir pixel-parfait à l'échelle 3× de l'OLED physique,
  mis à jour en temps réel. Ce que vous voyez dans l'aperçu est exactement ce que
  le matériel affiche actuellement.
- **Liste des éléments** — un tableau listant chaque élément de l'affichage. Les colonnes indiquent
  le nom de l'élément, son type, sa position (x, y) et sa valeur ou son statut actuel. Cliquez
  sur n'importe quelle ligne pour sélectionner et modifier cet élément.
- **Boutons d'action** — Ajouter (créer un nouvel élément), Sauvegarder (persister la configuration
  actuelle en flash), Exporter (télécharger le JSON), Importer (téléverser le JSON) et Supprimer
  (retirer l'élément sélectionné).

---

## 3. Liste des éléments

Chaque ligne de la liste des éléments représente un `DisplayElement` :

| Colonne | Description |
|---|---|
| Nom | Chaîne d'identification unique (p. ex. `temp`, `sys_ip`) |
| Type | `text`, `bar`, `rect`, `line` ou `wifi_icon` |
| Position | Coordonnées x et y en pixels d'affichage (origine en haut à gauche) |
| Valeur / Statut | Valeur textuelle actuelle pour les éléments texte ; taux de remplissage pour les barres |

Les **éléments système** (noms préfixés par `sys_`) sont affichés avec une icône de verrou.
Ils ne peuvent pas être supprimés de manière permanente — s'ils sont retirés via l'API, ils sont
automatiquement recréés au prochain redémarrage par `ensureSystemElements()`. Tous les
autres éléments appartiennent à l'utilisateur et peuvent être librement ajoutés, modifiés ou supprimés.

---

## 4. Aperçu en direct

L'aperçu en direct affiche le contenu de l'OLED dans le navigateur à l'échelle 3×
(ainsi un affichage 128×64 apparaît comme un canevas de 384×192 px). Le firmware envoie
les mises à jour du tampon d'affichage au navigateur via la connexion WebSocket à `/ws`
chaque fois que le contenu de l'affichage change.

Comme le pipeline de rendu est identique au matériel, l'aperçu est pixel-parfait —
y compris les métriques de police, le niveau de remplissage des barres et le chevauchement des éléments.
Il n'y a pas de rendu simulé séparé de l'appareil ; l'aperçu est piloté par des données
en direct provenant du matériel.

Si la connexion WebSocket se coupe (redémarrage de l'appareil, interruption réseau), le
canevas affiche une superposition « déconnecté » et se reconnecte automatiquement.

---

## 5. Ajout d'un élément

1. Cliquez sur le bouton **Ajouter** dans la barre d'action.
2. Une boîte de dialogue s'ouvre.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Remplissez les champs obligatoires :
   - **Nom** — une chaîne d'identification unique. Les lettres, chiffres, tirets et
     caractères de soulignement sont des choix sûrs. Le nom est utilisé comme segment de chemin
     d'URL dans les appels REST (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — sélectionnez l'un de `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — coin supérieur gauche de l'élément en pixels d'affichage. (0, 0) est
     le coin supérieur gauche de l'affichage.
   - **Champs spécifiques au type** — apparaissent après la sélection du type (p. ex. taille
     de police, largeur/hauteur, direction).
4. Cliquez sur **Créer**. L'élément est envoyé à `POST /api/elements`, apparaît
   immédiatement dans la liste des éléments et est visible dans l'aperçu en direct.

L'élément est également sauvegardé automatiquement dans LittleFS lors de sa création via la
boîte de dialogue (le firmware appelle `config.save()` sur `POST /api/elements`).

---

## 6. Modification d'un élément

**Via le panneau de propriétés :**

1. Cliquez sur une ligne d'élément dans la liste pour la sélectionner.
2. Le panneau de propriétés s'ouvre à droite (ou dans une fenêtre modale sur les écrans étroits).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Modifiez n'importe quelle valeur de propriété. Chaque modification est envoyée immédiatement à
   `PUT /api/elements/<name>` et se reflète dans l'aperçu en direct sans rechargement de page.

**Via glisser-déposer sur l'aperçu :**

1. Cliquez sur un élément dans l'aperçu pour le sélectionner.
2. Faites-le glisser vers une nouvelle position. Les valeurs x/y dans le panneau de propriétés
   se mettent à jour pendant le glissement, et l'OLED matériel se met à jour en temps réel.
3. Relâchez pour valider la nouvelle position. Le firmware persiste automatiquement
   la modification dans LittleFS.

---

## 7. Résumé des types d'éléments

| Type | Objectif |
|---|---|
| `text` | Affiche une chaîne en utilisant l'une des cinq polices bitmap intégrées |
| `bar` | Barre de progression / niveau horizontale ou verticale |
| `rect` | Rectangle rempli ou encadré, optionnellement avec des coins arrondis |
| `line` | Ligne horizontale ou verticale de longueur fixe |
| `wifi_icon` | Glyphe de signal WiFi à mise à l'échelle automatique piloté par le RSSI en direct |

Consultez la [Référence des éléments](elements.md) pour la liste complète des propriétés de chaque type.

---

## 8. Éléments système

Les éléments système sont créés automatiquement au premier démarrage et recréés s'ils
sont manquants. Leurs noms sont réservés ; ne les réutilisez pas pour des éléments utilisateur.

| Nom | Type | Position par défaut | Description |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Adresse IP actuelle de l'appareil |
| `sys_rssi` | `text` | x=0, y=12 | Intensité du signal WiFi, p. ex. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Temps écoulé depuis le dernier démarrage, p. ex. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Date et heure actuelles depuis NTP, formatées avec strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icône d'intensité du signal WiFi (glyphe à 4 barres) |

L'élément `sys_datetime` utilise la propriété `format` (par défaut : `"%H:%M %d.%m."`)
pour contrôler le rendu de la date et de l'heure. Vous pouvez modifier le format dans le
panneau de propriétés en utilisant n'importe quelle directive strftime, par exemple :

- `"%H:%M"` — heures et minutes uniquement
- `"%d.%m.%Y"` — jour/mois/année
- `"%a %H:%M"` — jour de la semaine abrégé + heure

---

## 9. Sauvegarde de la configuration

Les modifications effectuées via le **panneau de propriétés** et le **glisser-déposer** sont
envoyées immédiatement au firmware via REST et prennent effet sur l'OLED matériel sans
aucune action de sauvegarde. De plus, elles sont automatiquement persistées dans LittleFS par
le firmware à chaque appel `PUT`.

Les modifications envoyées directement via **WebSocket** (p. ex. depuis un script externe) mettent
à jour les valeurs des éléments en mémoire et l'affichage en temps réel mais ne sont **pas**
automatiquement sauvegardées en flash. Appelez `POST /api/save` (ou cliquez sur le bouton
**Sauvegarder** dans l'interface web) après une série de mises à jour de valeurs via WebSocket
si vous souhaitez qu'elles survivent à un redémarrage.

Le bouton Sauvegarder dans l'interface web appelle `POST /api/save` et affiche une confirmation
une fois que le firmware a répondu.

---

## 10. Import et export

### Export

Cliquez sur **Exporter** pour télécharger la liste d'éléments actuelle sous forme de fichier JSON.
Le fichier contient l'état sérialisé complet de chaque élément (y compris les éléments système).
Exemple :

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

Cliquez sur **Importer** et sélectionnez un fichier JSON précédemment exporté. L'opération
d'import appelle `POST /api/import`, qui :

1. Efface tous les éléments actuels de la mémoire.
2. Charge les éléments depuis le JSON téléversé.
3. Appelle `ensureSystemElements()` pour rajouter les éléments système manquants.
4. Sauvegarde le résultat dans LittleFS.

**Attention :** l'import remplace tous les éléments actuels. Exportez d'abord si vous souhaitez
une sauvegarde. Les éléments système sont toujours recréés même s'ils sont absents du fichier
d'import, de sorte que l'affichage reste fonctionnel.

---

## 11. Mises à jour en direct via WebSocket

L'interface web maintient une connexion WebSocket persistante vers `ws://<ip>/ws`. Ce même
point d'accès est disponible pour les applications externes pour des envois de valeurs à haute
fréquence sans surcharge HTTP.

Le navigateur utilise le WebSocket pour :

- Recevoir les mises à jour en direct de l'affichage (données de pixels envoyées par l'appareil).
- Afficher un indicateur d'état de connexion dans l'en-tête (point vert = connecté,
  point rouge = reconnexion en cours).
- Envoyer optionnellement des mises à jour d'éléments depuis le panneau de propriétés lorsque la latence est importante.

Du code externe peut se connecter au même WebSocket :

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

Le firmware répond à chaque message entrant avec `{"ok":true}` en cas de succès ou
`{"error":"<reason>"}` en cas d'échec. Consultez [Référence API — WebSocket](api.md#12-websocket)
pour le protocole de message complet.
