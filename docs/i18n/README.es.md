<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Logo de NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Control parental sin conexión para Nintendo Switch, con un puente MQTT opcional para Home Assistant y una pantalla de bloqueo a pantalla completa.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#probado-con)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#autor-y-licencia)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <strong>Español</strong> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control es un sistema de control parental sencillo para Nintendo
Switch que no necesita acceso a Internet ni un teléfono para funcionar. Este
repositorio es un fork activo de
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) de
@TristanIsrael, construido sobre el puente de Home Assistant propuesto por
@duducs9 en el [PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82).
La versión actual es
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(cambios en el [Changelog](../../Changelog.md)). El control parental sigue
funcionando **sin conexión y en local** en la consola; el puente de red es
opcional y viene desactivado.

Documentación (en inglés): [manual de usuario](../manual.md) ·
[integración con Home Assistant](../home-assistant.md) ·
[inicio rápido con Home Assistant](../quick-start-home-assistant.md) ·
[API MQTT](../mqtt-api.md) · [notificaciones sin Home Assistant](../notifications.md) ·
[mantenimiento de este fork](../MAINTAINING.md).

---

## Capturas de pantalla

| | |
|--|--|
| ![Menú principal de Tesla](../2025102321560900.jpg)<br>**Menú principal de Tesla** | ![Menú principal del control parental](../2025102321561600.jpg)<br>**Menú principal del control parental** |
| ![PIN de administrador](../2025102321562400.jpg)<br>**PIN de administrador** | ![Menú de administración](../2025102321564400.jpg)<br>**Menú de administración** |
| ![Ajuste de límites](../2025102321565700.jpg)<br>**Ajuste de límites** | |

---

## Funciones principales

Dos tipos de usuario: **jugadores** (cuyo tiempo de juego se limita) y el
**administrador** (que define las reglas, protegido por un PIN).

### Funciones del proyecto original

- **Tiempo de juego:** los jugadores consultan el tiempo jugado y el restante
  (desde 1.0); solo cuenta el tiempo dentro de un juego en ejecución, no el
  menú HOME.
- **Bloqueo:** cuando se acaba el tiempo, el juego se detiene (desde 1.0).
- **Notificaciones:** cada 15 minutos y cada minuto en los últimos 5 minutos
  (desde 1.2); historial de uso (desde 1.2).
- **PIN de administrador:** protege la configuración - *el PIN por defecto es
  A A A A* (desde 1.0).
- **Reglas:** activar o desactivar el control parental y las notificaciones,
  límites diarios individuales (desde 1.3), hora de dormir (desde 2.1), franja
  de juego con hora mínima de inicio y hora de dormir (desde 2.2), juegos
  bloqueados por usuario (desde 2.4), nivel de registro Debug/Information
  (desde 1.2).
- **Idiomas:** inglés, francés y chino simplificado (desde 2.3).
- **Home Assistant por MQTT** (desde 2.5): supervisar el uso, cambiar límites,
  conceder tiempo extra del día; solicitudes de tiempo extra desde la consola
  con concesiones de 15, 30 o 60 minutos y descarte (desde 2.6), respondidas
  desde la notificación del teléfono (desde 2.6.1). Los cambios remotos se
  autorizan en la consola (`Remote settings`).

### Añadido por este fork

- **Pausa temporal (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep` detiene
  el conteo y el bloqueo hasta que la consola entra en reposo, se apaga o se
  reinicia. Vive solo en RAM (nunca en `settings.bin`) y no se ofrece si no se
  puede registrar el módulo de energía (`psc:m`, ID de módulo `0xA1`). Se
  puede revocar desde Home Assistant (`switch.pctrl_paused`).
- **Tiempo de juego compartido entre consolas:** Home Assistant lee el uso y
  escribe el límite y la franja de juego de cada usuario de cada consola (ver
  *Shared play time across consoles* en
  [docs/home-assistant.md](../home-assistant.md)).
- **Suspender en vez de cerrar (2.6.1-rs2):** cuando se acaba el tiempo, el
  juego se suspende en el menú HOME, sin perder el progreso; un juego
  suspendido no cuenta como tiempo de juego.
- **Todos los idiomas de la consola (2.6.1-rs2):** español, alemán, italiano,
  portugués, neerlandés, ruso, japonés, coreano y chino tradicional.
- **Pantalla de bloqueo completa (2.6.1-rs3):** aparece cuando se agota el
  límite diario o se sale de la franja de juego, con `Request extra time`,
  `Sleep mode` (experimental) y `Disable parental control` (PIN de
  administrador, pausa temporal). B, HOME y el combo del overlay no la cierran;
  el motivo mostrado sigue a las reglas mientras está en pantalla. Necesita el
  menú de Ultrahand de
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Sin usuario elegido (2.6.1-rs4b):** los forwarders de homebrew, un juego
  abierto con R (menú de homebrew) y los primeros minutos tras encender no
  tienen usuario; se aplican las reglas del usuario más restrictivo de la
  consola y el tiempo se le cuenta a él. El álbum (menú de homebrew en modo
  applet) cuenta como tiempo de juego y lo tapa la pantalla de bloqueo cuando
  se acaba el tiempo.
- **Tiempo extra solo dentro de la franja de juego (2.6.1-rs3):** fuera de ella
  la solicitud se rechaza.
- **Tiempo extra editable (2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (topic `bonus_set`) fija los minutos extra del día a un valor exacto, de modo
  que el tiempo extra retirado en una consola también se retira en las demás.

El puente MQTT es un cliente MQTT estándar: Home Assistant no es obligatorio.
Cualquier cliente MQTT puede usar la [API MQTT](../mqtt-api.md), se incluye un
[panel MQTT](../../tools/mqtt-dashboard.html) independiente y las
notificaciones sin Home Assistant se explican en la
[guía de notificaciones](../notifications.md) (ntfy/Telegram mediante un relé
de Node-RED).

---

## Instalación y requisitos

### Requisitos

- Una Switch con el CFW **Atmosphère** (ver [Probado con](#probado-con)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (obligatorio desde 2.0; consulta su documentación para instalarlo y activar
  las notificaciones). Para la pantalla de bloqueo, el menú de Ultrahand 2.6.4
  de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, adjunto a la release).
- Opcional: Home Assistant **2026.5** o posterior con un broker MQTT, para el
  puente.

### Descarga

Descarga el paquete de la
[**release 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b):

| Archivo | Contenido |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` e `INSTALL.txt` |
| `ovlmenu.ovl` | Menú opcional de Ultrahand 2.6.4 con la petición de bloqueo, para la pantalla de bloqueo |
| `SHA256SUMS.txt` | SHA-256 de las descargas |

Comprueba las descargas antes de copiarlas:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Las compilaciones de commits más recientes son el artefacto `nsparentalcontrol`
del [workflow Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Las releases del proyecto original siguen disponibles en
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Instalar o actualizar

1. Instala Ultrahand Overlay.
2. **Descomprime la release en la raíz de la tarjeta SD**, no dentro de
   `/atmosphere/contents/`: sus entradas son relativas a la raíz
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Opcionalmente copia `ovlmenu.ovl` en `/switch/.overlays/` (sustituye el
   menú original de Ultrahand).
4. Reinicia la consola.

| Archivo | Destino | Descripción |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | El núcleo del sistema como *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | Archivo de descripción para Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Archivo obligatorio para que el sysmodule arranque con la consola |
| parental_control.ovl | /switch/.overlays | El overlay (necesita Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Plantilla opcional del puente de Home Assistant, desactivada. Cópiala a `bridge.json` solo para usar el puente |
| ovlmenu.ovl (opcional, adjunto a la [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), compilado desde [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Menú de Ultrahand 2.6.4 con la petición de bloqueo, para la pantalla de bloqueo completa. Sustituye el menú original |

> [!IMPORTANT]
> - Instala el **sysmodule y el overlay del mismo paquete**: sus comandos IPC
>   deben coincidir.
> - Nunca sobrescribas `/config/parental_control/settings.bin` ni
>   `sessions.bin` (PIN, límites e historial de uso).
> - **No** uses "Update Ultrahand" después de instalar `ovlmenu.ovl`: vuelve a
>   instalar el menú original y la pantalla de bloqueo deja de mostrarse (todo
>   lo demás sigue funcionando).
> - Los overlays compilados con otra libultrahand (sys-clk, sys-patch...) no
>   reaccionan a la petición de bloqueo mientras están abiertos: ocúltalos en
>   Ultrahand.

---

## Integración con Home Assistant

El puente viene del
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) de
@duducs9 y está ampliado en este fork. Referencia completa:
[docs/home-assistant.md](../home-assistant.md) (entidades, seguridad,
limitaciones), paso a paso:
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md), topics
en bruto: [docs/mqtt-api.md](../mqtt-api.md).

La consola es siempre el **cliente** MQTT (una conexión TCP saliente, ningún
puerto abierto en la consola). Las entidades se crean por **MQTT discovery**,
sin YAML.

### Archivo de configuración

Copia `config/parental_control/bridge.json.example` a
`/config/parental_control/bridge.json` en la tarjeta SD y pon tus valores (el
archivo se recarga solo):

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

- `broker_host` debe ser una dirección IPv4 con puntos; TLS no está soportado.
- `token`: de 16 a 128 caracteres de `A-Z a-z 0-9 . _ -`; el valor de ejemplo
  se rechaza. Sin un token válido el puente es de solo lectura. El token se
  guarda en texto plano y va incluido en el payload de discovery retenido: usa
  una cuenta del broker dedicada y mantén el broker en la LAN.
- Las escrituras remotas necesitan el token y la autorización en la consola:
  overlay → `Admin` (PIN) → `Remote settings` → `Allowed`. El PIN de
  administrador nunca se publica ni puede cambiarse en remoto.

### Entidades

`<uid>` es el UID de la cuenta con `_` en lugar de `:`.

| Entidad | Tipo | Descripción |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minutos jugados hoy |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minutos restantes hoy (límite + bonus − usados) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Minutos extra concedidos hoy |
| `number.pctrl_<uid>_limit` | number | Límite diario, 0–1440 min, paso 5 |
| `time.pctrl_<uid>_bedtime` | time | Hora de dormir (`00:00:00` = sin definir) |
| `time.pctrl_<uid>_start` | time | Hora mínima de juego (`00:00:00` = sin definir) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Este fork: fija los minutos extra de hoy (puede bajarlos, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Concede 15, 30 o 60 minutos extra para hoy |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Un niño espera más tiempo de juego (detalles en los atributos) |
| `button.pctrl_extra_time_dismiss` | button | Descarta la solicitud de tiempo extra pendiente |
| `switch.pctrl_enabled` | switch | Control parental activado |
| `switch.pctrl_paused` | switch | Este fork: pausa temporal hasta el reposo (solo se crea con un token válido) |
| `sensor.pctrl_current_user` | sensor | Usuario que está jugando (`none` si no hay) |
| `sensor.pctrl_running_game` | sensor | Aplicación en ejecución (`none` si no hay) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Cambios remotos permitidos |
| `sensor.pctrl_version` | sensor | Versión del sysmodule |

Las dos entidades `time` requieren Home Assistant 2026.5 o posterior.

### Comandos

Con el `base_topic` por defecto; cada payload lleva el token. Los comandos
**no** deben publicarse retenidos (los comandos retenidos se ignoran).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 o 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, este fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 inicia, 0 termina la pausa temporal, este fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Todos los mensajes van con QoS 0 y sesión limpia, así que un comando enviado
mientras la consola está en reposo se pierde: Home Assistant debe reenviar los
valores objetivo periódicamente, o usar `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)), que espera
a que la consola esté en línea. Los archivos listos para Home Assistant están en
[`ha/`](../../ha/).

### Escribir límites sin llenar la pantalla de avisos

Cada límite que recibe la consola muestra **"<usuario> settings updated
remotely"** (la integración oficial de Nintendo hace lo mismo en sus consolas).
Se puede recalcular cada minuto, pero solo hay que **escribir** un límite cuando
importa:

| Caso | Usuarios | Cuándo |
|--|--|--|
| No quedan minutos o se está fuera de la franja | todos | al momento |
| Un adulto cambió el presupuesto o dio tiempo extra | todos | al momento |
| Usuario jugando (`sensor.pctrl_current_user`) | ese usuario | al empezar; luego como mucho cada 5 min y solo si difiere en 2 min o más |
| Usuario que no juega | — | nunca |

Trampas encontradas en la práctica: la sincronización de la consola justo
después de tu propia escritura no es actividad; `used` y `remaining` cambian en
segundos distintos, así que el objetivo oscila ±1 (60 → 61 → 60) si no se
admite una tolerancia de 2 min; un `time_pattern` más un disparador de estado
ejecutan la automatización dos veces por minuto; `sensor.pctrl_current_user`
pasa a `none` cada pocos minutos. Detalles en *Writing limits without flooding
the screen* de [docs/home-assistant.md](../home-assistant.md).

Para una consola de la integración oficial de Nintendo vale lo mismo con una
**tolerancia de 1 minuto**: su uso y el total compartido se actualizan en
segundos distintos. Además, cuando el objetivo se calcula a partir de dos
sensores, puede saltar unos milisegundos (60 → 69 → 60) mientras uno se pone al
día; exige que esté **estable unos 10 s** antes de escribir.

---

## Probado con

**Necesita un CFW (Atmosphère).**

| Firmware | Atmosphere | Estado |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Funciona |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Funciona (verificado con este fork, 2.6.1-rs4b, con el menú de Ultrahand 2.6.4 de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): pantalla de bloqueo, PIN de administrador, modo reposo, tiempo extra y el puente de Home Assistant) |
| 21.2.0 | 1.10.2 | ✅ Funciona |
| 21.2.0 | 1.12.1 | ✅ Funciona |
| 23.0.1 | 1.12.1 | ✅ Funciona |

Solo 21.1.0 se probó con este fork; las demás filas vienen de la tabla del
proyecto original (ver el [Changelog](../../Changelog.md)).

Enlazado con:
- libnx 4.12.0-1
- libultrahand del fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (rama `rachosol/parental-lock`, Ultrahand 2.6.4 más la petición de bloqueo)

---

## Arquitectura y tecnologías

- **Lenguaje:** C++20 sobre libnx, compilado con devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`): backend residente
  que supervisa el uso de los juegos, aplica las reglas de juego y guarda la
  configuración y el historial en `/config/parental_control/` (`settings.bin`,
  `sessions.bin`, ver
  [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`): overlay Tesla/Ultrahand para información y
  configuración, enlazado con libultrahand (submódulo
  [`libultrahand/`](../../libultrahand/)). Nunca lee la base de datos: habla con
  el sysmodule mediante el servicio IPC `pctrl`.
- **Puente MQTT** (`sysmodule/source/bridge/`): opcional, se ejecuta en su
  propio hilo del sysmodule, desactivado por defecto.
- **Vigilante de reposo** (`sysmodule/source/sleep_watcher.cpp`): hilo de
  gestión de energía que termina la pausa temporal.
- **Pantalla de bloqueo:** el sysmodule crea
  `sdmc:/config/parental_control/lock.request`; el menú de Ultrahand parcheado
  abre `parental_control.ovl --lock`.

La lista de comandos IPC está duplicada en `sysmodule/source/ipc/Command.hpp` y
`overlay/src/Command.hpp`; ambos enums deben ser idénticos. Este fork añade al
final:

| Valor | Comando | Argumento / respuesta |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 inicia la pausa, 0 la termina. Falla si la pausa no está disponible |
| 39 | `GetTemporaryPauseStatus` | Respuesta `u32`: bit 0 = en pausa, bit 1 = pausa disponible |
| 40 | `GetParentalLockState` | Respuesta `u32`: bit 0 = pantalla de bloqueo activa, bit 1 = fuera de la franja de juego |
| 41 | `RequestSleep` | Pone la consola en reposo, como una pulsación corta de POWER. Falla si no es posible |

---

## Compilar desde el código fuente

Requisitos: Linux con la toolchain devkitPro **devkitA64** y **libnx**, y
Python 3 para empaquetar. Las pruebas unitarias en el host solo necesitan un
compilador C++20.

    git clone --recurse-submodules https://github.com/rachosol/NSParentalControl.git
    cd NSParentalControl
    bash scripts/setup-toolchain.sh     # Debian/Ubuntu: dkp-pacman + switch-dev
    export DEVKITPRO=/opt/devkitpro
    export PATH="$PATH:/opt/devkitpro/bin"

    make -C tests              # pruebas unitarias en el host
    make -C tests switch       # comprobación de compilación cruzada para Switch
    make -C sysmodule          # -> sysmodule/out.nosync/exefs.nsp
    make -C overlay            # -> overlay/parental_control.ovl
    python3 scripts/package.py # -> dist/NSParentalControl-<version>-HA.zip

> **Nota de red:** `devkitpro.org` está protegido por Cloudflare y bloquea las
> IP de salida de centros de datos / nube (HTTP 403). Ejecuta el script de
> instalación desde una conexión normal (doméstica / de oficina). Pasos
> manuales: [wiki de devkitPro pacman](https://devkitpro.org/wiki/devkitPro_pacman).

El paquete nunca contiene el `bridge.json` real, así que una actualización no
puede sobrescribir una configuración de Home Assistant existente.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) se
ejecuta en cada push, en los pull requests y a demanda dentro del contenedor
`devkitpro/devkita64`: pruebas, sysmodule, overlay y paquete, subidos como el
artefacto `nsparentalcontrol`. Proceso de release y reglas de documentación:
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## Autor y licencia

Fork mantenido por **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Proyecto original: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
de @TristanIsrael ([próximas funciones](https://github.com/users/TristanIsrael/projects/6/views/1)).

Créditos:
- @TristanIsrael por el [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) original.
- @duducs9 por el puente MQTT de Home Assistant ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) en el que se basa este fork.
- @SciresM por Atmosphère.
- @WerWolv por la [librería Tesla](https://github.com/WerWolv/libtesla).
- @ppkantorski por [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde por el servidor IPC (de TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) por correcciones y mejoras.
- **Brad Conte** por las implementaciones de AES y SHA256 ([GitHub](https://github.com/B-Con/crypto-algorithms)) - sin licencia.

Librerías enlazadas o código reutilizado: Tesla, libNX, libultrahand, AES y
SHA256 de Brad Conte. Referencia: https://github.com/switchbrew/switch-examples/tree/master

El código fuente y los binarios están bajo la [licencia GPL v3](../../LICENSE)
([texto](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Puedes:
- usarlo libremente,
- modificarlo.

Debes:
- compartir tus cambios haciendo commit en este repositorio o en tu propio fork.
- dar crédito al proyecto original en tus forks.

No está permitido:
- cerrar el código fuente,
- vender el producto,
- reutilizar el código fuente en un producto comercial.
