# NS Parental Control (rachosol fork)

[![platform](https://img.shields.io/badge/platform-Switch-898c8c?logo=C++.svg)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![language](https://img.shields.io/badge/language-C++-ba1632?logo=C++.svg)](https://github.com/topics/cpp)
[![GPLv3 License](https://img.shields.io/badge/license-GPLv3-189c11.svg)](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)
[![Version](https://img.shields.io/badge/version-2.6.1--rs3-blue)](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs3)
[![Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml/badge.svg?branch=rachosol/control-compartido)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)
[![Upstream](https://img.shields.io/badge/fork%20of-TristanIsrael%2FNSParentalControl-lightgrey)](https://github.com/TristanIsrael/NSParentalControl)

NS Parental Control is a simple parental control system for the Nintendo Switch which does not require Internet access or a smartphone to operate.

This repository is an active fork of
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) by
@TristanIsrael, built on the Home Assistant bridge proposed by @duducs9 in
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82). The
current version is **[2.6.1-rs3](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs3)** (branch `rachosol/rs3`). It
keeps the original behaviour: the parental control works **offline and
locally** on the console, and the network bridge is optional and disabled by
default. On top of it, this fork adds:

- a native **MQTT bridge with Home Assistant discovery**, used to coordinate a
  **shared play-time budget across several consoles** from Home Assistant
  (limits and playtime window pushed to every user of every console);
- a **temporary pause in RAM**: counting and blocking are paused until the
  console sleeps, shuts down or reboots.

It can be used freely under the [GPL v3 licence](LICENSE).

The user manual can be found [here](docs/manual.md). The Home Assistant
integration is documented in [docs/home-assistant.md](docs/home-assistant.md).

## Dependencies

**Needs a CFW (Atmosphère).**

**Tested with**

| Firmware | Atmosphere | State |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Working |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Working (verified with this fork, 2.6.1-rs3, with the Ultrahand 2.6.4 menu of [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): lock screen, admin PIN, sleep mode, extra time and the Home Assistant bridge) |
| 21.2.0 | 1.10.2 | ✅ Working |
| 21.2.0 | 1.12.1 | ✅ Working |
| 23.0.1 | 1.12.1 | ✅ Working |

Linked with:
- libnx 4.12.0-1 
- libultrahand of the fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (branch `rachosol/parental-lock`, Ultrahand 2.6.4 plus the lock request)

## Table of Contents

- [Users categories](#users-categories)
- [Current features](#current-features)
- [Home Assistant bridge](#home-assistant-bridge)
- [Temporary pause](#temporary-pause)
- [Coming features](#coming-features)
- [Screenshots](#screenshots)
- [Licence](#licence)
- [Installation](#installation)
- [Build and install](#build-and-install)
- [References](#references)

## Users categories

The following users are involved:
- Gamers: the persons who want to play games.
- Administrator: the person who defines the rules and sets the limits.

## Current features 

Parental control has the following features:

**Gamers**
- Check the played time (since 1.0)
- Check the remaining play time (since 1.0)
- When the time is out, the system is blocked (since 1.0)
- Be notified every 15 minutes and every minute in the last 5 minutes (since 1.2)
- Get usage history (since 1.2)
- Request extra play time from the console; the request is notified in Home Assistant (since 2.6)
- Only the time spent inside a running game is counted: the HOME menu is not counted

**Administrator** (protected by a PIN code)
- Define a PIN to protect setup access - *default PIN is A A A A* (since 1.0)
- Enable or disable the parental control (since 1.0)
- Enable or disable the notifications (since 1.2)
- Block some games per user (since 2.4)
- Choose the log level between Debug and Information (since 1.2)
- Define individual limits (since 1.3)
- Monitor the usage and change the limits from Home Assistant over MQTT (since 2.5; Home Assistant 2026.5 or later is required for the bed time and play start `time` entities)
- Grant extra play time for the day from Home Assistant (since 2.5), in 15, 30 or 60-minute blocks and dismiss requests (since 2.6), directly from the phone notification (since 2.6.1)
- Define bed time (since 2.1)
- Define the playtime window: earliest allowed play time and bed time (since 2.2)
- Allow or block the changes made from Home Assistant: `Remote settings` (since 2.5)
- Pause the parental control until the console sleeps or reboots: `Pause until sleep`, also revocable from Home Assistant (since 2.6.1-rs1, this fork)

**All users**
- Interface and notifications are shown in the console language: English, French and Simplified Chinese since 2.3, and every other console language (Spanish, German, Italian, Portuguese, Dutch, Russian, Japanese, Korean, Traditional Chinese) since 2.6.1-rs2 (this fork)
- When the time is over, the game is suspended in the HOME menu instead of closed, so no progress is lost; a suspended game does not count as play time (since 2.6.1-rs2, this fork)
- Full-screen lock screen when the time is over, with "Request extra time" and "Disable parental control" (admin PIN); needs the Ultrahand menu of [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) (since 2.6.1-rs3, this fork)

To set up remote play-time grants from Home Assistant, follow the
[quick start](docs/quick-start-home-assistant.md).

The MQTT bridge is a standard MQTT client: Home Assistant is not required. Any
MQTT client can read the state and apply the same commands (see the
[MQTT API](docs/mqtt-api.md)), and a standalone
[MQTT dashboard](tools/mqtt-dashboard.html) is provided for setups without Home
Assistant. Notifications without Home Assistant are covered in the
[notification guide](docs/notifications.md) (ntfy/Telegram through a Node-RED
relay).

## Home Assistant bridge

The MQTT bridge comes from @duducs9's
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) and is
extended in this fork. The complete reference is
[docs/home-assistant.md](docs/home-assistant.md) (entities, security,
limitations) and [docs/mqtt-api.md](docs/mqtt-api.md) (raw topics).

- **Discovery**: the console publishes one retained MQTT discovery payload and
  Home Assistant creates the device and its entities, with no YAML.
- **Per-user entities** (`<uid>` is the account UID with `_` instead of `:`):
  `sensor.pctrl_<uid>_used`, `sensor.pctrl_<uid>_remaining`,
  `sensor.pctrl_<uid>_bonus`, `number.pctrl_<uid>_limit`,
  `time.pctrl_<uid>_bedtime`, `time.pctrl_<uid>_start` and the bonus buttons.
- **Global entities**: `switch.pctrl_enabled`, `switch.pctrl_paused` (this
  fork), `binary_sensor.pctrl_extra_time_request`,
  `button.pctrl_extra_time_dismiss`, `binary_sensor.pctrl_remote_management`,
  `sensor.pctrl_current_user`, `sensor.pctrl_running_game`,
  `sensor.pctrl_version`.
- **Extra time requests**: a child asks from the overlay; Home Assistant grants
  `+15`, `+30` or `+60` minutes, or dismisses the request.
- **Shared play time**: because Home Assistant can read the usage and write the
  limit and the playtime window of every user, it can coordinate one daily
  budget across several consoles. See *Shared play time across consoles* in
  [docs/home-assistant.md](docs/home-assistant.md).
- **What is counted**: the sysmodule only counts the minutes spent inside a
  running game, not the HOME menu.
- **Delivery**: every message is QoS 0 with a clean session, so a command sent
  while the console sleeps is lost. Home Assistant should re-send the target
  values periodically (for example every minute) rather than once.

**Setup in short** (details in
[docs/quick-start-home-assistant.md](docs/quick-start-home-assistant.md)):

1. Copy `config/parental_control/bridge.json.example` to
   `/config/parental_control/bridge.json` on the SD card and set `enabled`,
   `broker_host` (IPv4 literal), `broker_port`, `username`, `password`,
   `client_id` (unique on the broker) and `token` (16 to 128 characters from
   `A-Z a-z 0-9 . _ -`). Without a valid token the bridge is read-only.
2. On the console: overlay → `Admin` (PIN) → `Remote settings` → `Allowed`.
   Remote writes need both this opt-in and the token. The admin PIN is never
   published and cannot be changed remotely.

## Temporary pause

Added in **2.6.1-rs1** (this fork). It suspends the parental control for the
current session without touching the persistent rules:

- While the pause is active, the sysmodule neither records usage nor blocks, and
  a running end-of-time countdown is cancelled. Limits, playtime window and
  blocked games stay as configured.
- **Volatile by design**: the pause lives only in RAM and is never written to
  `settings.bin`. It ends automatically when the console goes to sleep or shuts
  down (the sysmodule registers a power-management module through `psc:m`,
  module ID `0xA1`) and on any reboot.
- If the power-management module cannot be registered, the pause is **not
  offered at all**, so it can never outlive a sleep.
- It is turned on from the overlay: `Admin` (PIN) → `Pause until sleep`. It can
  be turned off from the same toggle or from Home Assistant
  (`switch.pctrl_paused`, topic `pctrl/cmd/paused`, which needs the token and
  `Remote settings` allowed).

## Coming features

Upstream coming features are in the [GitHub project](https://github.com/users/TristanIsrael/projects/6/views/1) page of the original project.

## Screenshots

![Tesla Main menu](docs/2025102321560900.jpg)
**Tesla Main Menu**

![Parental control main menu](docs/2025102321561600.jpg)
**Parental control main menu**

![Parental control admin PIN](docs/2025102321562400.jpg)
**Parental control admin PIN**

![Parental control admin menu](docs/2025102321564400.jpg)
**Parental control admin menu**

![Parental control limits setting](docs/2025102321565700.jpg)
**Parental control limits settings**

## Licence

The source code and the binaries are under [GPL v3 licence](LICENSE). 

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

### Dependencies

Libraries linked or code reused:
- AES and SHA256 from **Brad Conte** ([GitHub](https://github.com/B-Con/crypto-algorithms)) - no licence.
- Tesla,
- libNX,
- libultrahand.

## Installation

1. Install the required [**Tesla Menu**](https://switch.hacks.guide/homebrew/tesla-menu.html) or [**Ultrahand Overlay**](https://github.com/ppkantorski/Ultrahand-Overlay).

⚠️ Since version 2.0 you have to install **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**. Please look at its documentation to know how to install it and how to enable the notifications.

2. Get the package from the
   [**2.6.1-rs3 release**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs3):
   `NSParentalControl-2.6.1-rs3-HA.zip`, plus `ovlmenu.ovl` for the full-screen
   lock screen and `SHA256SUMS.txt` to check the downloads. Builds of newer
   commits are the `nsparentalcontrol` artifact of the
   [Build workflow](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)
   (see [Automated build](#automated-build-github-actions)). Upstream releases
   remain available on
   [GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

**The release is a ZIP file whose entries are relative to the root of the SD
card (`atmosphere/...`, `switch/...`, `config/...`). Unzip it at the root of the
SD card, not inside `/atmosphere/contents/`.**

Here are the files and their destination:

| File | Destination | Description |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | The core of the system as a *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | A description file for Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Mandatory file to make the sysmodule start at boot |
| parental_control.ovl | /switch/.overlays | The overlay (needs Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Optional Home Assistant bridge template, disabled. Copy it to `bridge.json` only to use the bridge |
| ovlmenu.ovl (optional, attached to the [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs3), built from [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Ultrahand 2.6.4 menu with the lock request, for the full-screen lock screen. Replaces the original menu |

Never overwrite `/config/parental_control/settings.bin` or `sessions.bin` (PIN,
limits and usage history).

After copying the files, reboot the console.

## Build and install

This section explains how to create and install the binary for NS Parental Control.

### Architecture

This product relies on 2 components:
1 - a sysmodule that monitors the games usage and notifies when limit is reached. 
2 - an overlay that shows on demand information about the limits and permits setup of the limits.

The sysmodule and the overlay share a common database file. The overlay never
reads it directly: it talks to the sysmodule through the `pctrl` IPC service.
The command list is duplicated in `sysmodule/source/ipc/Command.hpp` and
`overlay/src/Command.hpp`, and both enums must stay identical.

This fork appends two IPC commands at the end of the enum:

| Value | Command | Argument / reply |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 starts the pause, 0 ends it. Fails when the pause is not available |
| 39 | `GetTemporaryPauseStatus` | Reply `u32`: bit 0 = paused, bit 1 = pause available (power-management module running) |

The optional MQTT bridge runs in its own sysmodule thread
(`sysmodule/source/bridge/`), and the temporary pause adds a power-management
watcher thread (`sysmodule/source/sleep_watcher.cpp`).

### Pre-requisistes for runtime

- Atmosphere installed
- Tesla menu installed or Ultrahand overlay for notification

### Pre-requisites for build

- A development computer (Linux) with the devkitPro **devkitA64** toolchain and **libnx** (the Switch homebrew SDK) installed — see below.
- Python 3 for the release packaging script (`scripts/package.py`).
- The Switch targets cannot be built without the devkitPro toolchain. The host unit tests (`make -C tests`) are the exception: they only need a standard C++20 compiler (e.g. `g++`) and no Switch SDK.

### Installing the build environment (devkitPro + libnx)

The toolchain and libnx are provided by devkitPro. The recommended installation method is **devkitPro pacman** (`dkp-pacman`), documented in the [official devkitPro wiki](https://devkitpro.org/wiki/devkitPro_pacman).

On Debian/Ubuntu based systems, the whole setup can be run with the provided script:

    bash scripts/setup-toolchain.sh

The script follows the official *Debian and derivatives* procedure: it installs `dkp-pacman`, refreshes the devkitPro package database, and installs the `switch-dev` group (devkitA64 toolchain + libnx). It first checks that `devkitpro.org` is reachable and aborts with a clear message if not.

> **Network note:** `devkitpro.org` is protected by Cloudflare and **blocks datacenter / cloud egress IPs** (HTTP 403, regardless of User-Agent). Run the script from a normal (residential / office) connection. When it happens, this is a network limitation, not a configuration problem.

Alternatively, follow the manual steps of the [devkitPro pacman wiki](https://devkitpro.org/wiki/devkitPro_pacman).

After installation, export the environment variables (the script prints them):

    export DEVKITPRO=/opt/devkitpro
    export DEVKITARM=/opt/devkitpro/devkitARM
    export DEVKITPPC=/opt/devkitpro/devkitPPC
    export PATH="$PATH:/opt/devkitpro/bin"

### Build the sysmodule

Once the code is downloaded or cloned do the following:

Go to the directory `NSParentalControl/sysmodule`

Run the command `$ make`. At the end of the build, the `out.nosync` directory contains the file `exefs.nsp`.

This file should be copied in the directory `/atmosphere/contents/4200000000003103` of the SD card of the Switch.

### Build the overlay

Go to the directory `NSParentalControl/overlay`.

Run the command `$ make`. At the end of the compilation process, the directory contains a file name `parental_control.ovl`. 

Copy this file in the directory `/switch/.overlays/` in the SD card of the Switch.

### Automated build (GitHub Actions)

The workflow [`.github/workflows/build.yml`](.github/workflows/build.yml) runs
on every push to any branch, on pull requests and on demand. It uses the
`devkitpro/devkita64` container and:

1. runs the host unit tests (`make -C tests`);
2. runs the Switch cross-compile check (`make -C tests switch`);
3. builds the sysmodule (`make -C sysmodule`) and the overlay (`make -C overlay`);
4. builds the release package (`python3 scripts/package.py`);
5. uploads `dist/` as the **`nsparentalcontrol`** artifact: the
   `NSParentalControl-<version>-HA.zip` package and the same tree unzipped
   (`atmosphere/contents/4200000000003103/exefs.nsp`, `toolbox.json`,
   `flags/boot2.flag`, `config/parental_control/bridge.json.example`,
   `INSTALL.txt`).

It is the easiest way to get the binaries without a local devkitPro
installation.

### Build the release package

Once the sysmodule and the overlay are built, create the release archive with:

    python3 scripts/package.py

The script writes `dist/NSParentalControl-<version>-HA.zip` and the matching
`dist/` tree. The ZIP entries always use `/` as separator (also when the script
runs on Windows), contain `INSTALL.txt`, the sysmodule, the overlay and the
disabled `bridge.json.example` template (never the live `bridge.json`, so an
upgrade cannot overwrite an existing Home Assistant configuration). Use
`--help` for the optional source/output paths.

### Auto-start Parental Control

In order for the parental control to load on startup you have to create a new folder named `flags` into `/atmosphere/contents/4200000000003103`. 

In this folder create an empty file named `boot2.flag`.

### Versioning

The version follows the `MAJOR.MINOR.PATCH` scheme (e.g. `2.2.0`):

- A bug fix bumps the last digit (patch) only.
- A new feature bumps the second digit (minor) and resets the last digit to 0.
- The first digit (major) is bumped only by the product maintainer.

## References

https://github.com/switchbrew/switch-examples/tree/master

## Credits

- @TristanIsrael for the original [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl).
- @duducs9 for the Home Assistant MQTT bridge ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) this fork is based on.
- @SciresM for Atmosphère.
- @WerWolv for [Tesla library](https://github.com/WerWolv/libtesla).
- @ppkantorski for [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde for IPC Server (from TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) for bug fixes and improvements.
- **Brad Conte** for the AES and SHA256 implementations.
