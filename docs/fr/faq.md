# FAQ / Dépannage

[← Retour au manuel français](README.md)

---

## L'interface web ne se charge pas / la page est vierge

L'interface web est intégrée directement dans le firmware (PROGMEM), de sorte qu'un flashage
réussi du firmware l'inclut toujours — `http://<ip>/` ne retourne jamais d'erreur `404`.

Si la page ne se charge pas du tout :

1. Confirmez que l'appareil est sur votre réseau — son IP est affichée sur l'OLED. Pingez-le.
2. Assurez-vous d'utiliser `http://` et non `https://` — le firmware sert uniquement en HTTP
   simple.
3. Certains navigateurs mettent en cache une ancienne page. Rechargez avec un contournement
   du cache (Ctrl+F5).

Si la page se charge mais que le canevas d'aperçu en direct reste noir, le sous-système
d'affichage du firmware peut ne pas s'être initialisé — éteignez et rallumez l'appareil.

---

## L'affichage reste vierge après le flashage

Causes possibles :

1. **Mauvais environnement PlatformIO** — vérifiez que l'env que vous avez compilé correspond à votre
   matériel. Chaque env définit le pilote d'affichage et les numéros de broches via les drapeaux de
   compilation. Consultez le [tableau des cartes supportées](installation.md#2-cartes-supportées).

2. **Incompatibilité de broches sur une carte générique** — si vous utilisez un ESP32 nu avec un
   OLED externe, vérifiez que votre câblage SDA et SCL correspond aux valeurs `PIN_SDA` /
   `PIN_SCL` dans `platformio.ini` pour votre env choisi.

3. **Cartes Heltec (V2 / V3)** — l'OLED Heltec nécessite une impulsion de réinitialisation matérielle
   et l'activation de l'alimentation Vext avant de répondre. Les deux sont gérés
   automatiquement par le firmware pour tous les environnements `heltec-*` — aucune action
   utilisateur n'est requise. Si vous utilisez un env personnalisé pour une carte Heltec,
   assurez-vous que `BOARD_HELTEC_WIFI_KIT_32_V2` ou `BOARD_HELTEC_WIFI_KIT_32_V3` est
   défini dans vos drapeaux de compilation afin que le firmware applique la séquence de
   démarrage correcte.

---

## Le WiFi ne se connecte jamais / le portail captif n'apparaît pas

1. Connectez-vous au point d'accès WiFi ouvert `ESP32-Display` depuis un téléphone ou un ordinateur portable.
2. Si le portail captif ne s'affiche pas automatiquement, ouvrez un navigateur et accédez à
   `http://192.168.4.1`.
3. Sélectionnez **Configure WiFi**, choisissez votre réseau, saisissez le mot de passe et sauvegardez.

Si le portail a déjà été rejeté avec des identifiants incorrects, l'appareil continuera à
tenter de se connecter et ne rouvrira pas le portail de lui-même. Pour réinitialiser les
identifiants stockés, effacez la flash et re-flashez :

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Une réinitialisation déclenchée par bouton (maintenir BOOT/FLASH pendant 3 s au démarrage)
est prévue pour une future version du firmware.

---

## Un élément que j'ai créé disparaît après le redémarrage de l'appareil

Les modifications envoyées via **WebSocket** ou **`POST /api/value/<name>`** mettent à jour
l'affichage en temps réel mais ne sont pas automatiquement sauvegardées en flash. Appelez
`POST /api/save` (ou cliquez sur le bouton **Sauvegarder** dans l'interface web) pour persister
l'état actuel :

```bash
curl -X POST http://192.168.1.42/api/save
```

Les modifications effectuées via `POST /api/elements`, `PUT /api/elements/<name>` et
`DELETE /api/elements/<name>` sont sauvegardées automatiquement dans LittleFS — aucun
appel de sauvegarde explicite n'est nécessaire pour ces opérations.

---

## Combien d'éléments puis-je ajouter ?

Le firmware impose une limite de **20 éléments** (`MAX_ELEMENTS` défini dans
`include/config_manager.h`). Cela inclut les éléments système (dont il y en a
5 par défaut). Vous pouvez donc ajouter jusqu'à **15 éléments définis par l'utilisateur** en
plus des éléments système par défaut.

Si `POST /api/elements` retourne **507 Insufficient Storage**, la limite a été atteinte.
Supprimez un élément existant avant d'en ajouter un nouveau.

---

## Puis-je utiliser un affichage 128×32, 64×48 ou connecté en SPI ?

Oui. Sélectionnez l'environnement PlatformIO approprié pour votre affichage :

| Affichage | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Consultez le [tableau complet des cartes supportées](installation.md#2-cartes-supportées) pour
les 14 environnements et leurs affectations de broches.

---

## Puis-je utiliser un écran TFT couleur ou E-Paper ?

Pas pour le moment. Le firmware utilise le tampon d'affichage monochrome 1 bpp de U8g2 ; les
affichages couleur nécessitent un format de pixel et un modèle d'espace colorimétrique
fondamentalement différents. La prise en charge du E-Paper n'est pas non plus actuellement
implémentée en raison des exigences différentes en matière de cycle de rafraîchissement.

La prise en charge de technologies d'affichage supplémentaires est suivie comme travail futur.
Les pull requests sont les bienvenues — consultez [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Quelle langue est la documentation principale / officielle ?

**L'anglais** (`docs/en/`) est la version principale. Toutes les autres versions linguistiques dans
`docs/<lang>/` sont traduites à partir de l'anglais et maintenues à jour dans la mesure du possible.
Si vous trouvez une divergence entre une traduction et la version anglaise, la version anglaise
est correcte.

Les contributions pour traduire ou mettre à jour la documentation dans d'autres langues sont
les bienvenues sous forme de pull requests.

---

## Comment trouver l'adresse IP de l'appareil après le premier démarrage ?

Une fois la configuration via le portail captif terminée, l'appareil redémarre, se connecte à
votre réseau WiFi et affiche son adresse IP attribuée sur l'OLED (rendue par l'élément système
`sys_ip` en haut à gauche de l'écran, p. ex. `192.168.1.42`).

Ouvrez `http://<cette-ip>/` dans un navigateur sur le même réseau pour accéder à l'interface web.

Si l'OLED est endommagé ou ne s'affiche pas, vous pouvez trouver l'IP de l'appareil via le
tableau des clients DHCP de votre routeur — recherchez un appareil nommé `ESP32-Display` ou
avec le préfixe MAC d'Espressif Systems.

---

## La connexion WebSocket se coupe continuellement

Le gestionnaire WebSocket du firmware appelle `ws.cleanupClients()` à chaque itération de la
boucle pour libérer les connexions obsolètes. Si vous envoyez des mises à jour très
rapidement depuis un script externe (p. ex. plus rapidement que ~10 Hz), essayez de :

- Regrouper plusieurs mises à jour de propriétés dans un seul message JSON plutôt que
  d'envoyer des messages séparés pour chaque propriété.
- Ajouter un court délai entre les messages (au moins 50–100 ms par message depuis un
  seul client).
- Utiliser l'API REST (`POST /api/value/<name>`) plutôt que WebSocket pour les mises à jour
  peu fréquentes — cela ajoute légèrement plus de surcharge par appel mais est plus
  tolérant aux trafics en rafale.

---

## Où puis-je signaler un bogue ou demander une fonctionnalité ?

Ouvrez un ticket sur le dépôt GitHub :
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Pour les problèmes de sécurité, lisez [SECURITY.md](../../SECURITY.md) avant de publier
publiquement.
