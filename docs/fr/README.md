# ESP.IoT.Display — Manuel utilisateur (Français)

[← Retour au README du dépôt](../../README.md)

## Table des matières

1. [Installation](installation.md) — cartes supportées, compilation, flashage, premier démarrage
2. [Guide de l'interface Web](webui.md) — présentation complète de chaque écran et contrôle
3. [Référence API](api.md) — protocole REST + WebSocket avec exemples
4. [Référence des éléments](elements.md) — toutes les propriétés de chaque type d'élément
5. [Guide d'intégration](integration.md) — ioBroker, Home Assistant, Node-RED
6. [FAQ / Dépannage](faq.md)

## Qu'est-ce qu'ESP.IoT.Display ?

Un contrôleur d'affichage monochrome configurable pour les microcontrôleurs ESP32 / ESP32-S3 / ESP32-C3 /
ESP8266 équipés d'un écran OLED ou LCD. Configurez entièrement ce que l'affichage
montre depuis un navigateur web — pas besoin de re-flasher le firmware pour modifier le contenu.
Envoyez des mises à jour en direct depuis n'importe quel système externe via une API REST ou WebSocket.

Fonctionnalités principales :

- Affichages supportés : SSD1306, SH1106, SH1107, SSD1309 (I2C) et PCD8544 / Nokia
  5110 (SPI)
- 14 profils de compilation PlatformIO prêts à l'emploi couvrant les cartes de développement populaires
- Mise en page basée sur des éléments : texte, graphique en barres, rectangle, ligne et icône de signal WiFi
- Cinq éléments système à mise à jour automatique (IP, RSSI, durée de fonctionnement, date/heure, icône WiFi)
- Configuration persistante stockée dans LittleFS — survit aux redémarrages et aux cycles d'alimentation
- Configuration WiFi au premier démarrage via portail captif — pas d'identifiants codés en dur
- API REST avec CORS pour l'intégration avec ioBroker, Home Assistant, Node-RED,
  des scripts Python, et tout système capable d'envoyer des requêtes HTTP
- Point d'accès WebSocket pour des envois de valeurs à faible latence et haute fréquence
- Aperçu en direct pixel-parfait dans l'interface web, mis à jour en temps réel

## Langues disponibles

[🇬🇧 English](../en/README.md) ·
[🇩🇪 Deutsch](../de/README.md) ·
[🇷🇺 Русский](../ru/README.md) ·
[🇵🇹 Português](../pt/README.md) ·
[🇳🇱 Nederlands](../nl/README.md) ·
🇫🇷 **Français** (ce document) ·
[🇮🇹 Italiano](../it/README.md) ·
[🇪🇸 Español](../es/README.md) ·
[🇵🇱 Polski](../pl/README.md) ·
[🇺🇦 Українська](../uk/README.md) ·
[🇨🇳 中文](../zh-cn/README.md)

## Démarrage rapide (30 secondes)

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32 -t upload
# ESP8266 uniquement — formate LittleFS pour que la configuration soit persistante :
# pio run -e ttgo-lora32 -t uploadfs
```

Après le premier flashage, connectez-vous au point d'accès WiFi `ESP32-Display` et
suivez la configuration du portail captif pour rejoindre votre réseau. L'adresse IP de
l'appareil s'affiche alors sur l'OLED ; ouvrez `http://<ip>/` dans un navigateur pour
commencer à configurer votre affichage.

Consultez [Installation](installation.md) pour le guide de configuration complet incluant les cartes
supportées et le câblage de l'affichage.
