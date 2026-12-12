<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Logo von NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Offline-Jugendschutz für die Nintendo Switch, mit optionaler MQTT-Brücke zu Home Assistant und einem Vollbild-Sperrbildschirm.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#getestet-mit)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#autor-und-lizenz)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <strong>Deutsch</strong> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control ist ein einfaches Jugendschutzsystem für die Nintendo
Switch, das weder Internetzugang noch ein Smartphone benötigt. Dieses
Repository ist ein aktiver Fork von
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) von
@TristanIsrael und baut auf der Home-Assistant-Brücke auf, die @duducs9 in
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)
vorgeschlagen hat. Die aktuelle Version ist
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(Änderungen im [Changelog](../../Changelog.md)). Der Jugendschutz arbeitet
weiterhin **offline und lokal** auf der Konsole; die Netzwerkbrücke ist
optional und standardmäßig deaktiviert.

Dokumentation (auf Englisch): [Benutzerhandbuch](../manual.md) ·
[Home-Assistant-Integration](../home-assistant.md) ·
[Schnellstart mit Home Assistant](../quick-start-home-assistant.md) ·
[MQTT-API](../mqtt-api.md) · [Benachrichtigungen ohne Home Assistant](../notifications.md) ·
[Pflege dieses Forks](../MAINTAINING.md).

---

## Screenshots

| | |
|--|--|
| ![Tesla-Hauptmenü](../2025102321560900.jpg)<br>**Tesla-Hauptmenü** | ![Hauptmenü des Jugendschutzes](../2025102321561600.jpg)<br>**Hauptmenü des Jugendschutzes** |
| ![Admin-PIN](../2025102321562400.jpg)<br>**Admin-PIN** | ![Admin-Menü](../2025102321564400.jpg)<br>**Admin-Menü** |
| ![Einstellung der Limits](../2025102321565700.jpg)<br>**Einstellung der Limits** | |

---

## Hauptfunktionen

Zwei Arten von Benutzern: **Spieler** (deren Spielzeit begrenzt ist) und der
**Administrator** (der die Regeln festlegt, durch eine PIN geschützt).

### Funktionen des Originalprojekts

- **Spielzeit:** Spieler sehen die gespielte und die verbleibende Zeit (seit
  1.0); gezählt wird nur die Zeit in einem laufenden Spiel, nicht das
  HOME-Menü.
- **Sperre:** Wenn die Zeit abgelaufen ist, wird das Spiel beendet (seit 1.0).
- **Benachrichtigungen:** alle 15 Minuten und in den letzten 5 Minuten jede
  Minute (seit 1.2); Nutzungsverlauf (seit 1.2).
- **Admin-PIN:** schützt die Einstellungen - *Standard-PIN ist A A A A* (seit
  1.0).
- **Regeln:** Jugendschutz und Benachrichtigungen ein- oder ausschalten,
  individuelle Tageslimits (seit 1.3), Schlafenszeit (seit 2.1), Spielzeitfenster
  mit frühester Spielzeit und Schlafenszeit (seit 2.2), pro Benutzer gesperrte
  Spiele (seit 2.4), Log-Level Debug/Information (seit 1.2).
- **Sprachen:** Englisch, Französisch und vereinfachtes Chinesisch (seit 2.3).
- **Home Assistant über MQTT** (seit 2.5): Nutzung überwachen, Limits ändern,
  Extrazeit für den Tag gewähren; Extrazeit-Anfragen von der Konsole mit
  Gewährung von 15, 30 oder 60 Minuten und Ablehnung (seit 2.6), beantwortet
  über die Benachrichtigung auf dem Handy (seit 2.6.1). Fernänderungen müssen
  auf der Konsole freigegeben werden (`Remote settings`).

### Neu in diesem Fork

- **Vorübergehende Pause (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep`
  stoppt Zählung und Sperre, bis die Konsole in den Ruhemodus wechselt,
  ausgeschaltet oder neu gestartet wird. Sie existiert nur im RAM (nie in
  `settings.bin`) und wird gar nicht angeboten, wenn das
  Energieverwaltungsmodul (`psc:m`, Modul-ID `0xA1`) nicht registriert werden
  kann. Kann von Home Assistant aus widerrufen werden (`switch.pctrl_paused`).
- **Gemeinsames Spielzeitbudget über mehrere Konsolen:** Home Assistant liest
  die Nutzung und schreibt Limit und Spielzeitfenster jedes Benutzers jeder
  Konsole (siehe *Shared play time across consoles* in
  [docs/home-assistant.md](../home-assistant.md)).
- **Pausieren statt schließen (2.6.1-rs2):** Wenn die Zeit abgelaufen ist, wird
  das Spiel im HOME-Menü pausiert, sodass kein Fortschritt verloren geht; ein
  pausiertes Spiel zählt nicht als Spielzeit.
- **Alle Konsolensprachen (2.6.1-rs2):** Spanisch, Deutsch, Italienisch,
  Portugiesisch, Niederländisch, Russisch, Japanisch, Koreanisch und
  traditionelles Chinesisch.
- **Vollbild-Sperrbildschirm (2.6.1-rs3):** erscheint, wenn das Tageslimit
  erreicht oder das Spielzeitfenster vorbei ist, mit `Request extra time`,
  `Sleep mode` (experimentell) und `Disable parental control` (Admin-PIN,
  vorübergehende Pause). B, HOME und die Overlay-Tastenkombination schließen
  ihn nicht; der angezeigte Grund folgt den Regeln, solange er sichtbar ist.
  Benötigt das Ultrahand-Menü von
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Kein Benutzer ausgewählt (2.6.1-rs4b):** Homebrew-Forwarder, ein mit
  gehaltener R-Taste gestartetes Spiel (Homebrew-Menü) und die ersten Minuten
  nach dem Start haben keinen Benutzer; es gelten die Regeln des
  restriktivsten Benutzers der Konsole, und die Zeit wird diesem Benutzer
  angerechnet. Das Album (Homebrew-Menü im Applet-Modus) zählt als Spielzeit
  und wird vom Sperrbildschirm verdeckt, wenn die Zeit abgelaufen ist.
- **Extrazeit nur innerhalb des Spielzeitfensters (2.6.1-rs3):** außerhalb wird
  die Anfrage abgelehnt.
- **Beschreibbare Extrazeit (2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (Topic `bonus_set`) setzt die heutigen Extraminuten auf einen exakten Wert,
  sodass auf einer Konsole zurückgenommene Extrazeit auch auf den anderen
  entfernt wird.

Die MQTT-Brücke ist ein Standard-MQTT-Client: Home Assistant ist nicht
erforderlich. Jeder MQTT-Client kann die [MQTT-API](../mqtt-api.md) nutzen, ein
eigenständiges [MQTT-Dashboard](../../tools/mqtt-dashboard.html) ist enthalten,
und Benachrichtigungen ohne Home Assistant werden in der
[Benachrichtigungsanleitung](../notifications.md) beschrieben (ntfy/Telegram
über ein Node-RED-Relay).

---

## Installation und Voraussetzungen

### Voraussetzungen

- Eine Switch mit der CFW **Atmosphère** (siehe [Getestet mit](#getestet-mit)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (erforderlich seit 2.0; siehe dessen Dokumentation zur Installation und zum
  Aktivieren der Benachrichtigungen). Für den Sperrbildschirm das
  Ultrahand-2.6.4-Menü von
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, dem Release beigefügt).
- Optional: Home Assistant **2026.5** oder neuer mit einem MQTT-Broker, für die
  Brücke.

### Download

Lade das Paket aus dem
[**Release 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b) herunter:

| Datei | Inhalt |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, Overlay, `bridge.json.example` und `INSTALL.txt` |
| `ovlmenu.ovl` | Optionales Ultrahand-2.6.4-Menü mit der Sperranforderung, für den Sperrbildschirm |
| `SHA256SUMS.txt` | SHA-256 der Downloads |

Prüfe die Downloads, bevor du sie kopierst:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Builds neuerer Commits sind das Artefakt `nsparentalcontrol` des
[Build-Workflows](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Die Releases des Originalprojekts sind weiterhin auf
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest)
verfügbar.

### Installieren oder aktualisieren

1. Installiere Ultrahand Overlay.
2. **Entpacke das Release ins Stammverzeichnis der SD-Karte**, nicht in
   `/atmosphere/contents/`: Die Einträge sind relativ zum Stammverzeichnis
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Kopiere optional `ovlmenu.ovl` nach `/switch/.overlays/` (es ersetzt das
   originale Ultrahand-Menü).
4. Starte die Konsole neu.

| Datei | Ziel | Beschreibung |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | Der Kern des Systems als *Sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | Beschreibungsdatei für Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Pflichtdatei, damit das Sysmodule beim Booten startet |
| parental_control.ovl | /switch/.overlays | Das Overlay (benötigt Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Optionale Vorlage der Home-Assistant-Brücke, deaktiviert. Nur nach `bridge.json` kopieren, wenn die Brücke genutzt werden soll |
| ovlmenu.ovl (optional, dem [Release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b) beigefügt, gebaut aus [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Ultrahand-2.6.4-Menü mit der Sperranforderung, für den Vollbild-Sperrbildschirm. Ersetzt das originale Menü |

> [!IMPORTANT]
> - Installiere **Sysmodule und Overlay aus demselben Paket**: Ihre IPC-Befehle
>   müssen übereinstimmen.
> - Überschreibe niemals `/config/parental_control/settings.bin` oder
>   `sessions.bin` (PIN, Limits und Nutzungsverlauf).
> - Verwende **nicht** „Update Ultrahand“, nachdem du `ovlmenu.ovl` installiert
>   hast: Damit wird das originale Menü wieder installiert und der
>   Sperrbildschirm erscheint nicht mehr (alles andere funktioniert weiter).
> - Overlays, die mit einer anderen libultrahand gebaut wurden (sys-clk,
>   sys-patch...), reagieren nicht auf die Sperranforderung, solange sie
>   geöffnet sind: Blende sie in Ultrahand aus.

---

## Home-Assistant-Integration

Die Brücke stammt aus
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) von
@duducs9 und wurde in diesem Fork erweitert. Vollständige Referenz:
[docs/home-assistant.md](../home-assistant.md) (Entitäten, Sicherheit,
Einschränkungen), Schritt für Schritt:
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md), rohe
Topics: [docs/mqtt-api.md](../mqtt-api.md).

Die Konsole ist immer der MQTT-**Client** (eine ausgehende TCP-Verbindung, kein
offener Port auf der Konsole). Entitäten werden per **MQTT Discovery** angelegt,
ohne YAML.

### Konfigurationsdatei

Kopiere `config/parental_control/bridge.json.example` nach
`/config/parental_control/bridge.json` auf der SD-Karte und trage deine Werte
ein (die Datei wird automatisch neu geladen):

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

- `broker_host` muss eine IPv4-Adresse in Punktnotation sein; TLS wird nicht
  unterstützt.
- `token`: 16 bis 128 Zeichen aus `A-Z a-z 0-9 . _ -`; der Beispielwert wird
  abgelehnt. Ohne gültigen Token ist die Brücke schreibgeschützt. Der Token wird
  im Klartext gespeichert und in die gehaltene (retained) Discovery-Payload
  eingebettet: Verwende ein eigenes Broker-Konto und lass den Broker im LAN.
- Schreibzugriffe aus der Ferne benötigen den Token und die Freigabe auf der
  Konsole: Overlay → `Admin` (PIN) → `Remote settings` → `Allowed`. Die
  Admin-PIN wird nie veröffentlicht und kann nicht aus der Ferne geändert
  werden.

### Entitäten

`<uid>` ist die Konto-UID mit `_` statt `:`.

| Entität | Typ | Beschreibung |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Heute gespielte Minuten |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Heute verbleibende Minuten (Limit + Bonus − gespielt) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Heute gewährte Extraminuten |
| `number.pctrl_<uid>_limit` | number | Tageslimit, 0–1440 min, Schrittweite 5 |
| `time.pctrl_<uid>_bedtime` | time | Schlafenszeit (`00:00:00` = nicht gesetzt) |
| `time.pctrl_<uid>_start` | time | Früheste Spielzeit (`00:00:00` = nicht gesetzt) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Dieser Fork: setzt die heutigen Extraminuten (kann sie senken, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Gewährt 15, 30 oder 60 Extraminuten für heute |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Ein Kind wartet auf mehr Spielzeit (Details in den Attributen) |
| `button.pctrl_extra_time_dismiss` | button | Lehnt die offene Extrazeit-Anfrage ab |
| `switch.pctrl_enabled` | switch | Jugendschutz aktiviert |
| `switch.pctrl_paused` | switch | Dieser Fork: vorübergehende Pause bis zum Ruhemodus (nur mit gültigem Token angelegt) |
| `sensor.pctrl_current_user` | sensor | Aktuell spielender Benutzer (`none` bei Leerlauf) |
| `sensor.pctrl_running_game` | sensor | Laufende Anwendung (`none` bei Leerlauf) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Fernänderungen erlaubt |
| `sensor.pctrl_version` | sensor | Sysmodule-Version |

Für die beiden `time`-Entitäten ist Home Assistant 2026.5 oder neuer
erforderlich.

### Befehle

Mit dem Standard-`base_topic`; jede Payload enthält den Token. Befehle dürfen
**nicht** retained gesendet werden (retained Befehle werden ignoriert).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 oder 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, dieser Fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 startet, 0 beendet die vorübergehende Pause, dieser Fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Alle Nachrichten laufen mit QoS 0 und Clean Session; ein Befehl, der gesendet
wird, während die Konsole im Ruhemodus ist, geht daher verloren: Home Assistant
sollte Zielwerte regelmäßig erneut senden oder `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)) verwenden,
das wartet, bis die Konsole online ist. Fertige Home-Assistant-Dateien liegen in
[`ha/`](../../ha/).

### Limits schreiben, ohne den Bildschirm zu überfluten

Jedes Limit, das die Konsole empfängt, zeigt **"<user> settings updated
remotely"** an (die offizielle Nintendo-Integration macht das auf ihren
Konsolen genauso). Berechne ruhig jede Minute neu, aber **schreibe** ein Limit
nur, wenn es darauf ankommt:

| Fall | Benutzer | Wann |
|--|--|--|
| Keine Minuten mehr oder außerhalb des Fensters | alle | sofort |
| Ein Elternteil hat das Budget geändert oder Extrazeit gewährt | alle | sofort |
| Benutzer spielt (`sensor.pctrl_current_user`) | dieser Benutzer | beim Start, danach höchstens alle 5 min und nur bei einer Abweichung von 2 min oder mehr |
| Benutzer spielt nicht | — | nie |

In der Praxis gefundene Fallen: Die Synchronisierung der Konsole direkt nach
deinem eigenen Schreibvorgang ist keine Aktivität; `used` und `remaining` ticken
zu unterschiedlichen Sekunden, daher springt der Zielwert um ±1 (60 → 61 → 60),
wenn du keine Toleranz von 2 min zulässt; ein `time_pattern` plus ein
Zustandsauslöser läuft zweimal pro Minute; `sensor.pctrl_current_user` springt
alle paar Minuten auf `none`. Details unter *Writing limits without flooding the
screen* in [docs/home-assistant.md](../home-assistant.md).

Für eine Konsole der offiziellen Nintendo-Integration gilt dasselbe mit einer
**Toleranz von 1 Minute**: Ihre eigene Nutzung und die gemeinsame Summe
aktualisieren sich in unterschiedlichen Sekunden. Wird das Ziel aus zwei
Sensoren berechnet, kann es außerdem für einige Millisekunden springen (60 → 69
→ 60), bis einer nachzieht; verlange, dass es **etwa 10 s stabil** ist, bevor
geschrieben wird.

---

## Getestet mit

**Benötigt eine CFW (Atmosphère).**

| Firmware | Atmosphere | Status |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Funktioniert |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Funktioniert (mit diesem Fork verifiziert, 2.6.1-rs4b, mit dem Ultrahand-2.6.4-Menü von [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): Sperrbildschirm, Admin-PIN, Ruhemodus, Extrazeit und die Home-Assistant-Brücke) |
| 21.2.0 | 1.10.2 | ✅ Funktioniert |
| 21.2.0 | 1.12.1 | ✅ Funktioniert |
| 23.0.1 | 1.12.1 | ✅ Funktioniert |

Nur 21.1.0 wurde mit diesem Fork getestet; die übrigen Zeilen stammen aus der
Tabelle des Originalprojekts (siehe [Changelog](../../Changelog.md)).

Gelinkt mit:
- libnx 4.12.0-1
- libultrahand aus dem Fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (Branch `rachosol/parental-lock`, Ultrahand 2.6.4 plus die Sperranforderung)

---

## Architektur und Technologien

- **Sprache:** C++20 auf libnx, gebaut mit devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, Title-ID `4200000000003103`): residentes Backend,
  das die Spielnutzung überwacht, die Spielregeln durchsetzt und Einstellungen
  sowie Verlauf in `/config/parental_control/` speichert (`settings.bin`,
  `sessions.bin`, siehe
  [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`): Tesla/Ultrahand-Overlay für Information und
  Einrichtung, gelinkt mit libultrahand (Submodul
  [`libultrahand/`](../../libultrahand/)). Es liest nie die Datenbank, sondern
  kommuniziert mit dem Sysmodule über den IPC-Dienst `pctrl`.
- **MQTT-Brücke** (`sysmodule/source/bridge/`): optional, läuft in einem eigenen
  Thread des Sysmodules, standardmäßig deaktiviert.
- **Ruhemodus-Wächter** (`sysmodule/source/sleep_watcher.cpp`):
  Energieverwaltungs-Thread, der die vorübergehende Pause beendet.
- **Sperrbildschirm:** Das Sysmodule legt
  `sdmc:/config/parental_control/lock.request` an; das gepatchte
  Ultrahand-Menü öffnet `parental_control.ovl --lock`.

Die Liste der IPC-Befehle ist in `sysmodule/source/ipc/Command.hpp` und
`overlay/src/Command.hpp` dupliziert; beide Enums müssen identisch bleiben.
Dieser Fork hängt an:

| Wert | Befehl | Argument / Antwort |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 startet die Pause, 0 beendet sie. Schlägt fehl, wenn die Pause nicht verfügbar ist |
| 39 | `GetTemporaryPauseStatus` | Antwort `u32`: Bit 0 = pausiert, Bit 1 = Pause verfügbar |
| 40 | `GetParentalLockState` | Antwort `u32`: Bit 0 = Sperrbildschirm aktiv, Bit 1 = außerhalb des Spielzeitfensters |
| 41 | `RequestSleep` | Versetzt die Konsole in den Ruhemodus, wie ein kurzer Druck auf POWER. Schlägt fehl, wenn nicht möglich |

---

## Aus dem Quellcode bauen

Voraussetzungen: Linux mit der devkitPro-Toolchain **devkitA64** und **libnx**,
Python 3 zum Paketieren. Die Unit-Tests auf dem Host benötigen nur einen
C++20-Compiler.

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

> **Netzwerkhinweis:** `devkitpro.org` ist durch Cloudflare geschützt und
> blockiert ausgehende IPs von Rechenzentren / Clouds (HTTP 403). Führe das
> Setup-Skript über eine normale Verbindung (privat / Büro) aus. Manuelle
> Schritte: [devkitPro-pacman-Wiki](https://devkitpro.org/wiki/devkitPro_pacman).

Das Paket enthält nie die aktive `bridge.json`, sodass ein Update keine
bestehende Home-Assistant-Konfiguration überschreiben kann.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) läuft
bei jedem Push, bei Pull Requests und auf Anforderung im Container
`devkitpro/devkita64`: Tests, Sysmodule, Overlay und Paket, hochgeladen als
Artefakt `nsparentalcontrol`. Release-Prozess und Dokumentationsregeln:
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## Autor und Lizenz

Fork gepflegt von **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Originalprojekt: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
von @TristanIsrael ([geplante Funktionen](https://github.com/users/TristanIsrael/projects/6/views/1)).

Danksagungen:
- @TristanIsrael für das originale [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl).
- @duducs9 für die Home-Assistant-MQTT-Brücke ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)), auf der dieser Fork basiert.
- @SciresM für Atmosphère.
- @WerWolv für die [Tesla-Bibliothek](https://github.com/WerWolv/libtesla).
- @ppkantorski für [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde für den IPC-Server (aus TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) für Fehlerbehebungen und Verbesserungen.
- **Brad Conte** für die AES- und SHA256-Implementierungen ([GitHub](https://github.com/B-Con/crypto-algorithms)) - ohne Lizenz.

Gelinkte Bibliotheken oder wiederverwendeter Code: Tesla, libNX, libultrahand,
AES und SHA256 von Brad Conte. Referenz: https://github.com/switchbrew/switch-examples/tree/master

Quellcode und Binärdateien stehen unter der [GPL-v3-Lizenz](../../LICENSE)
([Text](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Du darfst:
- es frei verwenden,
- es verändern.

Du musst:
- deine Änderungen teilen, per Commit in dieses Repository oder in deinen eigenen Fork.
- das Originalprojekt in deinen Forks nennen.

Nicht erlaubt ist:
- den Quellcode zu schließen,
- das Produkt zu verkaufen,
- den Quellcode in einem kommerziellen Produkt wiederzuverwenden.
