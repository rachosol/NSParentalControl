<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Логотип NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Офлайн-родительский контроль для Nintendo Switch с необязательным MQTT-мостом для Home Assistant и полноэкранным экраном блокировки.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#проверено-с)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#автор-и-лицензия)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <strong>Русский</strong></p>

</div>

NS Parental Control — простая система родительского контроля для Nintendo
Switch, которой для работы не нужны ни интернет, ни смартфон. Этот репозиторий —
активный форк
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) от
@TristanIsrael, построенный на мосте для Home Assistant, предложенном @duducs9 в
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82). Текущая
версия —
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(изменения в [Changelog](../../Changelog.md)). Родительский контроль по-прежнему
работает **офлайн и локально** на консоли; сетевой мост необязателен и по
умолчанию выключен.

Документация (на английском): [руководство пользователя](../manual.md) ·
[интеграция с Home Assistant](../home-assistant.md) ·
[быстрый старт с Home Assistant](../quick-start-home-assistant.md) ·
[MQTT API](../mqtt-api.md) · [уведомления без Home Assistant](../notifications.md) ·
[сопровождение этого форка](../MAINTAINING.md).

---

## Скриншоты

| | |
|--|--|
| ![Главное меню Tesla](../2025102321560900.jpg)<br>**Главное меню Tesla** | ![Главное меню родительского контроля](../2025102321561600.jpg)<br>**Главное меню родительского контроля** |
| ![PIN администратора](../2025102321562400.jpg)<br>**PIN администратора** | ![Меню администратора](../2025102321564400.jpg)<br>**Меню администратора** |
| ![Настройка лимитов](../2025102321565700.jpg)<br>**Настройка лимитов** | |

---

## Основные возможности

Два типа пользователей: **игроки** (чьё игровое время ограничено) и
**администратор** (задаёт правила, защищён PIN-кодом).

### Возможности исходного проекта

- **Игровое время:** игроки видят сыгранное и оставшееся время (с 1.0);
  учитывается только время внутри запущенной игры, а не в меню HOME.
- **Блокировка:** когда время вышло, игра останавливается (с 1.0).
- **Уведомления:** каждые 15 минут и каждую минуту в последние 5 минут (с 1.2);
  история использования (с 1.2).
- **PIN администратора:** защищает настройки - *PIN по умолчанию A A A A*
  (с 1.0).
- **Правила:** включение и выключение родительского контроля и уведомлений,
  индивидуальные дневные лимиты (с 1.3), время отхода ко сну (с 2.1), игровое
  окно с самым ранним временем начала и временем отхода ко сну (с 2.2), игры,
  заблокированные для отдельных пользователей (с 2.4), уровень журнала
  Debug/Information (с 1.2).
- **Языки:** английский, французский и упрощённый китайский (с 2.3).
- **Home Assistant через MQTT** (с 2.5): мониторинг использования, изменение
  лимитов, выдача дополнительного времени на день; запросы дополнительного
  времени с консоли с выдачей 15, 30 или 60 минут и отклонением (с 2.6), ответ
  прямо из уведомления на телефоне (с 2.6.1). Удалённые изменения нужно
  разрешить на консоли (`Remote settings`).

### Добавлено в этом форке

- **Временная пауза (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep`
  останавливает подсчёт и блокировку, пока консоль не уйдёт в сон, не
  выключится или не перезагрузится. Пауза хранится только в RAM (никогда в
  `settings.bin`) и вообще не предлагается, если модуль управления питанием
  (`psc:m`, ID модуля `0xA1`) не удаётся зарегистрировать. Её можно отменить из
  Home Assistant (`switch.pctrl_paused`).
- **Общий бюджет игрового времени для нескольких консолей:** Home Assistant
  считывает использование и записывает лимит и игровое окно каждого
  пользователя каждой консоли (см. *Shared play time across consoles* в
  [docs/home-assistant.md](../home-assistant.md)).
- **Приостановка вместо закрытия (2.6.1-rs2):** когда время вышло, игра
  приостанавливается в меню HOME, поэтому прогресс не теряется;
  приостановленная игра не считается игровым временем.
- **Все языки консоли (2.6.1-rs2):** испанский, немецкий, итальянский,
  португальский, нидерландский, русский, японский, корейский и традиционный
  китайский.
- **Полноэкранный экран блокировки (2.6.1-rs3):** появляется, когда дневной
  лимит исчерпан или игровое окно закончилось, с кнопками `Request extra time`,
  `Sleep mode` (экспериментально) и `Disable parental control` (PIN
  администратора, временная пауза). B, HOME и комбинация overlay его не
  закрывают; отображаемая причина следует правилам, пока экран показан.
  Требуется меню Ultrahand из
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Пользователь не выбран (2.6.1-rs4b):** у homebrew-форвардеров, игры,
  запущенной с зажатой R (меню homebrew), и первых минут после включения нет
  пользователя; применяются правила самого ограниченного пользователя консоли,
  и время засчитывается ему. Альбом (меню homebrew в режиме апплета) считается
  игровым временем и закрывается экраном блокировки, когда время вышло.
- **Дополнительное время только внутри игрового окна (2.6.1-rs3):** вне его
  запрос отклоняется.
- **Записываемое дополнительное время (2.6.1-rs3):**
  `number.pctrl_<uid>_bonus_today` (topic `bonus_set`) задаёт точное значение
  дополнительных минут на сегодня, поэтому время, отозванное на одной консоли,
  убирается и на остальных.

MQTT-мост — стандартный MQTT-клиент: Home Assistant не обязателен. Любой
MQTT-клиент может использовать [MQTT API](../mqtt-api.md), в комплекте есть
автономная [MQTT-панель](../../tools/mqtt-dashboard.html), а уведомления без
Home Assistant описаны в [руководстве по уведомлениям](../notifications.md)
(ntfy/Telegram через ретранслятор Node-RED).

---

## Установка и требования

### Требования

- Switch с CFW **Atmosphère** (см. [Проверено с](#проверено-с)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (обязателен начиная с 2.0; как установить его и включить уведомления, см. его
  документацию). Для экрана блокировки — меню Ultrahand 2.6.4 из
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, приложен к релизу).
- Необязательно: Home Assistant **2026.5** или новее с MQTT-брокером — для
  моста.

### Загрузка

Скачайте пакет из
[**релиза 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b):

| Файл | Содержимое |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` и `INSTALL.txt` |
| `ovlmenu.ovl` | Необязательное меню Ultrahand 2.6.4 с запросом блокировки, для экрана блокировки |
| `SHA256SUMS.txt` | SHA-256 загружаемых файлов |

Проверьте загруженные файлы перед копированием:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Сборки более новых коммитов — это артефакт `nsparentalcontrol`
[workflow Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
Релизы исходного проекта по-прежнему доступны на
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Установка или обновление

1. Установите Ultrahand Overlay.
2. **Распакуйте релиз в корень SD-карты**, а не в `/atmosphere/contents/`: пути
   внутри архива указаны относительно корня (`atmosphere/...`, `switch/...`,
   `config/...`).
3. При желании скопируйте `ovlmenu.ovl` в `/switch/.overlays/` (он заменяет
   оригинальное меню Ultrahand).
4. Перезагрузите консоль.

| Файл | Куда | Описание |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | Ядро системы в виде *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | Файл описания для Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Обязательный файл для запуска sysmodule при загрузке |
| parental_control.ovl | /switch/.overlays | Overlay (требует Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Необязательный шаблон моста для Home Assistant, выключен. Копируйте в `bridge.json`, только если нужен мост |
| ovlmenu.ovl (необязательно, приложен к [релизу](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), собран из [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Меню Ultrahand 2.6.4 с запросом блокировки, для полноэкранного экрана блокировки. Заменяет оригинальное меню |

> [!IMPORTANT]
> - Устанавливайте **sysmodule и overlay из одного пакета**: их IPC-команды
>   должны совпадать.
> - Никогда не перезаписывайте `/config/parental_control/settings.bin` и
>   `sessions.bin` (PIN, лимиты и история использования).
> - **Не** используйте "Update Ultrahand" после установки `ovlmenu.ovl`: он
>   снова установит оригинальное меню, и экран блокировки перестанет
>   показываться (всё остальное продолжит работать).
> - Overlay, собранные с другой libultrahand (sys-clk, sys-patch...), не
>   реагируют на запрос блокировки, пока они открыты: скройте их в Ultrahand.

---

## Интеграция с Home Assistant

Мост взят из
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) от
@duducs9 и расширен в этом форке. Полный справочник:
[docs/home-assistant.md](../home-assistant.md) (сущности, безопасность,
ограничения), пошаговое руководство:
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md), сырые
topics: [docs/mqtt-api.md](../mqtt-api.md).

Консоль всегда выступает MQTT-**клиентом** (одно исходящее TCP-соединение, на
консоли не открывается ни один порт). Сущности создаются через **MQTT
discovery**, без YAML.

### Файл конфигурации

Скопируйте `config/parental_control/bridge.json.example` в
`/config/parental_control/bridge.json` на SD-карте и заполните свои значения
(файл перечитывается автоматически):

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

- `broker_host` должен быть IPv4-адресом в точечной записи; TLS не
  поддерживается.
- `token`: от 16 до 128 символов из `A-Z a-z 0-9 . _ -`; значение из примера
  отклоняется. Без действительного токена мост работает только на чтение. Токен
  хранится в открытом виде и встраивается в retained discovery payload:
  используйте отдельную учётную запись брокера и держите брокер в LAN.
- Для удалённой записи нужны и токен, и разрешение на консоли: overlay →
  `Admin` (PIN) → `Remote settings` → `Allowed`. PIN администратора никогда не
  публикуется и не может быть изменён удалённо.

### Сущности

`<uid>` — UID учётной записи, в котором `:` заменено на `_`.

| Сущность | Тип | Описание |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Сыграно минут сегодня |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Осталось минут сегодня (лимит + бонус − сыграно) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Дополнительные минуты, выданные сегодня |
| `number.pctrl_<uid>_limit` | number | Дневной лимит, 0–1440 мин, шаг 5 |
| `time.pctrl_<uid>_bedtime` | time | Время отхода ко сну (`00:00:00` = не задано) |
| `time.pctrl_<uid>_start` | time | Самое раннее время игры (`00:00:00` = не задано) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Этот форк: задаёт дополнительные минуты на сегодня (можно уменьшить, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Выдаёт 15, 30 или 60 дополнительных минут на сегодня |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Ребёнок ждёт дополнительного игрового времени (подробности в атрибутах) |
| `button.pctrl_extra_time_dismiss` | button | Отклоняет ожидающий запрос дополнительного времени |
| `switch.pctrl_enabled` | switch | Родительский контроль включён |
| `switch.pctrl_paused` | switch | Этот форк: временная пауза до сна (создаётся только при действительном токене) |
| `sensor.pctrl_current_user` | sensor | Пользователь, который сейчас играет (`none` в простое) |
| `sensor.pctrl_running_game` | sensor | Запущенное приложение (`none` в простое) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Удалённые изменения разрешены |
| `sensor.pctrl_version` | sensor | Версия sysmodule |

Для двух сущностей `time` требуется Home Assistant 2026.5 или новее.

### Команды

С `base_topic` по умолчанию; каждый payload содержит токен. Команды **не**
должны быть retained (retained-команды игнорируются).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 или 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, этот форк) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 запускает, 0 завершает временную паузу, этот форк) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Все сообщения идут с QoS 0 и clean session, поэтому команда, отправленная во
время сна консоли, теряется: Home Assistant должен периодически повторно
отправлять целевые значения или использовать `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)), который ждёт,
пока консоль выйдет в сеть. Готовые файлы для Home Assistant лежат в
[`ha/`](../../ha/).

### Запись лимитов без засорения экрана

Каждый лимит, полученный консолью, показывает **"<user> settings updated
remotely"** (официальная интеграция Nintendo делает то же самое на своих
консолях). Пересчитывайте хоть каждую минуту, но **записывайте** лимит только
тогда, когда это важно:

| Случай | Пользователи | Когда |
|--|--|--|
| Минут не осталось или вне окна | все | сразу |
| Родитель изменил бюджет или выдал дополнительное время | все | сразу |
| Пользователь играет (`sensor.pctrl_current_user`) | этот пользователь | при старте, затем не чаще раза в 5 мин и только при расхождении от 2 мин |
| Пользователь не играет | — | никогда |

Ловушки, найденные на практике: синхронизация консоли сразу после вашей
собственной записи — это не активность; `used` и `remaining` обновляются в
разные секунды, поэтому цель скачет на ±1 (60 → 61 → 60), если не допускать
2 мин погрешности; `time_pattern` плюс триггер по состоянию срабатывают дважды в
минуту; `sensor.pctrl_current_user` каждые несколько минут переключается в
`none`. Подробности в *Writing limits without flooding the screen* в
[docs/home-assistant.md](../home-assistant.md).

Для консоли под управлением официальной интеграции Nintendo действует то же
правило с **допуском в 1 минуту**: её собственное время и общий итог обновляются
в разные секунды. Кроме того, если цель вычисляется из двух датчиков, она может
на несколько миллисекунд скакнуть (60 → 69 → 60), пока один из них не обновится;
перед записью требуйте, чтобы значение было **стабильным около 10 с**.

---

## Проверено с

**Нужна CFW (Atmosphère).**

| Прошивка | Atmosphere | Состояние |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Работает |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Работает (проверено с этим форком, 2.6.1-rs4b, с меню Ultrahand 2.6.4 из [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): экран блокировки, PIN администратора, режим сна, дополнительное время и мост Home Assistant) |
| 21.2.0 | 1.10.2 | ✅ Работает |
| 21.2.0 | 1.12.1 | ✅ Работает |
| 23.0.1 | 1.12.1 | ✅ Работает |

С этим форком проверялась только 21.1.0; остальные строки взяты из таблицы
исходного проекта (см. [Changelog](../../Changelog.md)).

Собрано с:
- libnx 4.12.0-1
- libultrahand из форка [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (ветка `rachosol/parental-lock`, Ultrahand 2.6.4 плюс запрос блокировки)

---

## Архитектура и технологии

- **Язык:** C++20 на libnx, сборка с помощью devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`): резидентный
  бэкенд, который отслеживает использование игр, применяет игровые правила и
  хранит настройки и историю в `/config/parental_control/` (`settings.bin`,
  `sessions.bin`, см.
  [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`): overlay Tesla/Ultrahand для информации и настройки,
  собранный с libultrahand (подмодуль [`libultrahand/`](../../libultrahand/)).
  Он никогда не читает базу данных: он общается с sysmodule через IPC-сервис
  `pctrl`.
- **MQTT-мост** (`sysmodule/source/bridge/`): необязателен, работает в
  собственном потоке sysmodule, по умолчанию выключен.
- **Наблюдатель сна** (`sysmodule/source/sleep_watcher.cpp`): поток управления
  питанием, который завершает временную паузу.
- **Экран блокировки:** sysmodule создаёт
  `sdmc:/config/parental_control/lock.request`; пропатченное меню Ultrahand
  открывает `parental_control.ovl --lock`.

Список IPC-команд продублирован в `sysmodule/source/ipc/Command.hpp` и
`overlay/src/Command.hpp`; оба enum должны оставаться идентичными. Этот форк
добавляет в конец:

| Значение | Команда | Аргумент / ответ |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 запускает паузу, 0 завершает её. Ошибка, если пауза недоступна |
| 39 | `GetTemporaryPauseStatus` | Ответ `u32`: бит 0 = на паузе, бит 1 = пауза доступна |
| 40 | `GetParentalLockState` | Ответ `u32`: бит 0 = экран блокировки активен, бит 1 = вне игрового окна |
| 41 | `RequestSleep` | Переводит консоль в режим сна, как короткое нажатие POWER. Ошибка, если это невозможно |

---

## Сборка из исходников

Требования: Linux с тулчейном devkitPro **devkitA64** и **libnx**, Python 3 для
упаковки. Для модульных тестов на хосте нужен только компилятор C++20.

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

> **Примечание о сети:** `devkitpro.org` защищён Cloudflare и блокирует
> исходящие IP дата-центров / облаков (HTTP 403). Запускайте скрипт установки с
> обычного подключения (домашнего / офисного). Ручные шаги:
> [вики devkitPro pacman](https://devkitpro.org/wiki/devkitPro_pacman).

Пакет никогда не содержит рабочий `bridge.json`, поэтому обновление не может
перезаписать существующую конфигурацию Home Assistant.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml)
запускается при каждом push, на pull request и по запросу в контейнере
`devkitpro/devkita64`: тесты, sysmodule, overlay и пакет, загружаемые как
артефакт `nsparentalcontrol`. Процесс выпуска релизов и правила документации:
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## Автор и лицензия

Форк сопровождает **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Исходный проект: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
от @TristanIsrael ([планируемые функции](https://github.com/users/TristanIsrael/projects/6/views/1)).

Благодарности:
- @TristanIsrael за оригинальный [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl).
- @duducs9 за MQTT-мост для Home Assistant ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)), на котором основан этот форк.
- @SciresM за Atmosphère.
- @WerWolv за [библиотеку Tesla](https://github.com/WerWolv/libtesla).
- @ppkantorski за [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde за IPC-сервер (из TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) за исправления ошибок и улучшения.
- **Brad Conte** за реализации AES и SHA256 ([GitHub](https://github.com/B-Con/crypto-algorithms)) - без лицензии.

Подключённые библиотеки или повторно использованный код: Tesla, libNX,
libultrahand, AES и SHA256 от Brad Conte. Справка: https://github.com/switchbrew/switch-examples/tree/master

Исходный код и бинарные файлы распространяются по [лицензии GPL v3](../../LICENSE)
([текст](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Вы можете:
- свободно его использовать,
- изменять его.

Вы обязаны:
- делиться своими изменениями, делая commit в этот репозиторий или в свой форк.
- указывать исходный проект в своих форках.

Запрещено:
- закрывать исходный код,
- продавать продукт,
- повторно использовать исходный код в коммерческом продукте.
