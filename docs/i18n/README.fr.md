<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Logo de NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Contrôle parental hors ligne pour la Nintendo Switch, avec une passerelle MQTT optionnelle pour Home Assistant et un écran de verrouillage plein écran.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#testé-avec)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#auteur-et-licence)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <strong>Français</strong> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control est un système de contrôle parental simple pour la Nintendo
Switch qui ne nécessite ni accès à Internet ni smartphone pour fonctionner. Ce
dépôt est un fork actif de
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) de
@TristanIsrael, construit sur la passerelle Home Assistant proposée par @duducs9
dans la [PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82).
La version actuelle est
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(changements dans le [Changelog](../../Changelog.md)). Le contrôle parental
fonctionne toujours **hors ligne et en local** sur la console ; la passerelle
réseau est optionnelle et désactivée par défaut.

Documentation (en anglais) : [manuel utilisateur](../manual.md) ·
[intégration Home Assistant](../home-assistant.md) ·
[démarrage rapide Home Assistant](../quick-start-home-assistant.md) ·
[API MQTT](../mqtt-api.md) · [notifications sans Home Assistant](../notifications.md) ·
[maintenance de ce fork](../MAINTAINING.md).

---

## Captures d'écran

| | |
|--|--|
| ![Menu principal de Tesla](../2025102321560900.jpg)<br>**Menu principal de Tesla** | ![Menu principal du contrôle parental](../2025102321561600.jpg)<br>**Menu principal du contrôle parental** |
| ![PIN administrateur](../2025102321562400.jpg)<br>**PIN administrateur** | ![Menu d'administration](../2025102321564400.jpg)<br>**Menu d'administration** |
| ![Réglage des limites](../2025102321565700.jpg)<br>**Réglage des limites** | |

---

## Fonctionnalités principales

Deux types d'utilisateurs : les **joueurs** (dont le temps de jeu est limité) et
l'**administrateur** (qui définit les règles, protégé par un PIN).

### Fonctionnalités du projet d'origine

- **Temps de jeu :** les joueurs consultent le temps joué et le temps restant
  (depuis 1.0) ; seul le temps passé dans un jeu en cours est compté, pas le
  menu HOME.
- **Blocage :** quand le temps est écoulé, le jeu est arrêté (depuis 1.0).
- **Notifications :** toutes les 15 minutes et chaque minute pendant les 5
  dernières minutes (depuis 1.2) ; historique d'utilisation (depuis 1.2).
- **PIN administrateur :** protège la configuration - *le PIN par défaut est
  A A A A* (depuis 1.0).
- **Règles :** activer ou désactiver le contrôle parental et les notifications,
  limites quotidiennes individuelles (depuis 1.3), heure du coucher (depuis
  2.1), plage de jeu avec heure de début au plus tôt et heure du coucher (depuis
  2.2), jeux bloqués par utilisateur (depuis 2.4), niveau de journalisation
  Debug/Information (depuis 1.2).
- **Langues :** anglais, français et chinois simplifié (depuis 2.3).
- **Home Assistant via MQTT** (depuis 2.5) : suivre l'utilisation, modifier les
  limites, accorder du temps supplémentaire pour la journée ; demandes de temps
  supplémentaire depuis la console avec octroi de 15, 30 ou 60 minutes et refus
  (depuis 2.6), traitées depuis la notification du téléphone (depuis 2.6.1).
  Les modifications à distance doivent être autorisées sur la console
  (`Remote settings`).

### Ajouts de ce fork

- **Pause temporaire (2.6.1-rs1) :** `Admin` (PIN) → `Pause until sleep`
  suspend le décompte et le blocage jusqu'à la mise en veille, l'extinction ou
  le redémarrage de la console. Elle n'existe qu'en RAM (jamais dans
  `settings.bin`) et n'est pas proposée du tout si le module de gestion de
  l'alimentation (`psc:m`, ID de module `0xA1`) ne peut pas être enregistré.
  Révocable depuis Home Assistant (`switch.pctrl_paused`).
- **Temps de jeu partagé entre consoles :** Home Assistant lit l'utilisation et
  écrit la limite et la plage de jeu de chaque utilisateur de chaque console
  (voir *Shared play time across consoles* dans
  [docs/home-assistant.md](../home-assistant.md)).
- **Suspendre au lieu de fermer (2.6.1-rs2) :** quand le temps est écoulé, le
  jeu est suspendu dans le menu HOME, sans perte de progression ; un jeu
  suspendu ne compte pas comme temps de jeu.
- **Toutes les langues de la console (2.6.1-rs2) :** espagnol, allemand,
  italien, portugais, néerlandais, russe, japonais, coréen et chinois
  traditionnel.
- **Écran de verrouillage plein écran (2.6.1-rs3) :** affiché quand la limite
  quotidienne est atteinte ou que la plage de jeu est terminée, avec
  `Request extra time`, `Sleep mode` (expérimental) et
  `Disable parental control` (PIN administrateur, pause temporaire). B, HOME et
  le combo de l'overlay ne le ferment pas ; le motif affiché suit les règles
  tant qu'il est à l'écran. Nécessite le menu Ultrahand de
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Aucun utilisateur sélectionné (2.6.1-rs4b) :** les forwarders homebrew, un
  jeu lancé en maintenant R (menu homebrew) et les premières minutes après le
  démarrage n'ont pas d'utilisateur ; les règles de l'utilisateur le plus
  restreint de la console s'appliquent et le temps est compté pour cet
  utilisateur. L'album (menu homebrew en mode applet) compte comme temps de jeu
  et est recouvert par l'écran de verrouillage quand le temps est écoulé.
- **Temps supplémentaire uniquement dans la plage de jeu (2.6.1-rs3) :** en
  dehors, la demande est refusée.
- **Temps supplémentaire modifiable (2.6.1-rs3) :**
  `number.pctrl_<uid>_bonus_today` (topic `bonus_set`) fixe les minutes
  supplémentaires du jour à une valeur exacte, de sorte que le temps
  supplémentaire retiré sur une console l'est aussi sur les autres.

La passerelle MQTT est un client MQTT standard : Home Assistant n'est pas
obligatoire. Tout client MQTT peut utiliser l'[API MQTT](../mqtt-api.md), un
[tableau de bord MQTT](../../tools/mqtt-dashboard.html) autonome est fourni, et
les notifications sans Home Assistant sont décrites dans le
[guide des notifications](../notifications.md) (ntfy/Telegram via un relais
Node-RED).

---

## Installation et prérequis

### Prérequis

- Une Switch sous le CFW **Atmosphère** (voir [Testé avec](#testé-avec)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (obligatoire depuis 2.0 ; consultez sa documentation pour l'installer et
  activer les notifications). Pour l'écran de verrouillage, le menu Ultrahand
  2.6.4 de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, joint à la release).
- Optionnel : Home Assistant **2026.5** ou ultérieur avec un broker MQTT, pour
  la passerelle.

### Téléchargement

Récupérez le paquet depuis la
[**release 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b) :

| Fichier | Contenu |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` et `INSTALL.txt` |
| `ovlmenu.ovl` | Menu Ultrahand 2.6.4 optionnel avec la demande de verrouillage, pour l'écran de verrouillage |
| `SHA256SUMS.txt` | SHA-256 des téléchargements |

Vérifiez les téléchargements avant de les copier :

    sha256sum -c SHA256SUMS.txt --ignore-missing

Les builds des commits plus récents sont l'artefact `nsparentalcontrol` du
[workflow Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Les releases du projet d'origine restent disponibles sur
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Installer ou mettre à jour

1. Installez Ultrahand Overlay.
2. **Décompressez la release à la racine de la carte SD**, pas dans
   `/atmosphere/contents/` : ses entrées sont relatives à la racine
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Copiez éventuellement `ovlmenu.ovl` dans `/switch/.overlays/` (il remplace le
   menu Ultrahand d'origine).
4. Redémarrez la console.

| Fichier | Destination | Description |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | Le cœur du système en tant que *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | Fichier de description pour Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Fichier obligatoire pour que le sysmodule démarre au boot |
| parental_control.ovl | /switch/.overlays | L'overlay (nécessite Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Modèle optionnel de la passerelle Home Assistant, désactivé. Copiez-le en `bridge.json` uniquement pour utiliser la passerelle |
| ovlmenu.ovl (optionnel, joint à la [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), compilé depuis [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Menu Ultrahand 2.6.4 avec la demande de verrouillage, pour l'écran de verrouillage plein écran. Remplace le menu d'origine |

> [!IMPORTANT]
> - Installez le **sysmodule et l'overlay du même paquet** : leurs commandes IPC
>   doivent correspondre.
> - N'écrasez jamais `/config/parental_control/settings.bin` ni `sessions.bin`
>   (PIN, limites et historique d'utilisation).
> - N'utilisez **pas** « Update Ultrahand » après avoir installé `ovlmenu.ovl` :
>   cela réinstalle le menu d'origine et l'écran de verrouillage ne s'affiche
>   plus (tout le reste continue de fonctionner).
> - Les overlays compilés avec une autre libultrahand (sys-clk, sys-patch...) ne
>   réagissent pas à la demande de verrouillage tant qu'ils sont ouverts :
>   masquez-les dans Ultrahand.

---

## Intégration Home Assistant

La passerelle provient de la
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) de
@duducs9 et est étendue dans ce fork. Référence complète :
[docs/home-assistant.md](../home-assistant.md) (entités, sécurité, limites),
pas à pas : [docs/quick-start-home-assistant.md](../quick-start-home-assistant.md),
topics bruts : [docs/mqtt-api.md](../mqtt-api.md).

La console est toujours le **client** MQTT (une connexion TCP sortante, aucun
port ouvert sur la console). Les entités sont créées par **MQTT discovery**,
sans YAML.

### Fichier de configuration

Copiez `config/parental_control/bridge.json.example` vers
`/config/parental_control/bridge.json` sur la carte SD et renseignez vos
valeurs (le fichier est rechargé automatiquement) :

```json
{
  "enabled": true,
  "remote_management": false,
  "broker_host": "<broker-ipv4>",
  "broker_port": 1883,
  "username": "<mqtt-user>",
  "password": "<mqtt-password>",
  "client_id": "<unique-client-id>",
  "base_topic": "pctrl",
  "discovery_prefix": "homeassistant",
  "token": "<random-token>",
  "state_interval_seconds": 30
}
```

- `broker_host` doit être une adresse IPv4 pointée ; TLS n'est pas pris en
  charge.
- `token` : de 16 à 128 caractères parmi `A-Z a-z 0-9 . _ -` ; la valeur
  d'exemple est refusée. Sans token valide, la passerelle est en lecture seule.
  Le token est stocké en clair et inclus dans le payload de discovery retenu :
  utilisez un compte dédié sur le broker et gardez le broker sur le LAN.
- Les écritures à distance nécessitent à la fois le token et l'autorisation sur
  la console : overlay → `Admin` (PIN) → `Remote settings` → `Allowed`. Le PIN
  administrateur n'est jamais publié et ne peut pas être modifié à distance.

### Entités

`<uid>` est l'UID du compte avec `_` au lieu de `:`.

| Entité | Type | Description |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minutes jouées aujourd'hui |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minutes restantes aujourd'hui (limite + bonus − utilisé) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Minutes supplémentaires accordées aujourd'hui |
| `number.pctrl_<uid>_limit` | number | Limite quotidienne, 0–1440 min, pas de 5 |
| `time.pctrl_<uid>_bedtime` | time | Heure du coucher (`00:00:00` = non définie) |
| `time.pctrl_<uid>_start` | time | Heure de début au plus tôt (`00:00:00` = non définie) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Ce fork : fixe les minutes supplémentaires du jour (peut les réduire, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Accorde 15, 30 ou 60 minutes supplémentaires pour aujourd'hui |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Un enfant attend plus de temps de jeu (détails dans les attributs) |
| `button.pctrl_extra_time_dismiss` | button | Rejette la demande de temps supplémentaire en attente |
| `switch.pctrl_enabled` | switch | Contrôle parental activé |
| `switch.pctrl_paused` | switch | Ce fork : pause temporaire jusqu'à la veille (créée uniquement avec un token valide) |
| `sensor.pctrl_current_user` | sensor | Utilisateur en train de jouer (`none` si inactif) |
| `sensor.pctrl_running_game` | sensor | Application en cours (`none` si inactif) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Modifications à distance autorisées |
| `sensor.pctrl_version` | sensor | Version du sysmodule |

Home Assistant 2026.5 ou ultérieur est requis pour les deux entités `time`.

### Commandes

Avec le `base_topic` par défaut ; chaque payload contient le token. Les
commandes ne doivent **pas** être retenues (les commandes retenues sont
ignorées).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 ou 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, ce fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 démarre, 0 termine la pause temporaire, ce fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Tous les messages sont en QoS 0 avec une session propre, donc une commande
envoyée pendant que la console est en veille est perdue : Home Assistant doit
renvoyer périodiquement les valeurs cibles, ou utiliser
`script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)), qui attend
que la console soit en ligne. Des fichiers Home Assistant prêts à l'emploi se
trouvent dans [`ha/`](../../ha/).

### Écrire les limites sans inonder l'écran

Chaque limite reçue par la console affiche **"<user> settings updated
remotely"** (l'intégration officielle de Nintendo fait de même sur ses
consoles). Recalculez chaque minute si vous voulez, mais n'**écrivez** une
limite que lorsque c'est utile :

| Cas | Utilisateurs | Quand |
|--|--|--|
| Plus de minutes, ou hors de la plage | tous | immédiatement |
| Un parent a modifié le budget ou accordé du temps supplémentaire | tous | immédiatement |
| Utilisateur en train de jouer (`sensor.pctrl_current_user`) | cet utilisateur | au démarrage, puis au plus toutes les 5 min et seulement si l'écart est de 2 min ou plus |
| Utilisateur qui ne joue pas | — | jamais |

Pièges rencontrés en pratique : la synchronisation de la console juste après
votre propre écriture n'est pas de l'activité ; `used` et `remaining` changent à
des secondes différentes, donc la cible oscille de ±1 (60 → 61 → 60) sauf si
vous tolérez 2 min d'écart ; un `time_pattern` plus un déclencheur d'état
s'exécutent deux fois par minute ; `sensor.pctrl_current_user` passe à `none`
toutes les quelques minutes. Détails dans *Writing limits without flooding the
screen* de [docs/home-assistant.md](../home-assistant.md).

Pour une console gérée par l'intégration officielle Nintendo, la même règle
s'applique avec une **tolérance d'1 minute** : son utilisation et le total
partagé se mettent à jour à des secondes différentes. De plus, quand la cible
dépend de deux capteurs, elle peut sauter pendant quelques millisecondes (60 →
69 → 60) le temps que l'un d'eux se mette à jour ; exigez qu'elle soit **stable
pendant ~10 s** avant d'écrire.

---

## Testé avec

**Nécessite un CFW (Atmosphère).**

| Firmware | Atmosphere | État |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Fonctionne |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Fonctionne (vérifié avec ce fork, 2.6.1-rs4b, avec le menu Ultrahand 2.6.4 de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) : écran de verrouillage, PIN administrateur, mode veille, temps supplémentaire et passerelle Home Assistant) |
| 21.2.0 | 1.10.2 | ✅ Fonctionne |
| 21.2.0 | 1.12.1 | ✅ Fonctionne |
| 23.0.1 | 1.12.1 | ✅ Fonctionne |

Seule la 21.1.0 a été testée avec ce fork ; les autres lignes proviennent du
tableau du projet d'origine (voir le [Changelog](../../Changelog.md)).

Lié avec :
- libnx 4.12.0-1
- libultrahand du fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (branche `rachosol/parental-lock`, Ultrahand 2.6.4 plus la demande de verrouillage)

---

## Architecture et technologies

- **Langage :** C++20 sur libnx, compilé avec devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`) : backend résident
  qui surveille l'utilisation des jeux, applique les règles de jeu et stocke les
  réglages et l'historique dans `/config/parental_control/` (`settings.bin`,
  `sessions.bin`, voir
  [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`) : overlay Tesla/Ultrahand pour l'information et la
  configuration, lié à libultrahand (sous-module
  [`libultrahand/`](../../libultrahand/)). Il ne lit jamais la base de
  données : il communique avec le sysmodule via le service IPC `pctrl`.
- **Passerelle MQTT** (`sysmodule/source/bridge/`) : optionnelle, s'exécute dans
  son propre thread du sysmodule, désactivée par défaut.
- **Surveillance de la veille** (`sysmodule/source/sleep_watcher.cpp`) : thread
  de gestion de l'alimentation qui met fin à la pause temporaire.
- **Écran de verrouillage :** le sysmodule crée
  `sdmc:/config/parental_control/lock.request` ; le menu Ultrahand patché ouvre
  `parental_control.ovl --lock`.

La liste des commandes IPC est dupliquée dans
`sysmodule/source/ipc/Command.hpp` et `overlay/src/Command.hpp` ; les deux enums
doivent rester identiques. Ce fork ajoute à la fin :

| Valeur | Commande | Argument / réponse |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8` : 1 démarre la pause, 0 la termine. Échoue si la pause n'est pas disponible |
| 39 | `GetTemporaryPauseStatus` | Réponse `u32` : bit 0 = en pause, bit 1 = pause disponible |
| 40 | `GetParentalLockState` | Réponse `u32` : bit 0 = écran de verrouillage actif, bit 1 = hors de la plage de jeu |
| 41 | `RequestSleep` | Met la console en veille, comme un appui court sur POWER. Échoue si ce n'est pas possible |

---

## Compiler depuis les sources

Prérequis : Linux avec la toolchain devkitPro **devkitA64** et **libnx**, et
Python 3 pour l'empaquetage. Les tests unitaires sur l'hôte ne nécessitent
qu'un compilateur C++20.

    git clone --recurse-submodules https://github.com/rachosol/NSParentalControl.git
    cd NSParentalControl
    bash scripts/setup-toolchain.sh     # Debian/Ubuntu: dkp-pacman + switch-dev
    export DEVKITPRO=/opt/devkitpro
    export PATH="$PATH:/opt/devkitpro/bin"

    make -C tests              # host unit tests
    make -C tests switch       # Switch cross-compile check
    make -C sysmodule          # -> sysmodule/out.nosync/exefs.nsp
    make -C overlay            # -> overlay/parental_control.ovl
    python3 scripts/package.py # -> dist/NSParentalControl-<version>-HA.zip

> **Remarque réseau :** `devkitpro.org` est protégé par Cloudflare et bloque les
> IP de sortie des centres de données / du cloud (HTTP 403). Lancez le script
> d'installation depuis une connexion normale (domicile / bureau). Étapes
> manuelles : [wiki devkitPro pacman](https://devkitpro.org/wiki/devkitPro_pacman).

Le paquet ne contient jamais le `bridge.json` réel, donc une mise à jour ne peut
pas écraser une configuration Home Assistant existante.

**CI :** [`.github/workflows/build.yml`](../../.github/workflows/build.yml)
s'exécute à chaque push, sur les pull requests et à la demande dans le conteneur
`devkitpro/devkita64` : tests, sysmodule, overlay et paquet, publiés comme
artefact `nsparentalcontrol`. Processus de release et règles de documentation :
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## Auteur et licence

Fork maintenu par **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Projet d'origine : [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
de @TristanIsrael ([fonctionnalités à venir](https://github.com/users/TristanIsrael/projects/6/views/1)).

Crédits :
- @TristanIsrael pour le [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) d'origine.
- @duducs9 pour la passerelle MQTT Home Assistant ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) sur laquelle ce fork est basé.
- @SciresM pour Atmosphère.
- @WerWolv pour la [bibliothèque Tesla](https://github.com/WerWolv/libtesla).
- @ppkantorski pour [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde pour le serveur IPC (issu de TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) pour les corrections de bugs et améliorations.
- **Brad Conte** pour les implémentations AES et SHA256 ([GitHub](https://github.com/B-Con/crypto-algorithms)) - sans licence.

Bibliothèques liées ou code réutilisé : Tesla, libNX, libultrahand, AES et
SHA256 de Brad Conte. Référence : https://github.com/switchbrew/switch-examples/tree/master

Le code source et les binaires sont sous [licence GPL v3](../../LICENSE)
([texte](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Vous pouvez :
- l'utiliser librement,
- le modifier.

Vous devez :
- partager vos modifications en faisant un commit sur ce dépôt ou sur votre propre fork.
- citer le projet d'origine dans vos forks.

Vous n'avez pas le droit de :
- fermer les sources,
- vendre le produit,
- réutiliser le code source dans un produit commercial.
