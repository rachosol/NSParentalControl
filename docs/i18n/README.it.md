<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Logo di NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Controllo parentale offline per Nintendo Switch, con un bridge MQTT opzionale per Home Assistant e una schermata di blocco a schermo intero.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#testato-con)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#autore-e-licenza)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <strong>Italiano</strong> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control è un semplice sistema di controllo parentale per Nintendo
Switch che non richiede accesso a Internet né uno smartphone per funzionare.
Questo repository è un fork attivo di
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) di
@TristanIsrael, basato sul bridge per Home Assistant proposto da @duducs9 nella
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82). La
versione attuale è
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(modifiche nel [Changelog](../../Changelog.md)). Il controllo parentale
funziona sempre **offline e in locale** sulla console; il bridge di rete è
opzionale e disattivato per impostazione predefinita.

Documentazione (in inglese): [manuale utente](../manual.md) ·
[integrazione con Home Assistant](../home-assistant.md) ·
[guida rapida per Home Assistant](../quick-start-home-assistant.md) ·
[API MQTT](../mqtt-api.md) · [notifiche senza Home Assistant](../notifications.md) ·
[manutenzione di questo fork](../MAINTAINING.md).

---

## Schermate

| | |
|--|--|
| ![Menu principale di Tesla](../2025102321560900.jpg)<br>**Menu principale di Tesla** | ![Menu principale del controllo parentale](../2025102321561600.jpg)<br>**Menu principale del controllo parentale** |
| ![PIN amministratore](../2025102321562400.jpg)<br>**PIN amministratore** | ![Menu di amministrazione](../2025102321564400.jpg)<br>**Menu di amministrazione** |
| ![Impostazione dei limiti](../2025102321565700.jpg)<br>**Impostazione dei limiti** | |

---

## Funzionalità principali

Due tipi di utenti: i **giocatori** (il cui tempo di gioco è limitato) e
l'**amministratore** (che definisce le regole, protetto da un PIN).

### Funzionalità del progetto originale

- **Tempo di gioco:** i giocatori consultano il tempo giocato e quello residuo
  (dalla 1.0); viene contato solo il tempo trascorso in un gioco in
  esecuzione, non il menu HOME.
- **Blocco:** quando il tempo è scaduto, il gioco viene interrotto (dalla 1.0).
- **Notifiche:** ogni 15 minuti e ogni minuto negli ultimi 5 minuti (dalla
  1.2); cronologia di utilizzo (dalla 1.2).
- **PIN amministratore:** protegge la configurazione - *il PIN predefinito è
  A A A A* (dalla 1.0).
- **Regole:** attivare o disattivare il controllo parentale e le notifiche,
  limiti giornalieri individuali (dalla 1.3), ora di andare a dormire (dalla
  2.1), fascia di gioco con orario minimo di inizio e ora di andare a dormire
  (dalla 2.2), giochi bloccati per utente (dalla 2.4), livello di log
  Debug/Information (dalla 1.2).
- **Lingue:** inglese, francese e cinese semplificato (dalla 2.3).
- **Home Assistant via MQTT** (dalla 2.5): monitorare l'utilizzo, modificare i
  limiti, concedere tempo extra per la giornata; richieste di tempo extra dalla
  console con concessioni di 15, 30 o 60 minuti e rifiuto (dalla 2.6), gestite
  dalla notifica sul telefono (dalla 2.6.1). Le modifiche remote vanno
  autorizzate sulla console (`Remote settings`).

### Aggiunte di questo fork

- **Pausa temporanea (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep`
  sospende il conteggio e il blocco finché la console non va in standby, si
  spegne o si riavvia. Esiste solo in RAM (mai in `settings.bin`) e non viene
  proprio offerta se il modulo di gestione dell'alimentazione (`psc:m`, ID
  modulo `0xA1`) non può essere registrato. Revocabile da Home Assistant
  (`switch.pctrl_paused`).
- **Tempo di gioco condiviso tra console:** Home Assistant legge l'utilizzo e
  scrive il limite e la fascia di gioco di ogni utente di ogni console (vedi
  *Shared play time across consoles* in
  [docs/home-assistant.md](../home-assistant.md)).
- **Sospendere invece di chiudere (2.6.1-rs2):** quando il tempo è scaduto, il
  gioco viene sospeso nel menu HOME, senza perdere progressi; un gioco sospeso
  non conta come tempo di gioco.
- **Tutte le lingue della console (2.6.1-rs2):** spagnolo, tedesco, italiano,
  portoghese, olandese, russo, giapponese, coreano e cinese tradizionale.
- **Schermata di blocco a schermo intero (2.6.1-rs3):** appare quando il limite
  giornaliero è esaurito o la fascia di gioco è terminata, con
  `Request extra time`, `Sleep mode` (sperimentale) e
  `Disable parental control` (PIN amministratore, pausa temporanea). B, HOME e
  la combinazione dell'overlay non la chiudono; il motivo mostrato segue le
  regole finché è visualizzata. Richiede il menu Ultrahand di
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Nessun utente selezionato (2.6.1-rs4b):** i forwarder homebrew, un gioco
  avviato tenendo premuto R (menu homebrew) e i primi minuti dopo l'avvio non
  hanno un utente; si applicano le regole dell'utente più restrittivo della
  console e il tempo viene conteggiato a quell'utente. L'album (menu homebrew
  in modalità applet) conta come tempo di gioco e viene coperto dalla
  schermata di blocco quando il tempo è scaduto.
- **Tempo extra solo all'interno della fascia di gioco (2.6.1-rs3):** al di
  fuori la richiesta viene rifiutata.
- **Tempo extra modificabile (2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (topic `bonus_set`) imposta i minuti extra di oggi su un valore esatto, così
  il tempo extra ritirato su una console viene rimosso anche dalle altre.

Il bridge MQTT è un client MQTT standard: Home Assistant non è obbligatorio.
Qualsiasi client MQTT può usare l'[API MQTT](../mqtt-api.md), è incluso un
[pannello MQTT](../../tools/mqtt-dashboard.html) autonomo e le notifiche senza
Home Assistant sono descritte nella [guida alle notifiche](../notifications.md)
(ntfy/Telegram tramite un relay Node-RED).

---

## Installazione e requisiti

### Requisiti

- Una Switch con il CFW **Atmosphère** (vedi [Testato con](#testato-con)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (obbligatorio dalla 2.0; consulta la sua documentazione per installarlo e
  attivare le notifiche). Per la schermata di blocco, il menu Ultrahand 2.6.4
  di [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, allegato alla release).
- Opzionale: Home Assistant **2026.5** o successivo con un broker MQTT, per il
  bridge.

### Download

Scarica il pacchetto dalla
[**release 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b):

| File | Contenuto |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` e `INSTALL.txt` |
| `ovlmenu.ovl` | Menu Ultrahand 2.6.4 opzionale con la richiesta di blocco, per la schermata di blocco |
| `SHA256SUMS.txt` | SHA-256 dei download |

Verifica i download prima di copiarli:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Le build dei commit più recenti sono l'artefatto `nsparentalcontrol` del
[workflow Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Le release del progetto originale restano disponibili su
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Installare o aggiornare

1. Installa Ultrahand Overlay.
2. **Estrai la release nella radice della scheda SD**, non dentro
   `/atmosphere/contents/`: le sue voci sono relative alla radice
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Facoltativamente copia `ovlmenu.ovl` in `/switch/.overlays/` (sostituisce il
   menu Ultrahand originale).
4. Riavvia la console.

| File | Destinazione | Descrizione |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | Il nucleo del sistema come *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | File di descrizione per Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | File obbligatorio per avviare il sysmodule all'accensione |
| parental_control.ovl | /switch/.overlays | L'overlay (richiede Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Modello opzionale del bridge per Home Assistant, disattivato. Copialo in `bridge.json` solo per usare il bridge |
| ovlmenu.ovl (opzionale, allegato alla [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), compilato da [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Menu Ultrahand 2.6.4 con la richiesta di blocco, per la schermata di blocco a schermo intero. Sostituisce il menu originale |

> [!IMPORTANT]
> - Installa **sysmodule e overlay dallo stesso pacchetto**: i loro comandi IPC
>   devono coincidere.
> - Non sovrascrivere mai `/config/parental_control/settings.bin` né
>   `sessions.bin` (PIN, limiti e cronologia di utilizzo).
> - **Non** usare "Update Ultrahand" dopo aver installato `ovlmenu.ovl`:
>   reinstalla il menu originale e la schermata di blocco non viene più
>   mostrata (tutto il resto continua a funzionare).
> - Gli overlay compilati con un'altra libultrahand (sys-clk, sys-patch...) non
>   reagiscono alla richiesta di blocco mentre sono aperti: nascondili in
>   Ultrahand.

---

## Integrazione con Home Assistant

Il bridge deriva dalla
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) di
@duducs9 ed è esteso in questo fork. Riferimento completo:
[docs/home-assistant.md](../home-assistant.md) (entità, sicurezza,
limitazioni), passo per passo:
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md), topic
grezzi: [docs/mqtt-api.md](../mqtt-api.md).

La console è sempre il **client** MQTT (una connessione TCP in uscita, nessuna
porta aperta sulla console). Le entità vengono create tramite **MQTT
discovery**, senza YAML.

### File di configurazione

Copia `config/parental_control/bridge.json.example` in
`/config/parental_control/bridge.json` sulla scheda SD e inserisci i tuoi
valori (il file viene ricaricato automaticamente):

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

- `broker_host` deve essere un indirizzo IPv4 in notazione puntata; TLS non è
  supportato.
- `token`: da 16 a 128 caratteri tra `A-Z a-z 0-9 . _ -`; il valore di esempio
  viene rifiutato. Senza un token valido il bridge è in sola lettura. Il token è
  salvato in chiaro e incluso nel payload di discovery retained: usa un account
  dedicato sul broker e mantieni il broker nella LAN.
- Le scritture remote richiedono sia il token sia l'autorizzazione sulla
  console: overlay → `Admin` (PIN) → `Remote settings` → `Allowed`. Il PIN
  amministratore non viene mai pubblicato e non può essere modificato da
  remoto.

### Entità

`<uid>` è l'UID dell'account con `_` al posto di `:`.

| Entità | Tipo | Descrizione |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minuti giocati oggi |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minuti rimanenti oggi (limite + bonus − usati) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Minuti extra concessi oggi |
| `number.pctrl_<uid>_limit` | number | Limite giornaliero, 0–1440 min, passo 5 |
| `time.pctrl_<uid>_bedtime` | time | Ora di andare a dormire (`00:00:00` = non impostata) |
| `time.pctrl_<uid>_start` | time | Orario minimo di gioco (`00:00:00` = non impostato) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Questo fork: imposta i minuti extra di oggi (può ridurli, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Concede 15, 30 o 60 minuti extra per oggi |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Un bambino attende altro tempo di gioco (dettagli negli attributi) |
| `button.pctrl_extra_time_dismiss` | button | Rifiuta la richiesta di tempo extra in sospeso |
| `switch.pctrl_enabled` | switch | Controllo parentale attivo |
| `switch.pctrl_paused` | switch | Questo fork: pausa temporanea fino allo standby (creata solo con un token valido) |
| `sensor.pctrl_current_user` | sensor | Utente che sta giocando (`none` se inattivo) |
| `sensor.pctrl_running_game` | sensor | Applicazione in esecuzione (`none` se inattivo) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Modifiche remote consentite |
| `sensor.pctrl_version` | sensor | Versione del sysmodule |

Per le due entità `time` è richiesto Home Assistant 2026.5 o successivo.

### Comandi

Con il `base_topic` predefinito; ogni payload contiene il token. I comandi
**non** devono essere retained (i comandi retained vengono ignorati).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 o 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, questo fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 avvia, 0 termina la pausa temporanea, questo fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Tutti i messaggi usano QoS 0 con sessione pulita, quindi un comando inviato
mentre la console è in standby va perso: Home Assistant dovrebbe reinviare
periodicamente i valori obiettivo, oppure usare `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)), che attende
che la console sia online. I file pronti per Home Assistant si trovano in
[`ha/`](../../ha/).

### Scrivere i limiti senza inondare lo schermo

Ogni limite ricevuto dalla console mostra **"<user> settings updated
remotely"** (l'integrazione ufficiale di Nintendo fa lo stesso sulle sue
console). Ricalcola pure ogni minuto, ma **scrivi** un limite solo quando
serve:

| Caso | Utenti | Quando |
|--|--|--|
| Minuti esauriti, o fuori dalla fascia | tutti | subito |
| Un genitore ha cambiato il budget o concesso tempo extra | tutti | subito |
| Utente che gioca (`sensor.pctrl_current_user`) | quell'utente | all'avvio, poi al massimo ogni 5 min e solo se la differenza è di 2 min o più |
| Utente che non gioca | — | mai |

Trappole emerse nella pratica: la sincronizzazione della console subito dopo la
tua scrittura non è attività; `used` e `remaining` cambiano in secondi diversi,
quindi l'obiettivo oscilla di ±1 (60 → 61 → 60) se non ammetti 2 min di
tolleranza; un `time_pattern` più un trigger di stato viene eseguito due volte
al minuto; `sensor.pctrl_current_user` passa a `none` ogni pochi minuti.
Dettagli in *Writing limits without flooding the screen* di
[docs/home-assistant.md](../home-assistant.md).

Per una console gestita dall'integrazione ufficiale Nintendo vale lo stesso con
una **tolleranza di 1 minuto**: il suo utilizzo e il totale condiviso si
aggiornano in secondi diversi. Inoltre, quando l'obiettivo è calcolato da due
sensori, può saltare per qualche millisecondo (60 → 69 → 60) mentre uno dei due
si aggiorna; richiedi che sia **stabile per ~10 s** prima di scrivere.

---

## Testato con

**Richiede un CFW (Atmosphère).**

| Firmware | Atmosphere | Stato |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Funziona |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Funziona (verificato con questo fork, 2.6.1-rs4b, con il menu Ultrahand 2.6.4 di [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): schermata di blocco, PIN amministratore, standby, tempo extra e bridge per Home Assistant) |
| 21.2.0 | 1.10.2 | ✅ Funziona |
| 21.2.0 | 1.12.1 | ✅ Funziona |
| 23.0.1 | 1.12.1 | ✅ Funziona |

Solo la 21.1.0 è stata testata con questo fork; le altre righe provengono dalla
tabella del progetto originale (vedi il [Changelog](../../Changelog.md)).

Collegato con:
- libnx 4.12.0-1
- libultrahand del fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (branch `rachosol/parental-lock`, Ultrahand 2.6.4 più la richiesta di blocco)

---

## Architettura e tecnologie

- **Linguaggio:** C++20 su libnx, compilato con devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`): backend residente
  che monitora l'utilizzo dei giochi, applica le regole di gioco e salva
  impostazioni e cronologia in `/config/parental_control/` (`settings.bin`,
  `sessions.bin`, vedi
  [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`): overlay Tesla/Ultrahand per informazioni e
  configurazione, collegato a libultrahand (sottomodulo
  [`libultrahand/`](../../libultrahand/)). Non legge mai il database: comunica
  con il sysmodule tramite il servizio IPC `pctrl`.
- **Bridge MQTT** (`sysmodule/source/bridge/`): opzionale, gira in un proprio
  thread del sysmodule, disattivato per impostazione predefinita.
- **Monitor dello standby** (`sysmodule/source/sleep_watcher.cpp`): thread di
  gestione dell'alimentazione che termina la pausa temporanea.
- **Schermata di blocco:** il sysmodule crea
  `sdmc:/config/parental_control/lock.request`; il menu Ultrahand modificato
  apre `parental_control.ovl --lock`.

L'elenco dei comandi IPC è duplicato in `sysmodule/source/ipc/Command.hpp` e
`overlay/src/Command.hpp`; i due enum devono restare identici. Questo fork
aggiunge in coda:

| Valore | Comando | Argomento / risposta |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 avvia la pausa, 0 la termina. Fallisce se la pausa non è disponibile |
| 39 | `GetTemporaryPauseStatus` | Risposta `u32`: bit 0 = in pausa, bit 1 = pausa disponibile |
| 40 | `GetParentalLockState` | Risposta `u32`: bit 0 = schermata di blocco attiva, bit 1 = fuori dalla fascia di gioco |
| 41 | `RequestSleep` | Mette la console in standby, come una pressione breve di POWER. Fallisce se non è possibile |

---

## Compilare dai sorgenti

Requisiti: Linux con la toolchain devkitPro **devkitA64** e **libnx**, e
Python 3 per il packaging. I test unitari sull'host richiedono solo un
compilatore C++20.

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

> **Nota sulla rete:** `devkitpro.org` è protetto da Cloudflare e blocca gli IP
> in uscita di data center / cloud (HTTP 403). Esegui lo script di
> installazione da una connessione normale (domestica / d'ufficio). Passaggi
> manuali: [wiki di devkitPro pacman](https://devkitpro.org/wiki/devkitPro_pacman).

Il pacchetto non contiene mai il `bridge.json` reale, quindi un aggiornamento
non può sovrascrivere una configurazione di Home Assistant esistente.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) viene
eseguito a ogni push, sulle pull request e su richiesta nel container
`devkitpro/devkita64`: test, sysmodule, overlay e pacchetto, caricati come
artefatto `nsparentalcontrol`. Processo di release e regole della
documentazione: [docs/MAINTAINING.md](../MAINTAINING.md).

---

## Autore e licenza

Fork mantenuto da **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Progetto originale: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
di @TristanIsrael ([funzionalità in arrivo](https://github.com/users/TristanIsrael/projects/6/views/1)).

Riconoscimenti:
- @TristanIsrael per l'originale [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl).
- @duducs9 per il bridge MQTT per Home Assistant ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) su cui si basa questo fork.
- @SciresM per Atmosphère.
- @WerWolv per la [libreria Tesla](https://github.com/WerWolv/libtesla).
- @ppkantorski per [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde per il server IPC (da TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) per correzioni di bug e miglioramenti.
- **Brad Conte** per le implementazioni di AES e SHA256 ([GitHub](https://github.com/B-Con/crypto-algorithms)) - senza licenza.

Librerie collegate o codice riutilizzato: Tesla, libNX, libultrahand, AES e
SHA256 di Brad Conte. Riferimento: https://github.com/switchbrew/switch-examples/tree/master

Il codice sorgente e i binari sono distribuiti con [licenza GPL v3](../../LICENSE)
([testo](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Puoi:
- usarlo liberamente,
- modificarlo.

Devi:
- condividere le tue modifiche con un commit su questo repository o sul tuo fork.
- citare il progetto originale nei tuoi fork.

Non è consentito:
- chiudere i sorgenti,
- vendere il prodotto,
- riutilizzare il codice sorgente in un prodotto commerciale.
