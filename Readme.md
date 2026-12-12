<div align="center">

<img src="sysmodule/misc/pctrl_logo.png" alt="NS Parental Control logo" width="96">

# NS Parental Control (rachosol fork)

**Offline parental control for the Nintendo Switch, with an optional Home Assistant MQTT bridge and a full-screen lock screen.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#tested-with)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](docs/home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#author--license)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><strong>English</strong> · <a href="docs/i18n/README.es.md">Español</a> · <a href="docs/i18n/README.pt.md">Português</a> · <a href="docs/i18n/README.fr.md">Français</a> · <a href="docs/i18n/README.de.md">Deutsch</a> · <a href="docs/i18n/README.it.md">Italiano</a> · <a href="docs/i18n/README.zh-CN.md">简体中文</a> · <a href="docs/i18n/README.ja.md">日本語</a> · <a href="docs/i18n/README.ko.md">한국어</a> · <a href="docs/i18n/README.ru.md">Русский</a></p>

</div>

NS Parental Control is a simple parental control system for the Nintendo Switch
which does not require Internet access or a smartphone to operate. This
repository is an active fork of
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) by
@TristanIsrael, built on the Home Assistant bridge proposed by @duducs9 in
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82). The
current version is
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(changes in the [Changelog](Changelog.md)). The parental control still works
**offline and locally** on the console; the network bridge is optional and
disabled by default.

Documentation: [user manual](docs/manual.md) ·
[Home Assistant integration](docs/home-assistant.md) ·
[Home Assistant quick start](docs/quick-start-home-assistant.md) ·
[MQTT API](docs/mqtt-api.md) · [notifications without Home Assistant](docs/notifications.md) ·
[maintaining this fork](docs/MAINTAINING.md).

---

## Screenshots

| | |
|--|--|
| ![Tesla main menu](docs/2025102321560900.jpg)<br>**Tesla main menu** | ![Parental control main menu](docs/2025102321561600.jpg)<br>**Parental control main menu** |
| ![Parental control admin PIN](docs/2025102321562400.jpg)<br>**Admin PIN** | ![Parental control admin menu](docs/2025102321564400.jpg)<br>**Admin menu** |
| ![Parental control limits setting](docs/2025102321565700.jpg)<br>**Limits settings** | |

---

## Key Features

Two kinds of users: **gamers** (whose play time is limited) and the
**administrator** (who defines the rules, protected by a PIN).

### Upstream features

- **Play time:** gamers check the played and remaining time (since 1.0); only
  the time spent inside a running game is counted, not the HOME menu.
- **Blocking:** when the time is out, the game is stopped (since 1.0).
- **Notifications:** every 15 minutes and every minute in the last 5 minutes
  (since 1.2); usage history (since 1.2).
- **Admin PIN:** protects the setup - *default PIN is A A A A* (since 1.0).
- **Rules:** enable or disable the parental control and the notifications,
  individual daily limits (since 1.3), bed time (since 2.1), playtime window
  with earliest play time and bed time (since 2.2), games blocked per user
  (since 2.4), log level Debug/Information (since 1.2).
- **Languages:** English, French and Simplified Chinese (since 2.3).
- **Home Assistant over MQTT** (since 2.5): monitor usage, change limits, grant
  extra time for the day; extra-time requests from the console with 15, 30 or
  60-minute grants and dismiss (since 2.6), answered from the phone
  notification (since 2.6.1). Remote changes are opt-in on the console
  (`Remote settings`).

### Added by this fork

- **Temporary pause (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep` stops
  counting and blocking until the console sleeps, shuts down or reboots. It
  lives in RAM only (never in `settings.bin`) and is not offered at all if the
  power-management module (`psc:m`, module ID `0xA1`) cannot be registered.
  Revocable from Home Assistant (`switch.pctrl_paused`).
- **Shared play-time budget across consoles:** Home Assistant reads the usage
  and writes the limit and the playtime window of every user of every console
  (see *Shared play time across consoles* in
  [docs/home-assistant.md](docs/home-assistant.md)).
- **Suspend instead of close (2.6.1-rs2):** when the time is over, the game is
  suspended in the HOME menu, so no progress is lost; a suspended game does not
  count as play time.
- **Every console language (2.6.1-rs2):** Spanish, German, Italian, Portuguese,
  Dutch, Russian, Japanese, Korean and Traditional Chinese.
- **Full-screen lock screen (2.6.1-rs3):** shown when the daily limit or the
  playtime window is over, with `Request extra time`, `Sleep mode`
  (experimental) and `Disable parental control` (admin PIN, temporary pause).
  B, HOME and the overlay combo do not close it; the reason shown follows the
  rules while it is displayed. Needs the Ultrahand menu of
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **No user selected (2.6.1-rs4b):** homebrew forwarders, a game launched
  with R held (homebrew menu) and the first minutes after start-up have no
  user; the rules of the most restrictive console user apply and the time is
  counted for that user. The album (homebrew menu in applet mode) counts as
  play time and is covered by the lock screen when the time is over.
- **Extra time only inside the playtime window (2.6.1-rs3):** outside of it the
  request is refused.
- **Writable extra time (2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (topic `bonus_set`) sets today's extra minutes to an exact value, so extra
  time taken back on one console is removed from the others.

The MQTT bridge is a standard MQTT client: Home Assistant is not required. Any
MQTT client can use the [MQTT API](docs/mqtt-api.md), a standalone
[MQTT dashboard](tools/mqtt-dashboard.html) is provided, and notifications
without Home Assistant are covered in the
[notification guide](docs/notifications.md) (ntfy/Telegram through a Node-RED
relay).

---

## Installation & Requirements

### Requirements

- A Switch running the **Atmosphère** CFW (see [Tested With](#tested-with)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (required since 2.0; see its documentation to install it and enable the
  notifications). For the lock screen, the Ultrahand 2.6.4 menu of
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, attached to the release).
- Optional: Home Assistant **2026.5** or later with an MQTT broker, for the
  bridge.

### Download

Get the package from the
[**2.6.1-rs4b release**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b):

| Asset | Content |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` and `INSTALL.txt` |
| `ovlmenu.ovl` | Optional Ultrahand 2.6.4 menu with the lock request, for the lock screen |
| `SHA256SUMS.txt` | SHA-256 of the downloads |

Check the downloads before copying them:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Builds of newer commits are the `nsparentalcontrol` artifact of the
[Build workflow](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Upstream releases remain available on
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Install or update

1. Install Ultrahand Overlay.
2. **Unzip the release at the root of the SD card**, not inside
   `/atmosphere/contents/`: its entries are relative to the root
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Optionally copy `ovlmenu.ovl` to `/switch/.overlays/` (it replaces the
   original Ultrahand menu).
4. Reboot the console.

| File | Destination | Description |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | The core of the system as a *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | A description file for Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Mandatory file to make the sysmodule start at boot |
| parental_control.ovl | /switch/.overlays | The overlay (needs Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Optional Home Assistant bridge template, disabled. Copy it to `bridge.json` only to use the bridge |
| ovlmenu.ovl (optional, attached to the [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), built from [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Ultrahand 2.6.4 menu with the lock request, for the full-screen lock screen. Replaces the original menu |

> [!IMPORTANT]
> - Install the **sysmodule and the overlay from the same package**: their IPC
>   commands must match.
> - Never overwrite `/config/parental_control/settings.bin` or `sessions.bin`
>   (PIN, limits and usage history).
> - Do **not** use "Update Ultrahand" after installing `ovlmenu.ovl`: it
>   installs the original menu again and the lock screen is no longer shown
>   (everything else keeps working).
> - Overlays built with another libultrahand (sys-clk, sys-patch...) do not
>   react to the lock request while they are open: hide them in Ultrahand.

---

## Home Assistant Integration

The bridge comes from @duducs9's
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) and is
extended in this fork. Full reference:
[docs/home-assistant.md](docs/home-assistant.md) (entities, security,
limitations), step by step:
[docs/quick-start-home-assistant.md](docs/quick-start-home-assistant.md), raw
topics: [docs/mqtt-api.md](docs/mqtt-api.md).

The console is always the MQTT **client** (one outbound TCP connection, no port
opened on the console). Entities are created by **MQTT discovery**, with no
YAML.

### Configuration file

Copy `config/parental_control/bridge.json.example` to
`/config/parental_control/bridge.json` on the SD card and fill in your values
(the file is reloaded automatically):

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

- `broker_host` must be a dotted IPv4 address; TLS is not supported.
- `token`: 16 to 128 characters from `A-Z a-z 0-9 . _ -`; the example value is
  rejected. Without a valid token the bridge is read-only. The token is stored
  in clear text and embedded in the retained discovery payload: use a dedicated
  broker account and keep the broker on the LAN.
- Remote writes need both the token and the console opt-in: overlay →
  `Admin` (PIN) → `Remote settings` → `Allowed`. The admin PIN is never
  published and cannot be changed remotely.

### Entities

`<uid>` is the account UID with `_` instead of `:`.

| Entity | Type | Description |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minutes played today |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minutes left today (limit + bonus − used) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Extra minutes granted today |
| `number.pctrl_<uid>_limit` | number | Daily limit, 0–1440 min, step 5 |
| `time.pctrl_<uid>_bedtime` | time | Bed time (`00:00:00` = not set) |
| `time.pctrl_<uid>_start` | time | Earliest play time (`00:00:00` = not set) |
| `number.pctrl_<uid>_bonus_today` | number (min) | This fork: sets today's extra minutes (can lower them, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Grants 15, 30 or 60 extra minutes for today |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | A child is waiting for more play time (details in the attributes) |
| `button.pctrl_extra_time_dismiss` | button | Dismisses the pending extra time request |
| `switch.pctrl_enabled` | switch | Parental control enabled |
| `switch.pctrl_paused` | switch | This fork: temporary pause until sleep (only created with a valid token) |
| `sensor.pctrl_current_user` | sensor | User currently playing (`none` if idle) |
| `sensor.pctrl_running_game` | sensor | Running application (`none` if idle) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Remote changes allowed |
| `sensor.pctrl_version` | sensor | Sysmodule version |

Home Assistant 2026.5 or later is required for the two `time` entities.

### Commands

With the default `base_topic`; every payload carries the token. Commands must
**not** be retained (retained commands are ignored).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 or 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, this fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 starts, 0 ends the temporary pause, this fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Every message is QoS 0 with a clean session, so a command sent while the
console sleeps is lost: Home Assistant should re-send target values
periodically, or use `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](ha/grant-bonus-script.yaml)), which waits for
the console to be online. Ready-made Home Assistant files are in [`ha/`](ha/).

### Writing limits without flooding the screen

Every limit the console receives shows **"<user> settings updated remotely"**
(the official Nintendo integration does the same on its consoles). Recompute
every minute if you like, but **write** a limit only when it matters:

| Case | Users | When |
|--|--|--|
| No minutes left, or outside the window | all | immediately |
| A parent changed the budget or granted extra time | all | immediately |
| User playing (`sensor.pctrl_current_user`) | that user | on start, then at most every 5 min and only if it differs by 2 min or more |
| User not playing | — | never |

Traps found in practice: the console's sync right after your own write is not
activity; `used` and `remaining` tick at different seconds, so the target
bounces ±1 (60 → 61 → 60) unless you allow 2 min of tolerance; a `time_pattern`
plus a state trigger runs twice a minute; `sensor.pctrl_current_user` flips to
`none` every few minutes. Details in *Writing limits without flooding the
screen* of [docs/home-assistant.md](docs/home-assistant.md).

For a console managed by the official Nintendo integration, the same applies
with a **1-minute tolerance**: its own usage and the shared total update at
different seconds. Also, when a target is derived from two sensors, it can jump
for a few milliseconds (60 → 69 → 60) while one of them catches up; require it
to be **stable for ~10 s** before writing.

---

## Tested With

**Needs a CFW (Atmosphère).**

| Firmware | Atmosphere | State |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Working |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Working (verified with this fork, 2.6.1-rs4b, with the Ultrahand 2.6.4 menu of [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): lock screen, admin PIN, sleep mode, extra time and the Home Assistant bridge) |
| 21.2.0 | 1.10.2 | ✅ Working |
| 21.2.0 | 1.12.1 | ✅ Working |
| 23.0.1 | 1.12.1 | ✅ Working |

Only 21.1.0 was tested with this fork; the other rows come from the upstream
table (see the [Changelog](Changelog.md)).

Linked with:
- libnx 4.12.0-1
- libultrahand of the fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (branch `rachosol/parental-lock`, Ultrahand 2.6.4 plus the lock request)

---

## Architecture & Tech Stack

- **Language:** C++20 on libnx, built with devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`): resident backend
  that monitors game usage, enforces the play rules and stores settings and
  history in `/config/parental_control/` (`settings.bin`, `sessions.bin`, see
  [docs/database-binary-format.md](docs/database-binary-format.md)).
- **Overlay** (`overlay/`): Tesla/Ultrahand overlay for information and setup,
  linked with libultrahand ([`libultrahand/`](libultrahand/) submodule). It
  never reads the database: it talks to the sysmodule through the `pctrl` IPC
  service.
- **MQTT bridge** (`sysmodule/source/bridge/`): optional, runs in its own
  sysmodule thread, disabled by default.
- **Sleep watcher** (`sysmodule/source/sleep_watcher.cpp`): power-management
  thread that ends the temporary pause.
- **Lock screen:** the sysmodule creates
  `sdmc:/config/parental_control/lock.request`; the patched Ultrahand menu opens
  `parental_control.ovl --lock`.

The IPC command list is duplicated in `sysmodule/source/ipc/Command.hpp` and
`overlay/src/Command.hpp`; both enums must stay identical. This fork appends:

| Value | Command | Argument / reply |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 starts the pause, 0 ends it. Fails when the pause is not available |
| 39 | `GetTemporaryPauseStatus` | Reply `u32`: bit 0 = paused, bit 1 = pause available |
| 40 | `GetParentalLockState` | Reply `u32`: bit 0 = lock screen active, bit 1 = outside the playtime window |
| 41 | `RequestSleep` | Puts the console in sleep mode, like a short press on POWER. Fails if not possible |

---

## Build from Source

Requirements: Linux with the devkitPro **devkitA64** toolchain and **libnx**,
Python 3 for packaging. The host unit tests only need a C++20 compiler.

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

> **Network note:** `devkitpro.org` is protected by Cloudflare and blocks
> datacenter / cloud egress IPs (HTTP 403). Run the setup script from a normal
> (residential / office) connection. Manual steps:
> [devkitPro pacman wiki](https://devkitpro.org/wiki/devkitPro_pacman).

The package never contains the live `bridge.json`, so an upgrade cannot
overwrite an existing Home Assistant configuration.

**CI:** [`.github/workflows/build.yml`](.github/workflows/build.yml) runs on
every push, on pull requests and on demand in the `devkitpro/devkita64`
container: tests, sysmodule, overlay and package, uploaded as the
`nsparentalcontrol` artifact. Release process and documentation rules:
[docs/MAINTAINING.md](docs/MAINTAINING.md).

---

## Author & License

Fork maintained by **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Original project: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
by @TristanIsrael ([upcoming features](https://github.com/users/TristanIsrael/projects/6/views/1)).

Credits:
- @TristanIsrael for the original [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl).
- @duducs9 for the Home Assistant MQTT bridge ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) this fork is based on.
- @SciresM for Atmosphère.
- @WerWolv for [Tesla library](https://github.com/WerWolv/libtesla).
- @ppkantorski for [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde for IPC Server (from TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) for bug fixes and improvements.
- **Brad Conte** for the AES and SHA256 implementations ([GitHub](https://github.com/B-Con/crypto-algorithms)) - no licence.

Libraries linked or code reused: Tesla, libNX, libultrahand, AES and SHA256
from Brad Conte. Reference: https://github.com/switchbrew/switch-examples/tree/master

The source code and the binaries are under the [GPL v3 licence](LICENSE)
([text](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

You can:
- use it freely,
- modify it.

You must:
- share your changes by committing on this repository or your own fork.
- credit the original project in your forks.

You are not allowed to:
- close the sources,
- sell the product,
- reuse the source code in a commercial product.
