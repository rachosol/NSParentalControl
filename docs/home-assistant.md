# Home Assistant integration

A step-by-step checklist from a fresh console to granting play time from the
phone is in [`quick-start-home-assistant.md`](quick-start-home-assistant.md).

The sysmodule can publish the state of the parental control to a local
[Home Assistant](https://www.home-assistant.io/) installation over MQTT, and
accept commands from it (daily limits, playtime window, extra time, on/off and,
since 2.6.1-rs1 in the rachosol fork, the temporary pause).

The integration is **optional and disabled by default**. The console keeps
working exactly as before without a broker: no network code runs when
`enabled` is `false` in `bridge.json`.

## Architecture

```
Nintendo Switch (sysmodule)                 Home Assistant host
┌───────────────────────────┐               ┌──────────────────────────┐
│ monitor / history / IPC   │               │   Mosquitto broker       │
│        ▲                  │   MQTT/TCP    │        ▲                 │
│        │ helpers          │◄─────────────►│        │                 │
│   bridge thread ──────────┘  port 1883    │   MQTT integration       │
└───────────────────────────┘   (LAN)       │   (discovery)            │
                                            └──────────────────────────┘
```

- The console is always the MQTT **client**: it opens one outbound TCP
  connection to the broker. No port is opened on the console.
- The bridge runs in its own thread, so an unreachable broker never delays the
  monitoring loop or the overlay.
- Entities are created by **MQTT discovery**: the console publishes one retained
  discovery payload, Home Assistant creates the device and its entities. No YAML
  is needed on the Home Assistant side.
- Every state topic is **retained**, so Home Assistant restores the last known
  value after a restart. The availability topic uses MQTT **last will**: the
  entities become `unavailable` when the console stops answering.

## Requirements

- Home Assistant **2026.5** or later. The MQTT `time` platform used by the
  `bedtime` and `start` entities was introduced in Home Assistant 2026.5
  ([release notes](https://www.home-assistant.io/blog/2026/05/06/release-20265),
  [MQTT Time](https://www.home-assistant.io/integrations/time.mqtt/)). Older
  versions ignore those two entities; the sensors, the daily limit and the
  extra-time button keep working.
- Home Assistant OS (or Container) with the **Mosquitto broker** app/add-on.
- The console and the Home Assistant host on the same LAN.
- NS Parental Control **2.6.0** or later (sysmodule + overlay); **2.6.1-rs1**
  (rachosol fork) for the temporary pause (`switch.pctrl_paused`).

## Setup

### 1. Create a broker account for the console

In Home Assistant: **Settings → Add-ons → Mosquitto broker → Configuration**, add
a login for the console:

```yaml
logins:
  - username: pctrl
    password: change-this-password
```

Save, then restart the Mosquitto add-on.

### 2. Write `bridge.json` on the SD card

Create `/config/parental_control/bridge.json` on the SD card (the directory
already exists once the sysmodule has run at least once). Start from
[`ha/bridge.json.example`](../ha/bridge.json.example):

```json
{
  "enabled": true,
  "remote_management": false,
  "broker_host": "192.168.1.10",
  "broker_port": 1883,
  "username": "pctrl",
  "password": "change-this-password",
  "client_id": "switch-pctrl",
  "base_topic": "pctrl",
  "discovery_prefix": "homeassistant",
  "token": "CHANGE_ME",
  "state_interval_seconds": 30
}
```

| Field | Description |
|---|---|
| `enabled` | Starts the bridge. `false` (default) keeps the console fully offline. |
| `remote_management` | Accepts write commands. Also toggled from the console (see below). |
| `broker_host` | **Dotted IPv4 address** of the broker (host names are not supported). |
| `broker_port` | MQTT port, `1883` by default. TLS is not supported. |
| `username` / `password` | Broker credentials (empty for an anonymous broker). |
| `client_id` | MQTT client id, must be unique on the broker. |
| `base_topic` | Root of the topics (`pctrl` by default). |
| `discovery_prefix` | Home Assistant discovery prefix (`homeassistant` by default). |
| `token` | Shared secret required by **every** command. 16 to 128 characters from `A-Z a-z 0-9 . _ -`. The public example value (`CHANGE_ME`) is rejected. |
| `state_interval_seconds` | State publication period, 10 to 300 seconds. |

The token must be a long random value: generate one with a password manager or
`openssl rand -hex 32`. The public values used in the documentation and in
`ha/bridge.json.example` are **rejected**, precisely so that copying an example
cannot protect a real installation with a known secret.

If the token is missing or invalid, the bridge still publishes the read-only
sensors, but it **refuses every command** and does not create the writable
entities (daily limit, bed time, play start, extra-time buttons, dismiss button,
on/off switch). The discovery payload therefore never contains an empty or
broken command template. Fix the token in `bridge.json`; the file is reloaded
automatically.

The token is stored **in clear text** in `bridge.json` on the SD card and is
embedded in the retained MQTT discovery payload, because the writable entities
send it in their command templates. Any client that can subscribe to the topics
of the broker, or read the SD card, can read it. Use a **dedicated broker
account** for the console, deny the other clients access to the `pctrl/#` topics,
and keep the broker on the LAN.

The file is read when the sysmodule starts and every 15 seconds while the bridge
is idle, so a new file is picked up without rebooting the console.

### 3. Allow remote changes on the console (opt-in)

Publishing the state needs no confirmation, but **changing** the settings does.
In the overlay: **Admin → Remote settings → Allowed**. The switch only appears
when `enabled` is `true` in `bridge.json`. With a missing or invalid token it
stays `Blocked` and cannot be enabled until the token is fixed.

The setting is stored in `bridge.json` (`remote_management`), so it survives a
reboot. Set it back to `Blocked` to make the console read-only again.

When the `switch.pctrl_enabled` entity turns the parental control back on, the
monitor resumes within a second, exactly as if the switch had been toggled in the
overlay: disabling the control from the overlay does not require a reboot to
re-enable it remotely.

### 4. Check in Home Assistant

**Settings → Devices & services → MQTT** should show a device named
**Parental Control**. If it does not appear, listen to `pctrl/#` in the MQTT
integration to see what the console publishes.

## Entities

One set of entities is created per console user (the identifier is the account
UID, e.g. `1234_5678` for the UID `1234:5678`). The writable entities are only
created when the token is valid; with an invalid token the bridge exposes the
read-only sensors.

| Entity | Type | Meaning |
|---|---|---|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minutes played today |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minutes left today (limit + bonus − used) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Extra minutes granted today |
| `number.pctrl_<uid>_limit` | number (slider) | Daily limit, 0–1440 min, step 5 |
| `time.pctrl_<uid>_bedtime` | time | Bed time (`00:00:00` = not set) |
| `time.pctrl_<uid>_start` | time | Earliest play time (`00:00:00` = not set) |
| `number.pctrl_<uid>_bonus_today` | number (min) | rachosol: sets today's extra minutes (can lower them, 0–1440) |
| `button.pctrl_<uid>_bonus_add` | button | Grants 15 extra minutes for today |
| `button.pctrl_<uid>_bonus_add_30` | button | Grants 30 extra minutes for today |
| `button.pctrl_<uid>_bonus_add_60` | button | Grants 60 extra minutes for today |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | A child is waiting for more play time (details in the attributes) |
| `button.pctrl_extra_time_dismiss` | button | Dismisses the pending extra time request |
| `switch.pctrl_enabled` | switch | Parental control enabled |
| `switch.pctrl_paused` | switch | Temporary pause (2.6.1-rs1): `on` = no counting and no blocking until the console sleeps, shuts down or reboots. Only created with a valid token |
| `sensor.pctrl_current_user` | sensor | User currently playing (`none` if idle) |
| `sensor.pctrl_running_game` | sensor | Running application (`none` if idle) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Remote changes allowed |
| `sensor.pctrl_version` | sensor | Sysmodule version |

When a user is removed from the console **while the bridge is running**, the
next discovery refresh removes the matching entities. Home Assistant does not
remove a component that merely disappears from the device payload, so the bridge
first republishes the device discovery payload with those components declared by
their platform only (the removal form required by Home Assistant), then
publishes the regular payload without them. The removed user's retained state
topics are cleared at the same time.

## Topics and commands

Topics, with the default `base_topic`:

| Topic | Direction | Payload |
|---|---|---|
| `pctrl/availability` | console → broker | `online` / `offline` (retained, last will) |
| `pctrl/state/...` | console → broker | State values (retained) |
| `pctrl/cmd/<uid>/limit` | Home Assistant → console | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | Home Assistant → console | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | Home Assistant → console | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus_set` | Home Assistant → console | `{"token":"...","value":0}` (0–1440, rachosol) |
| `pctrl/cmd/<uid>/bonus` | Home Assistant → console | `{"token":"...","value":15}` (15, 30 or 60) |
| `pctrl/cmd/enabled` | Home Assistant → console | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | Home Assistant → console | `{"token":"...","value":0}` (1 starts, 0 ends the temporary pause) |
| `pctrl/cmd/extra_time/dismiss` | Home Assistant → console | `{"token":"..."}` |

The commands are subscribed at QoS 0: a QoS 1 subscription could deliver the same command twice after a reconnection, and "add 15 minutes" is not idempotent. They are applied through the same helpers
as the overlay, so the usage history, the storage format and the tamper
protection are untouched.

When the bridge is disabled, or when `base_topic` changes, the bridge publishes
a retained `offline` on the **old** availability topic before closing the
connection. Otherwise a clean shutdown would suppress the MQTT last will and the
old topic would stay `online` forever. A changed `discovery_prefix` also clears
the previous retained discovery topic.

Command messages must **not** be published with the `retain` flag. The broker
replays a retained message every time the console subscribes (for example when it
wakes up), which would apply a command such as "add 15 minutes" again; the bridge
ignores any command received with the retain flag. The discovery and state
topics stay retained on purpose.

A command payload is limited to 512 bytes plus the token and must be a JSON
object. Larger documents, and documents whose root is not an object, are
rejected before the JSON is parsed, so a malicious message cannot exhaust the
512 KB heap of the sysmodule.

Values are parsed **strictly**; an invalid value is rejected and logged, never
converted to zero:

- A numeric string must be a plain decimal integer with no sign, space, unit or
  trailing character (`"90"` is accepted, `"90abc"`, `" 90"`, `"+90"` and
  `"9.0"` are rejected).
- A JSON number must be finite and integral (`75.0` is accepted, `75.5` is
  rejected) and inside the documented range.
- `enabled` and `paused` accept only `1`, `0`, `true`, `false`, `"1"`, `"0"`, `"true"`,
  `"false"`, `"ON"` and `"OFF"`. Anything else (`"abc"`, `2`, `"TRUE"`, ...) is
  rejected, so a malformed message cannot silently disable the parental control.
- A time must be exactly `HH:MM` or `HH:MM:SS` in 24-hour format (`21:30:00`).
  Seconds are validated but not stored: the console keeps the playtime window in
  minutes.

`{"value":15}` on the bonus topic adds 15 minutes for the **current day**; the
bonus is stored with its date and is ignored the next day. The `+30` and `+60`
buttons send the same command with `30` and `60`.

## Extra time requests

A child can ask for more play time from the console, and a parent answers from
Home Assistant. The console never decides the duration: it only says "I want
more time", and the parent chooses the block to grant.

### Flow

1. A game is running. The child opens the overlay (main menu, **no PIN**):
   `Request extra time` appears after the remaining time.
2. The console stores the request **in memory** and publishes it immediately on
   `pctrl/state/extra_time_request` (`ON`) and
   `pctrl/state/extra_time_request/attributes`.
3. Home Assistant shows `binary_sensor.pctrl_extra_time_request` as `on`. The
   attributes identify the child and the remaining time. The automation
   [`ha/extra-time-request.yaml`](../ha/extra-time-request.yaml) sends an
   actionable notification to the parent phone, with `+15 min`, `+30 min`,
   `+60 min` and `Dismiss` buttons.
4. The parent grants time from the notification, or with the `+15`, `+30` or
   `+60` minutes button of that user, or refuses the request with
   `Dismiss extra time request`. The notification buttons go through the
   script [`ha/grant-bonus-script.yaml`](../ha/grant-bonus-script.yaml)
   (`script.pctrl_grant_bonus`), which waits for the console to be online
   before pressing the bonus button (see *Limitations*).
5. Granting adds the bonus minutes for **today** (the same mechanism as the
   historical `+15` button), clears the pending request and shows
   `Extra play time granted: ...` on the console. Dismissing clears the request
   and shows `Extra time request dismissed`.

### One request at a time

- Only **one request can be pending**, whatever the console user. A second
  request made while the first one is pending is refused: the overlay keeps
  showing `Waiting for approval`.
- The request **expires after 30 minutes**. After it was granted, dismissed or
  expired, a child can immediately ask again: there is **no cooldown**.
- The request is kept **in memory only**: a reboot (or a sysmodule restart)
  drops it. The granted bonus minutes are still persisted with the existing
  day-scoped setting.
- The request does not carry a duration and is never granted automatically.

### Requirements and refusals

The request needs the whole bridge chain: `enabled: true`, a valid token,
`remote_management: true` and a reachable broker. The overlay hides the entry
when the parental control is disabled or when the bridge is not enabled, shows
`Remote settings are blocked` when the opt-in is missing, and reports
`Home Assistant is not available` if the bridge is disabled while the menu is
open. The sysmodule checks the same conditions and answers with one of the
status codes below, so a stale overlay cannot create an invisible request.

The request is **informational**: granting still uses the normal command path
(token + remote management) and the play rules are untouched. The bonus only
adds minutes to the daily limit for the current day; it does **not** move the
bed time or the earliest play time, and it does not bypass them. A game stopped
because the window is closed stays stopped. Disabling the parental control, on
the console or from Home Assistant, drops any pending request.

### Attributes

| Attribute | Meaning |
|---|---|
| `uid` | Account UID of the child (e.g. `1234_5678` in the entity ids) |
| `nickname` | Profile nickname of that child (the UID when the profile disappeared) |
| `pending_minutes` | Minutes since the request (0 to 29, then it expires) |
| `remaining_minutes` | Minutes left today for that child (limit + bonus − used, never negative) |

When no request is pending, the state topic is `OFF` and the attributes topic
contains `{}`. Both topics are retained, so Home Assistant restores the last
known state after a restart.

### Status codes

The overlay receives the same status for the request and for the status query:
`0` ok, `1` a request is already pending, `2` no user or game started, `3` the
bridge is not available, `4` the remote settings are blocked, `5` the parental
control is disabled, `6` internal error (monotonic clock unavailable).

### Topics

| Topic | Direction | Payload |
|---|---|---|
| `pctrl/state/extra_time_request` | console → broker | `ON` / `OFF` (retained) |
| `pctrl/state/extra_time_request/attributes` | console → broker | `{"uid":...,"nickname":...,"pending_minutes":...,"remaining_minutes":...}` or `{}` (retained) |
| `pctrl/cmd/extra_time/dismiss` | Home Assistant → console | `{"token":"..."}` (no `value`) |

The dismiss command covers every user: it has no UID segment. It is only
discovered (and accepted) with a valid token and `remote_management: true`,
exactly like the other buttons.

## Temporary pause

Added in **2.6.1-rs1** (rachosol fork).

- The pause stops the usage counting and the blocking, and cancels a running
  end-of-time countdown. The configured limits, playtime window and blocked
  games are not modified.
- It lives **only in RAM**: it is never written to `settings.bin`. The sysmodule
  registers a power-management module through `psc:m` (module ID `0xA1`) and
  ends the pause when the console is about to sleep or shut down
  (`PscPmState_ReadySleep` / `PscPmState_ReadyShutdown`). A reboot ends it too.
- When `psc:m` cannot be opened or the module cannot be registered, the pause is
  reported as unavailable: the overlay hides the toggle and the console refuses
  any request to start it.
- It is started from the overlay (`Admin` → `Pause until sleep`, behind the
  PIN). It can be ended from the overlay or from Home Assistant with
  `switch.pctrl_paused` (topic `pctrl/cmd/paused`), which requires the token and
  `Remote settings` allowed. Home Assistant can also start it with the same
  command.
- The state is published on `pctrl/state/paused` (`ON` / `OFF`). Because the
  console disconnects when it sleeps, the retained value may still read `ON`
  while the entity is `unavailable`; the pause is already over at that point.

## Shared play time across consoles

The bridge exposes everything Home Assistant needs to coordinate **one daily
budget** between several consoles (for example a CFW console with this
sysmodule and a console managed by the official Nintendo Parental Controls
integration). The coordination lives in Home Assistant, not in the sysmodule.
A typical setup:

1. Sum the usage: `sensor.pctrl_<uid>_used` of every user (keep the last valid
   value while the console sleeps) plus the usage reported by the other
   consoles.
2. Compute `remaining = budget − total used` (`0` outside the shared playtime
   window).
3. Compute the target limit of each user:
   `used of that user + remaining − bonus of that user` (never below `0`).
   A limit of `0` blocks the user, so a shortage of time fails closed.
4. Write the shared window to `time.pctrl_<uid>_start` and
   `time.pctrl_<uid>_bedtime`.
5. Write a limit **only when it matters** (see *Writing limits without flooding
   the screen* below), not every minute.
6. Treat an extra time request as an extension of the shared budget, and do not
   enforce anything from Home Assistant while `switch.pctrl_paused` is `on`.

### Writing limits without flooding the screen

Every limit the bridge receives shows **"<user> settings updated remotely"** on
the console (see `Bridge::applyCommand`). The official Nintendo integration
behaves the same way: each write shows "settings updated remotely" on the
console and in the app. Recomputing every minute is fine; **writing** every
minute is not.

Write a limit only in these cases:

| Case | Which users | When |
|---|---|---|
| No minutes left (`remaining = 0`, or outside the window) | all | immediately |
| A parent changed the budget or granted extra time (last ~3 min) | all | immediately |
| The user is playing (`sensor.pctrl_current_user`) | that user only | when the user starts, then at most every 5 min, and only if the target differs by **2 min or more** |
| The user is not playing | — | never |

For a console managed by the Nintendo integration, use the same rule with the
console as the unit: write when nothing is left or after a manual change;
otherwise only when the target differs by **2 min or more**, either at once if
the limit goes up or at most every 5 min while the console is in use (it synced
or its usage changed in the last ~10 min). Leave an idle console alone; it is
adjusted as soon as it shows activity.

Traps already found in practice:

- **The sync caused by your own write is not activity.** After each write the
  console connects to download it, so its "last sync" changes. If that counts
  as use, every write triggers the next one. Ignore syncs in the ~3 minutes
  after the automation last ran.
- **±1 oscillation.** The sysmodule increments `used` on its own minute tick
  and Home Assistant decrements `remaining` on another; for up to a minute
  `used + remaining` is one higher. Writing every difference makes the limit
  bounce (60 → 61 → 60) with two notifications per minute. Hence the 2-minute
  tolerance for the active user; `remaining = 0` is still written at once.
- **The same ±1 on a Nintendo console.** If its target is "its own usage +
  the shared remaining minutes", the two values arrive at different seconds and
  the target bounces 60 ↔ 61. Writing "the limit went up" at once produced a
  notification each time; use the same tolerance (differences of 1 minute are
  only written when nothing is left or after a manual change).
- **Millisecond spikes of a derived target.** When Nintendo reports a new usage
  (for example 1 → 10 min), a template that adds it to the shared remaining
  minutes can read 69 for a few milliseconds before the shared total catches
  up, and a state trigger writes it (9 extra minutes, plus another notification
  to correct it). Use `for: "00:00:10"` on the state trigger and require the
  target's `last_changed` to be at least 10 s old in the condition.
- **Do not write to users who are not playing.** Their target drops every
  minute while the others play, and each change is a notification.
- **Double triggers.** An automation triggered both by a `time_pattern` and by
  a change of `remaining` runs twice a minute; the conditions above must hold
  for either trigger.
- **`sensor.pctrl_current_user` flips** between `none` and the user every few
  minutes. Do not base writes on "just started" alone.
- **No permissive defaults.** While templates reload, intermediate sensors are
  `unavailable`; defaults such as `| int(60)` read as "full budget" and get
  written. Use `availability:` and require `is_number` before writing.

Check it with a real session: in the recorder, `number.pctrl_<uid>_limit` must
change once when the user starts and then rarely, and the console must not show
repeated notifications.

Points to keep in mind:

- The sysmodule only counts the time spent **inside a running game**. The HOME
  menu is not counted, so the usage can be lower than the time the console was
  on.
- When the console wakes up, Home Assistant can show the previous retained
  `used` value for a few seconds before the new one arrives. Ignore values that
  last less than about 30 seconds.
- Apply the limit to every user of the console; otherwise a child can switch to
  another profile.

## Security model

- The bridge does nothing unless `enabled` is `true` in `bridge.json`.
- A token is only usable when it is 16 to 128 characters from
  `A-Z a-z 0-9 . _ -` and is not a public example. A missing or invalid token
  keeps the bridge read-only: no writable entity is created and every command is
  rejected.
- Writes require **both** `remote_management: true` and a valid token. The token
  is compared in constant time; a wrong token only produces a log line.
- The admin PIN is **never** published and cannot be changed remotely.
- An extra time request is only a message: it grants nothing by itself. The
  parent still needs `remote_management: true`, a valid token and a button
  press, and the request expires after 30 minutes.
- Every remote change shows a notification on the console and is logged:
  `[Bridge] Daily limit of Luis changed remotely: 60 -> 90`.
- The token is stored in clear text in `bridge.json` and embedded in the retained
  discovery payload (it is sent as the command template), so any client that can
  read the broker topics or the SD card can read it. Use a dedicated broker
  account for the console, restrict the other clients, and keep the broker on
  the LAN.
- The discovery payload is written in English on purpose (like the Home Assistant
  UI of the household, which is not tied to the console language). The console
  notifications it triggers are translated.
- No TLS: the credentials and the token travel in clear text on the LAN. The
  512 KB heap of the sysmodule cannot accommodate a TLS stack.

## Limitations
- The console does not maintain the network connection while it is asleep, so the
  entities are `unavailable` (last will) or stale until it wakes up. This is
  expected: the interesting data is produced while a game is running.
- Only IPv4 literals are accepted for `broker_host`.
- One broker connection per console, QoS 0 for the publications and for the
  subscription, clean session. A command is not queued while the console is
  offline or asleep: automations should re-send their target values
  periodically instead of once.
- Only the time spent inside a running game is counted, not the HOME menu.
- A profile removed while the sysmodule was stopped leaves its entities in Home
  Assistant: after a reboot the bridge cannot know the retained discovery
  payload of the previous run. While the bridge is running, the removal is
  detected and the entities are cleaned up as described above. To clear a stale
  device after a reboot, publish an empty retained payload to
  `homeassistant/device/pctrl_switch/config` and restart the sysmodule.
- A broker that stays offline is retried every 5 seconds, but the failure is
  only logged when the connection state changes and then at most every
  5 minutes, to avoid wearing the SD card.
- An extra time request lives in the sysmodule memory only: it is lost on
  reboot, and it expires after 30 minutes. Only one request can be pending at a
  time. The granted bonus minutes are persisted for the current day.
- The request appears in Home Assistant as soon as the bridge publishes it. If
  the broker is unreachable at that moment, the request stays on the console
  until it expires and is published when the bridge reconnects; the parent
  cannot see it while the broker is offline.
- Command messages are published at QoS 0: a grant or a dismiss sent while the
  console is asleep is **not** queued and is lost. Grant the time while the
  console is awake (a game is running, since that is when the request is made),
  or use `script.pctrl_grant_bonus`
  ([`ha/grant-bonus-script.yaml`](../ha/grant-bonus-script.yaml)): it waits
  (2 hours by default) until the bonus button entity is available again, which
  means the bridge is back online, then presses it. The actionable notification
  of `ha/extra-time-request.yaml` uses it.

## Dashboard

[`ha/dashboard.yaml`](../ha/dashboard.yaml) is a ready-to-use Lovelace view: one
card per user with the usage gauge, the limit slider, the playtime window and the
extra-time buttons (`+15`, `+30`, `+60`). It also shows the global extra time
request and a conditional card with the dismiss button while a request is
pending. Replace `<uid>` by the account UID shown in the entity ids
(`1234_5678` in the example).

## Troubleshooting

| Symptom | Check |
|---|---|
| No device in Home Assistant | `enabled` is `true`; the broker address is a dotted IPv4; the broker log shows a connection from the console |
| Entities stay `unavailable` | The console is on the same LAN, the broker port is reachable, the credentials are correct |
| `Command rejected ... invalid token` in `sdmc:/config/parental_control/sysmodule.log` | `token` in `bridge.json` differs from the token used by Home Assistant, or is missing/invalid |
| `Invalid token ... only the read-only state is published` in the log | Use 16 to 128 characters from `A-Z a-z 0-9 . _ -`, not the documented example |
| `Remote management is disabled` in the log | Enable **Admin → Remote settings** on the console |
| `switch.pctrl_paused` turns back `off` right after `on`, or `Pause until sleep` is missing in the overlay | The power-management watcher is not running: look for `[Sleep]` lines in `sysmodule.log` (`Sleep watcher started` is expected) |
| The whole console seems offline to Home Assistant | Expected while the console sleeps |
| The `time` entities are missing | Home Assistant is older than 2026.5 (MQTT `time` platform) |
| `Request extra time` is missing in the overlay | The bridge is not enabled in `bridge.json`, or the parental control is enabled without a configured bridge. A game must be running |
| `Request extra time` shows `Remote settings are blocked` | Admin → `Remote settings` → `Allowed` on the console |
| `Request extra time` shows `Home Assistant is not available` | `enabled` is `false` in `bridge.json`, or the file is invalid |
| The request does not appear in Home Assistant | The console is awake and connected (availability `online`), the request did not expire (30 min), and `remote_management` is allowed. Check `pctrl/state/extra_time_request` in the MQTT integration |
| The request is still `on` after granting or dismissing | The command did not reach the console: check the token, the remote management and the broker log; the request disappears on its own after 30 minutes |
| `Extra time request dismissed` / `Extra play time granted` not shown on the console | The Ultrahand notifications are disabled (see the installation notes) |
