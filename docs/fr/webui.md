# Guide de l'interface Web

[← Retour au manuel français](README.md)

> L'interface web elle-même est en allemand. Ce guide donne le libellé allemand de
> chaque commande accompagné de sa signification, de sorte que l'interface soit utilisable
> quelle que soit la langue du lecteur.

## Table des matières

1. [Ouverture de l'interface Web](#1-ouverture-de-linterface-web)
2. [Disposition de l'écran](#2-disposition-de-lécran)
3. [Canevas d'aperçu en direct](#3-canevas-daperçu-en-direct)
4. [Ajout d'un élément](#4-ajout-dun-élément)
5. [Sélection et modification d'un élément](#5-sélection-et-modification-dun-élément)
6. [Types d'éléments](#6-types-déléments)
7. [Éléments système](#7-éléments-système)
8. [Boîte de dialogue Paramètres](#8-boîte-de-dialogue-paramètres)
9. [Sauvegarde, export et import](#9-sauvegarde-export-et-import)
10. [Testeur d'API intégré](#10-testeur-dapi-intégré)
11. [Mode plein écran](#11-mode-plein-écran)

---

## 1. Ouverture de l'interface Web

Une fois que l'appareil a rejoint votre réseau WiFi, l'OLED affiche son adresse IP, par
exemple `192.168.1.42`. Ouvrez un navigateur sur n'importe quel appareil du même réseau et
accédez à :

```
http://192.168.1.42/
```

La page est intégrée dans le firmware lui-même (PROGMEM), elle correspond donc toujours à la
version du firmware installé et ne nécessite aucune connexion internet.

![Aperçu de l'interface Web](../img/webui/01-overview.png)

---

## 2. Disposition de l'écran

La page comporte trois zones :

- **En-tête** — le titre `ESP32 Display Controller` avec la version du firmware et le nom de la
  carte à côté (p. ex. `v1.0.0 / heltec-wifi-kit-32-v3`), suivi de cinq boutons :
  **Vollbild** (plein écran), **Export**, **Import**, **Einstellungen** (paramètres) et
  **Speichern** (sauvegarder).
- **Panneau canevas** (centre) — l'aperçu en direct, les cinq boutons de création d'éléments
  en dessous, et le testeur d'API intégré en dessous de ceux-ci.
- **Panneau élément** (à droite, intitulé **Element**) — une liste déroulante pour choisir un
  élément et le formulaire de propriétés pour l'élément sélectionné.

---

## 3. Canevas d'aperçu en direct

Le canevas reflète l'OLED à l'échelle 4× (un affichage 128×64 est montré en 512×256 px).
Le navigateur interroge `GET /api/display` environ deux fois par seconde et redessine le
canevas, de sorte que l'aperçu suit le matériel en environ une demi-seconde. Les pixels sont
dessinés en cyan sur noir — le même contenu que l'OLED physique affiche.

Vous pouvez travailler directement sur le canevas :

- **Cliquez** sur un élément pour le sélectionner — un contour rouge marque la sélection.
- **Faites glisser** un élément sélectionné pour le déplacer. Au relâchement, la nouvelle
  position est envoyée à l'appareil via `PUT /api/elements/<name>` et sauvegardée en flash.
- **Cliquez dans un espace vide** pour désélectionner.

![Canevas d'aperçu en direct](../img/webui/04-canvas-preview.png)

---

## 4. Ajout d'un élément

Cinq boutons en dessous du canevas créent des éléments, un par type :

| Bouton | Crée |
|---|---|
| **+ Text** | un élément texte |
| **+ Balken** | un élément barre |
| **+ Rechteck** | un élément rectangle |
| **+ Linie** | un élément ligne |
| **+ WiFi Icon** | un élément icône de signal WiFi |

Cliquez sur un bouton ; le navigateur demande un nom (`Name des Elements:`). Saisissez un nom
unique et confirmez. L'élément est créé via `POST /api/elements` avec des propriétés par
défaut, sauvegardé en flash, placé en position (10, 10) et sélectionné immédiatement afin
que vous puissiez le modifier.

Les noms d'éléments doivent être uniques — réutiliser un nom affiche une erreur. Le firmware
contient au maximum 20 éléments au total, éléments système inclus (5 par défaut).

---

## 5. Sélection et modification d'un élément

Sélectionnez un élément de deux manières :

- choisissez-le dans la liste déroulante **Element** en haut du panneau de droite, ou
- cliquez dessus sur le canevas.

Le formulaire de propriétés s'affiche alors :

- **Name**, **Typ** (type) — en lecture seule.
- **X**, **Y** — position en pixels d'affichage ; (0, 0) est le coin supérieur gauche.
- **Sichtbar** (visible) — décochez pour masquer l'élément sans le supprimer.
- **Champs spécifiques au type** — voir [section 6](#6-types-déléments).
- **Loeschen** (supprimer) — retire l'élément après une invite de confirmation.

Chaque modification est envoyée immédiatement via `PUT /api/elements/<name>` et persistée
en flash ; le canevas la reflète au prochain sondage. Il n'y a pas d'étape « appliquer »
séparée.

![Formulaire de propriétés d'un élément](../img/webui/02-element-editor.png)

---

## 6. Types d'éléments

Le formulaire de propriétés affiche différents champs selon le type d'élément :

| Type | Champs dans le formulaire (libellé allemand — signification) |
|---|---|
| `text` | **Schriftgroesse** (taille de police : tiny / small / medium / large / xlarge), **Ausrichtung** (alignement : Links / Mitte / Rechts), **Wert** (la valeur textuelle), **Datumsformat** (format strftime — affiché pour `sys_datetime`) |
| `bar` | **Breite** (largeur), **Hoehe** (hauteur), **Richtung** (direction : horizontal / vertical), **Wert (0-1)** (niveau de remplissage) |
| `rect` | **Breite** (largeur), **Hoehe** (hauteur), **Gefuellt** (rempli), **Eckenradius** (rayon des coins) |
| `line` | **Laenge** (longueur), **Richtung** (direction) |
| `wifi_icon` | **Breite** (largeur), **Hoehe** (hauteur) |

Consultez la [Référence des éléments](elements.md) pour chaque propriété, sa valeur par
défaut et ses valeurs autorisées.

---

## 7. Éléments système

Les éléments système sont créés automatiquement au premier démarrage et recréés s'ils sont
manquants. Leurs noms sont réservés ; ne les réutilisez pas pour des éléments utilisateur.

| Nom | Type | Position par défaut | Description |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Adresse IP actuelle de l'appareil |
| `sys_rssi` | `text` | x=0, y=12 | Intensité du signal WiFi, p. ex. `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Temps écoulé depuis le dernier démarrage, p. ex. `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Date et heure actuelles depuis NTP, formatées avec strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Icône d'intensité du signal WiFi |

L'élément `sys_datetime` utilise la propriété `format` (par défaut : `"%H:%M %d.%m."`)
pour contrôler le rendu de la date et de l'heure. Vous pouvez modifier le format dans le
formulaire de propriétés (champ **Datumsformat**) en utilisant n'importe quelle directive
strftime, par exemple :

- `"%H:%M"` — heures et minutes uniquement
- `"%d.%m.%Y"` — jour/mois/année
- `"%a %H:%M"` — jour de la semaine abrégé + heure

Les éléments système apparaissent dans la liste déroulante **Element** avec le suffixe
`(System)`. Ils peuvent être repositionnés ou masqués, mais s'ils sont supprimés, ils sont
recréés à leurs positions par défaut au prochain redémarrage.

---

## 8. Boîte de dialogue Paramètres

Le bouton **Einstellungen** ouvre une petite boîte de dialogue indiquant :

- le **serveur NTP** utilisé pour la synchronisation de l'heure (`pool.ntp.org`, fixe dans
  le firmware), et
- une note sur la modification des identifiants WiFi.

Fermez-la avec **Schliessen**. Pour réinitialiser réellement les identifiants WiFi stockés,
suivez [Installation → Réinitialisation des identifiants WiFi](installation.md#10-réinitialisation-des-identifiants-wifi).

---

## 9. Sauvegarde, export et import

- **Speichern** (sauvegarder) — appelle `POST /api/save` ; le bouton affiche brièvement
  `Gespeichert!`. Les modifications effectuées via le formulaire de propriétés et en faisant
  glisser sur le canevas sont *déjà* sauvegardées automatiquement — chaque `PUT` persiste en
  flash. Une sauvegarde explicite est principalement utile après des mises à jour de valeurs
  uniquement poussées depuis l'extérieur (`POST /api/value/<name>` ou le point d'accès
  WebSocket), qui ne se sauvegardent pas automatiquement.
- **Export** — télécharge la liste complète des éléments sous forme de fichier JSON
  (`esp32_display_config.json`).
- **Import** — choisissez un fichier JSON précédemment exporté. Après une confirmation,
  il remplace tous les éléments via `POST /api/import` ; les éléments système manquants sont
  recréés automatiquement.

---

## 10. Testeur d'API intégré

En dessous du canevas, la page liste les points d'accès REST de l'appareil avec des
commandes « essayer en direct » — vous pouvez envoyer une requête et voir la réponse sans
aucun outil externe. La section générale (**Allgemeine API Endpoints**) couvre
`GET /api/elements`, `POST /api/elements` et `POST /api/save`. Lorsqu'un élément est
sélectionné, une section spécifique à cet élément ajoute `POST /api/value/<name>`,
`PUT /api/elements/<name>` et `DELETE /api/elements/<name>` pour cet élément.

Une zone **ioBroker Blockly Tipp** affiche l'appel HTTP POST exact nécessaire pour alimenter
une valeur depuis ioBroker.

![Testeur d'API intégré](../img/webui/03-api-tester.png)

Pour le protocole complet, consultez la [Référence API](api.md) ; pour des configurations
d'automatisation domestique prêtes à l'emploi, consultez le [Guide d'intégration](integration.md).

---

## 11. Mode plein écran

Le bouton **Vollbild** masque l'en-tête, les boutons de création et le panneau de propriétés,
et agrandit le canevas pour remplir la fenêtre — utile lorsque le navigateur lui-même est
l'affichage. Un bouton **Zurueck** (retour) dans le coin quitte le plein écran. Ajouter
`?fullscreen` à l'URL (`http://192.168.1.42/?fullscreen`) ouvre la page directement en
mode plein écran.
