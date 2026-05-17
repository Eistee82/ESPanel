# Guide d'intégration

[← Retour au manuel français](README.md)

Connectez ESP.IoT.Display à un système domotique en envoyant des valeurs aux éléments
d'affichage à chaque changement d'une valeur source. Chaque intégration repose sur les mêmes
deux principes :

- **Créer l'élément une seule fois** — dans l'interface Web ou via `POST /api/elements`.
  L'élément conserve sa position, sa police et son type.
- **Envoyer la valeur à chaque changement** — envoyez `POST /api/value/<name>` (ou un message
  WebSocket) avec la nouvelle valeur. Les éléments texte reçoivent une chaîne ; les éléments
  barre reçoivent un nombre entre `0.0` et `1.0`.

Les fichiers prêts à l'emploi pour chaque plateforme ci-dessous se trouvent dans le répertoire
[`examples/`](../../examples/) du dépôt.

## Table des matières

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Notes sur la persistance et la fréquence de mise à jour](#4-notes-sur-la-persistance-et-la-fréquence-de-mise-à-jour)

---

## 1. ioBroker

ioBroker envoie des valeurs d'état à l'affichage depuis un script JavaScript.

**Prérequis**

- L'adaptateur **JavaScript** (Script Engine) est installé.
- Les éléments d'affichage que vous souhaitez alimenter existent déjà — créez-les d'abord
  dans l'interface Web (par exemple un élément `text` nommé `temp`).

**Étapes**

1. Dans l'interface d'administration ioBroker, ouvrez **Scripts**.
2. Créez un nouveau script de type **JavaScript**.
3. Collez le contenu de [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Définissez `ESP32_IP` avec l'adresse IP de votre appareil.
5. Modifiez la liste `MAPPINGS` — une entrée par état ioBroker → élément d'affichage.
6. Sauvegardez et démarrez le script.

**Exemple minimal**

```javascript
const ESP32_IP = '192.168.1.42';

on({ id: 'javascript.0.example.temperature', change: 'any' }, (obj) => {
    const value = parseFloat(obj.state.val).toFixed(1) + ' °C';
    httpPost('http://' + ESP32_IP + '/api/value/temp',
        JSON.stringify({ value: value }),
        { headers: { 'Content-Type': 'application/json' } },
        (err) => { if (err) log('ESP display: ' + err, 'warn'); });
});
```

Pour un élément barre, envoyez un nombre entre `0.0` et `1.0` au lieu d'une chaîne :

```javascript
// batterie 0–100 % → remplissage barre 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

L'interface Web affiche également une zone **ioBroker Blockly Tipp** (dans le testeur d'API
intégré) avec l'appel HTTP POST exact pour un bloc Blockly.

---

## 2. Home Assistant

Home Assistant utilise un `rest_command` pour envoyer des valeurs et, optionnellement, un
capteur `rest` pour lire les informations du firmware de l'appareil.

**Envoyer des valeurs — `configuration.yaml`**

```yaml
rest_command:
  esp_display_set_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value": "{{ value }}"}'

  esp_display_set_battery:
    url: "http://192.168.1.42/api/value/battery"
    method: POST
    content_type: "application/json"
    payload: '{"value": {{ value }}}'
```

**Lire les informations du firmware comme capteur — `configuration.yaml`**

```yaml
sensor:
  - platform: rest
    name: "ESP Display Firmware"
    resource: "http://192.168.1.42/api/info"
    value_template: "{{ value_json.version }}"
    json_attributes:
      - board
      - displayDriver
      - width
      - height
    scan_interval: 3600
```

**L'appeler depuis une automatisation — `automation.yaml`**

```yaml
- alias: "ESP Display — température du salon"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — niveau de batterie"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Après avoir modifié le YAML, rechargez-le depuis Outils de développement → YAML, ou
redémarrez Home Assistant.

---

## 3. Node-RED

Un flux Node-RED transforme toute valeur entrante en un appel `POST /api/value/<name>`.

**Structure du flux**

```
[ déclencheur ] → [ fonction : formater ] → [ requête http : POST ]
```

- **Déclencheur** — un nœud `inject` pour les tests, ou un nœud `mqtt in` / capteur en
  production.
- **Fonction** — enveloppe la valeur dans le corps de la requête :

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **Requête HTTP** — méthode `POST`, URL `http://192.168.1.42/api/value/temp`.

Importez le flux prêt à l'emploi depuis
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) via le menu Node-RED →
**Import**. Ajustez ensuite l'adresse IP et le nom de l'élément.

Pour les mises à jour à haute fréquence, utilisez un nœud **websocket out** pointant vers
`ws://192.168.1.42/ws` et envoyez `{ "name": "temp", "value": "…" }` à la place.

---

## 4. Notes sur la persistance et la fréquence de mise à jour

- **Persistance** — `POST /api/value/<name>` et les mises à jour WebSocket modifient
  l'affichage immédiatement mais ne sont **pas** écrits en flash. Après un redémarrage,
  l'élément affiche sa dernière valeur *sauvegardée*. Appelez `POST /api/save` si vous
  souhaitez que les dernières valeurs envoyées survivent à un redémarrage — mais faites-le
  avec parcimonie, car la flash a un budget limité de cycles d'écriture.
- **Fréquence de mise à jour** — gardez les envois de valeurs à un rythme raisonnable ;
  quelques fois par seconde est bien. Pour des rafales plus rapides que ~10 Hz, préférez
  le point d'accès WebSocket — voir
  [Référence API — WebSocket](api.md#12-websocket).
- **Pas d'authentification** — l'appareil n'a pas de contrôle d'accès. Utilisez-le
  uniquement sur un réseau local de confiance. Voir [SECURITY.md](../../SECURITY.md).
