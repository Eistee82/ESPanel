# Référence des éléments

[← Retour au manuel français](README.md)

## Table des matières

1. [Propriétés communes](#1-propriétés-communes)
2. [Élément text](#2-élément-text)
3. [Élément bar](#3-élément-bar)
4. [Élément rect](#4-élément-rect)
5. [Élément line](#5-élément-line)
6. [Élément wifi_icon](#6-élément-wifi_icon)
7. [Éléments système](#7-éléments-système)

---

## 1. Propriétés communes

Ces propriétés sont présentes sur chaque élément quel que soit son type :

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `name` | string | — (obligatoire) | Identifiant unique. Utilisé comme segment d'URL dans les appels REST. |
| `type` | string | — (obligatoire) | L'un de : `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Bord gauche de l'élément en pixels d'affichage. L'origine (0, 0) est le coin supérieur gauche. |
| `y` | integer | `0` | Bord supérieur de l'élément en pixels d'affichage. |
| `visible` | boolean | `true` | Quand `false`, l'élément occupe sa position mais n'est pas rendu. |
| `isSystem` | boolean | `false` | Défini à `true` pour les éléments gérés par le système (`sys_*`). Les éléments système sont automatiquement recréés au démarrage s'ils sont manquants. |

Les noms d'éléments sont sensibles à la casse et doivent être uniques dans toute la liste
d'éléments. Les noms commençant par `sys_` sont réservés aux éléments système.

---

## 2. Élément `text`

Affiche une chaîne UTF-8 sur l'écran en utilisant l'une des cinq polices bitmap monochromes
intégrées de U8g2.

### Propriétés

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `fontSize` | string | `"small"` | Identifiant de taille de police. Voir le tableau ci-dessous. |
| `value` | string | `""` | La chaîne de texte à afficher. |
| `format` | string | (absent) | Modèle de format strftime. Utilisé par `sys_datetime` pour afficher la date/heure actuelle. N'a aucun effet sur les éléments texte utilisateur (définissez directement `value`). |
| `align` | string | `"left"` | Alignement du texte : `"left"`, `"center"` ou `"right"`. L'alignement est relatif à la position x de l'élément. |

### Tailles de police

Chaque valeur de `fontSize` sélectionne une police bitmap U8g2 fixe intégrée dans le firmware :

| `fontSize` | Police U8g2 | Taille de cellule | Utilisation typique |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Lignes de statut denses, étiquettes |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Par défaut ; environ 6 lignes sur un affichage de 64 px |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Valeurs lisibles |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Lectures prominentes |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px de hauteur | Valeur unique importante (p. ex. température) |

Les polices `tiny` à `large` sont à largeur fixe — le nom encode la taille de cellule en
pixels ; `xlarge` utilise la grande police d'affichage `logisoso32`.

### Exemple JSON

```json
{
  "name": "temp",
  "type": "text",
  "x": 0,
  "y": 48,
  "visible": true,
  "isSystem": false,
  "fontSize": "large",
  "value": "22.4 °C",
  "align": "left"
}
```

### Exemple de format sys_datetime

```json
{
  "name": "sys_datetime",
  "type": "text",
  "x": 0,
  "y": 36,
  "visible": true,
  "isSystem": true,
  "fontSize": "small",
  "value": "NTP...",
  "format": "%H:%M %d.%m.",
  "align": "left"
}
```

---

## 3. Élément `bar`

Affiche une barre de progression rectangulaire qui se remplit d'une extrémité vers l'autre
en fonction d'une valeur flottante normalisée.

### Propriétés

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `width` | integer | `20` | Largeur totale de la barre en pixels. |
| `height` | integer | `8` | Hauteur totale de la barre en pixels. |
| `direction` | string | `"horizontal"` | Direction de remplissage : `"horizontal"` (de gauche à droite) ou `"vertical"` (de bas en haut). |
| `value` | float | `0.0` | Niveau de remplissage, limité à `[0.0, 1.0]`. `0.0` = vide, `1.0` = complètement rempli. |

Le contour de la barre est toujours dessiné ; le remplissage est proportionnel à `value`.

### Exemple JSON

```json
{
  "name": "cpu_load",
  "type": "bar",
  "x": 10,
  "y": 55,
  "visible": true,
  "isSystem": false,
  "width": 108,
  "height": 6,
  "direction": "horizontal",
  "value": 0.42
}
```

---

## 4. Élément `rect`

Affiche un rectangle rempli ou encadré, optionnellement avec des coins arrondis.

### Propriétés

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `width` | integer | `20` | Largeur du rectangle en pixels. |
| `height` | integer | `10` | Hauteur du rectangle en pixels. |
| `filled` | boolean | `false` | Quand `true`, l'intérieur du rectangle est rempli de pixels blancs. Quand `false`, seul le contour est dessiné. |
| `radius` | integer | `0` | Rayon des coins en pixels. `0` = coins carrés. Les valeurs supérieures à la moitié de la plus petite dimension sont limitées par U8g2. |

### Exemple JSON

```json
{
  "name": "border",
  "type": "rect",
  "x": 0,
  "y": 0,
  "visible": true,
  "isSystem": false,
  "width": 128,
  "height": 64,
  "filled": false,
  "radius": 4
}
```

---

## 5. Élément `line`

Affiche une ligne horizontale ou verticale de longueur fixe.

### Propriétés

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `length` | integer | `20` | Longueur de la ligne en pixels. |
| `direction` | string | `"horizontal"` | Orientation : `"horizontal"` (s'étend vers la droite depuis x,y) ou `"vertical"` (s'étend vers le bas depuis x,y). |

La ligne est tracée depuis (x, y) dans la direction spécifiée. Elle fait toujours 1 pixel
de large (la largeur de ligne minimale de U8g2).

### Exemple JSON

```json
{
  "name": "divider",
  "type": "line",
  "x": 0,
  "y": 46,
  "visible": true,
  "isSystem": false,
  "length": 128,
  "direction": "horizontal"
}
```

---

## 6. Élément `wifi_icon`

Affiche un glyphe d'intensité de signal WiFi dont le nombre de barres est automatiquement
sélectionné en fonction de la valeur RSSI actuelle. L'élément est principalement utilisé par
l'élément système `sys_wifi` mais peut également être placé manuellement.

### Propriétés

| Propriété | Type | Défaut | Description |
|---|---|---|---|
| `width` | integer | `14` | Largeur de la boîte englobante du glyphe en pixels. |
| `height` | integer | `12` | Hauteur de la boîte englobante du glyphe en pixels. |

### Seuils RSSI

| RSSI | Glyphe |
|---|---|
| > −50 dBm | 4 barres (fort) |
| > −65 dBm | 3 barres (moyen) |
| > −80 dBm | 2 barres (faible) |
| ≤ −80 dBm | 1 barre (mauvais / déconnecté) |

Le glyphe est dessiné par le moteur d'affichage du firmware en utilisant le RSSI en direct au
moment du rendu ; l'élément lui-même ne stocke aucune valeur RSSI.

### Exemple JSON

```json
{
  "name": "sys_wifi",
  "type": "wifi_icon",
  "x": 114,
  "y": 0,
  "visible": true,
  "isSystem": true,
  "width": 14,
  "height": 12
}
```

---

## 7. Éléments système

Les éléments système sont créés automatiquement au premier démarrage par
`ConfigManager::createDefaults()` et ré-assurés à chaque démarrage suivant par
`ensureSystemElements()`. Leurs positions et propriétés par défaut :

| Nom | Type | x | y | Police | Valeur par défaut | Remarques |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Mis à jour avec l'IP de l'appareil lors de la connexion WiFi |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Mis à jour avec la lecture RSSI en direct |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Temps écoulé depuis le dernier démarrage |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Date/heure via NTP ; format `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | En haut à droite ; 14×12 px ; glyphe RSSI automatique |

Pour les détails complets du comportement, voir [Interface Web — Éléments système](webui.md#7-éléments-système).

Vous pouvez repositionner ou masquer n'importe quel élément système via `PUT /api/elements/<name>`
sans affecter ses mises à jour de valeurs automatiques. Par exemple, pour déplacer `sys_ip`
en bas de l'écran :

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
