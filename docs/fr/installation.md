# Installation

[← Retour au manuel français](README.md)

## Table des matières

1. [Aperçu matériel](#1-aperçu-matériel)
2. [Cartes supportées](#2-cartes-supportées)
3. [Prérequis logiciels](#3-prérequis-logiciels)
4. [Clonage du dépôt](#4-clonage-du-dépôt)
5. [Compilation du firmware](#5-compilation-du-firmware)
6. [Flashage du firmware](#6-flashage-du-firmware)
7. [Flashage du système de fichiers](#7-flashage-du-système-de-fichiers-optionnel)
8. [Premier démarrage — portail captif WiFi](#8-premier-démarrage--portail-captif-wifi)
9. [Accès à l'interface Web](#9-accès-à-linterface-web)
10. [Réinitialisation des identifiants WiFi](#10-réinitialisation-des-identifiants-wifi)

---

## 1. Aperçu matériel

ESP.IoT.Display fonctionne sur une large gamme de cartes de développement de la famille ESP32
équipées d'un écran OLED ou LCD monochrome. Toutes les affectations de broches spécifiques à chaque
carte (SDA, SCL, RST, Vext) sont définies via les drapeaux de compilation `platformio.ini` — le
code source du firmware est indépendant de la carte.

Les deux plateformes de référence testées sur le matériel sont :

- **TTGO LoRa32 v1** (ESP32, SSD1306 128×64 intégré) — carte de référence principale pour le
  développement et la production.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, SSD1306 128×64 intégré) — deuxième plateforme testée ;
  la gestion de l'alimentation RST et Vext pour l'OLED est assurée automatiquement par le firmware.

Schémas de brochage matériel :

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Cartes supportées

Les 14 environnements PlatformIO définis dans `platformio.ini` :

| Carte | Affichage | Env PlatformIO | Remarques |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Env par défaut ; carte de test principale |
| Carte ESP32 dev | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | esp32dev générique, SDA=21 SCL=22 |
| Carte ESP32 dev | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Courant sur les modules OLED 1,3" bon marché |
| Carte ESP32 dev | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Affichage compact 0,91" |
| Carte ESP32-S3 dev | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC activé ; SDA=8 SCL=9 |
| Carte ESP32-C3 dev | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | Cœur RISC-V ; USB CDC activé ; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Ancienne révision ESP32 ; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3 ; Vext+RST gérés par le firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | Radio LoRa présente ; seul l'OLED est utilisé |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262 ; seul l'OLED est utilisé |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | OLED intégré ; SDA=5 SCL=4 |
| Wemos D1 Mini + module | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266 ; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + shield OLED Wemos |
| Carte ESP32 dev | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | Affichage SPI ; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> D'autres cartes sont les bienvenues — consultez [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Prérequis logiciels

| Outil | Version | Requis pour |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Compilation et flashage |
| VSCode + extension PlatformIO | toute | Alternative GUI optionnelle à PIO Core |
| Python | 3.11+ | Scripts de test et scripts utilitaires dans `scripts/` |
| MinGW / GCC (Windows) | toute | Optionnel — tests unitaires natifs (`pio test -e native`) |

PlatformIO Core peut être installé de manière autonome (sans IDE requis) :

```bash
pip install platformio
```

Vous pouvez également installer l'extension **PlatformIO IDE** dans VSCode et utiliser le terminal
intégré pour toutes les commandes `pio`.

---

## 4. Clonage du dépôt

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Toutes les commandes suivantes supposent que le répertoire racine du projet est le répertoire de travail.

---

## 5. Compilation du firmware

Compilez un environnement spécifique :

```bash
pio run -e ttgo-lora32
```

Remplacez `ttgo-lora32` par n'importe quel environnement du tableau ci-dessus. Le résultat de la
compilation (`.pio/build/<env>/firmware.bin`) est créé automatiquement.

Pour compiler tous les environnements en une seule fois :

```bash
pio run
```

L'environnement par défaut (`ttgo-lora32`) est compilé lorsque vous exécutez `pio run` sans
l'option `-e`.

---

## 6. Flashage du firmware

```bash
pio run -e <env> -t upload
```

**Windows** — si PlatformIO ne détecte pas automatiquement le port COM, spécifiez-le
explicitement :

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — utilisez le chemin du périphérique :

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**Les cartes ESP32-S3** (p. ex. `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) peuvent nécessiter
d'entrer manuellement en mode téléchargement si le circuit d'auto-réinitialisation n'est pas présent :
maintenez le bouton **BOOT** enfoncé, appuyez brièvement sur **RST**, puis relâchez **BOOT**.
Le téléchargement démarre automatiquement une fois que la puce est en mode téléchargement.

---

## 7. Flashage du système de fichiers (optionnel)

L'interface web n'est **pas** un fichier séparé sur l'appareil — elle est compressée et
intégrée directement dans le firmware (PROGMEM) par `scripts/gen_html_content.py`
au moment de la compilation. Un flashage normal du firmware (`-t upload`) inclut donc déjà
l'interface web complète, et l'ouverture de `http://<ip>/` ne retourne jamais d'erreur `404`.

La partition LittleFS est utilisée uniquement pour stocker la configuration des éléments
(`/config.json`). Sur ESP32 / ESP32-S3 / ESP32-C3, le firmware formate automatiquement cette
partition au premier démarrage (`LittleFS.begin(true)`) — aucune action n'est nécessaire.

Sur les cartes **ESP8266**, LittleFS n'est pas formaté automatiquement. Flasher une image
du système de fichiers une fois garantit que la configuration peut être sauvegardée dès le
premier démarrage :

```bash
pio run -e <env> -t uploadfs
```

C'est la seule situation dans laquelle `uploadfs` est nécessaire. Le contenu du répertoire
`data/` est uniquement une source au moment de la compilation et n'est pas lu par le firmware
à l'exécution.

---

## 8. Premier démarrage — portail captif WiFi

Au tout premier démarrage (ou après une réinitialisation des identifiants), l'appareil ne peut rejoindre
aucun réseau WiFi car aucun n'a encore été configuré. Il bascule en mode point d'accès et exécute
un portail captif :

1. L'appareil ouvre un **point d'accès WiFi ouvert** nommé **`ESP32-Display`**.
2. Connectez-vous à celui-ci depuis votre téléphone, ordinateur portable ou tablette — aucun mot de passe requis.
3. Une page de portail captif s'ouvre automatiquement. Si elle n'apparaît pas dans quelques
   secondes, ouvrez un navigateur et accédez à `http://192.168.4.1`.
4. Appuyez sur **Configure WiFi**.
5. Sélectionnez votre réseau domicile/bureau dans la liste de recherche, saisissez le mot de passe et
   appuyez sur **Save**.
6. L'appareil redémarre et rejoint votre réseau WiFi.
7. L'OLED affiche l'adresse IP attribuée (p. ex. `192.168.1.42`).

![OLED affichant l'adresse IP de l'appareil après le premier démarrage](../img/display/heltec-default.png)

---

## 9. Accès à l'interface Web

Une fois que l'appareil a une adresse IP (visible sur l'OLED), ouvrez un navigateur web sur
n'importe quel appareil du même réseau et accédez à :

```
http://<ip-depuis-oled>/
```

Ajoutez cette URL en favori — l'IP est généralement stable si votre routeur attribue des adresses
par adresse MAC.

---

## 10. Réinitialisation des identifiants WiFi

Si vous devez déplacer l'appareil vers un autre réseau ou si les identifiants stockés
sont incorrects, la méthode de réinitialisation la plus simple consiste à **effacer la partition LittleFS** et
à re-flasher à la fois le firmware et le système de fichiers :

```bash
# Effacer complètement la flash (remplace toutes les partitions)
pio run -e <env> -t erase

# Ensuite flasher le firmware + le système de fichiers à neuf
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Après l'effacement, l'appareil effectue à nouveau une configuration via le portail captif au premier démarrage.

Une réinitialisation WiFi par bouton (maintenir FLASH/BOOT pendant 3 s au démarrage) est prévue pour
une future version. Pour l'instant, la méthode d'effacement et de re-flashage est la procédure supportée.
