<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="NS Parental Control 标志" width="96">

# NS Parental Control (rachosol fork)

**Nintendo Switch 离线家长控制，可选 Home Assistant MQTT 桥接和全屏锁定画面。**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#测试环境)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#作者与许可证)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <strong>简体中文</strong> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control 是一个简单的 Nintendo Switch 家长控制系统，运行时无需联网，
也不需要智能手机。本仓库是 @TristanIsrael 的
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl)
的活跃 fork，基于 @duducs9 在
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) 中提出的
Home Assistant 桥接构建。当前版本为
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
（变更见 [Changelog](../../Changelog.md)）。家长控制仍然在主机上**离线、本地**
运行；网络桥接是可选的，默认关闭。

文档（英文）：[用户手册](../manual.md) ·
[Home Assistant 集成](../home-assistant.md) ·
[Home Assistant 快速入门](../quick-start-home-assistant.md) ·
[MQTT API](../mqtt-api.md) · [不使用 Home Assistant 的通知](../notifications.md) ·
[维护本 fork](../MAINTAINING.md)。

---

## 截图

| | |
|--|--|
| ![Tesla 主菜单](../2025102321560900.jpg)<br>**Tesla 主菜单** | ![家长控制主菜单](../2025102321561600.jpg)<br>**家长控制主菜单** |
| ![管理员 PIN](../2025102321562400.jpg)<br>**管理员 PIN** | ![管理菜单](../2025102321564400.jpg)<br>**管理菜单** |
| ![限制设置](../2025102321565700.jpg)<br>**限制设置** | |

---

## 主要功能

两类用户：**玩家**（游戏时间受限）和**管理员**（制定规则，受 PIN 保护）。

### 上游功能

- **游戏时间：** 玩家可查看已玩时间和剩余时间（自 1.0 起）；只计算在运行中的
  游戏内花费的时间，不计 HOME 菜单。
- **封锁：** 时间用完后，游戏会被停止（自 1.0 起）。
- **通知：** 每 15 分钟一次，最后 5 分钟内每分钟一次（自 1.2 起）；使用记录
  （自 1.2 起）。
- **管理员 PIN：** 保护设置 - *默认 PIN 为 A A A A*（自 1.0 起）。
- **规则：** 启用或停用家长控制和通知，每个用户的每日限制（自 1.3 起），就寝
  时间（自 2.1 起），包含最早游戏时间和就寝时间的游戏时段（自 2.2 起），按用户
  屏蔽的游戏（自 2.4 起），日志级别 Debug/Information（自 1.2 起）。
- **语言：** 英语、法语和简体中文（自 2.3 起）。
- **通过 MQTT 接入 Home Assistant**（自 2.5 起）：监控使用情况、修改限制、
  授予当天的额外时间；主机发起的额外时间请求，可授予 15、30 或 60 分钟或忽略
  （自 2.6 起），可在手机通知中直接处理（自 2.6.1 起）。远程修改需在主机上开启
  （`Remote settings`）。

### 本 fork 新增

- **临时暂停（2.6.1-rs1）：** `Admin`（PIN）→ `Pause until sleep` 会停止计时
  和封锁，直到主机进入睡眠、关机或重启。它只存在于 RAM 中（从不写入
  `settings.bin`），如果无法注册电源管理模块（`psc:m`，模块 ID `0xA1`），
  则根本不会提供此选项。可在 Home Assistant 中撤销（`switch.pctrl_paused`）。
- **多台主机共享游戏时间额度：** Home Assistant 读取每台主机上每个用户的使用
  情况，并写入其限制和游戏时段（见
  [docs/home-assistant.md](../home-assistant.md) 中的
  *Shared play time across consoles*）。
- **挂起而非关闭（2.6.1-rs2）：** 时间用完后，游戏会在 HOME 菜单中挂起，不会
  丢失进度；挂起的游戏不计入游戏时间。
- **支持主机的全部语言（2.6.1-rs2）：** 西班牙语、德语、意大利语、葡萄牙语、
  荷兰语、俄语、日语、韩语和繁体中文。
- **全屏锁定画面（2.6.1-rs3）：** 在每日限制用完或游戏时段结束时显示，提供
  `Request extra time`、`Sleep mode`（实验性）和 `Disable parental control`
  （管理员 PIN，临时暂停）。B、HOME 和 overlay 组合键都无法关闭它；显示期间，
  所示原因会随规则实时更新。需要
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  的 Ultrahand 菜单。
- **未选择用户（2.6.1-rs4b）：** homebrew forwarder、按住 R 启动的游戏
  （homebrew 菜单）以及开机后的最初几分钟都没有用户；此时适用主机上限制最严格
  的用户的规则，时间也计入该用户。相册（applet 模式下的 homebrew 菜单）计入
  游戏时间，时间用完后会被锁定画面遮住。
- **额外时间仅限游戏时段内（2.6.1-rs3）：** 在时段外，请求会被拒绝。
- **可写的额外时间（2.6.1-rs3）：** `number.pctrl_<uid>_bonus_today`
  （topic `bonus_set`）将今天的额外分钟数设为精确值，因此在一台主机上收回的
  额外时间也会从其他主机上移除。

MQTT 桥接是标准的 MQTT 客户端：并不需要 Home Assistant。任何 MQTT 客户端都可
使用 [MQTT API](../mqtt-api.md)，仓库提供了独立的
[MQTT 仪表板](../../tools/mqtt-dashboard.html)，不使用 Home Assistant 的通知
方案见[通知指南](../notifications.md)（通过 Node-RED 中继发送到 ntfy/Telegram）。

---

## 安装与要求

### 要求

- 运行 **Atmosphère** CFW 的 Switch（见[测试环境](#测试环境)）。
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  （自 2.0 起必需；安装方法及开启通知请参阅其文档）。锁定画面需要
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  的 Ultrahand 2.6.4 菜单（`ovlmenu.ovl`，附在 release 中）。
- 可选：Home Assistant **2026.5** 或更高版本，并配有 MQTT broker，用于桥接。

### 下载

从
[**2.6.1-rs4b release**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)
获取安装包：

| 文件 | 内容 |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule、overlay、`bridge.json.example` 和 `INSTALL.txt` |
| `ovlmenu.ovl` | 可选的 Ultrahand 2.6.4 菜单，带锁定请求，用于锁定画面 |
| `SHA256SUMS.txt` | 下载文件的 SHA-256 |

复制前先校验下载文件：

    sha256sum -c SHA256SUMS.txt --ignore-missing

较新提交的构建是
[Build workflow](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)
的 `nsparentalcontrol` 构件。上游 release 仍可在
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest) 获取。

### 安装或更新

1. 安装 Ultrahand Overlay。
2. **将 release 解压到 SD 卡根目录**，而不是 `/atmosphere/contents/` 内：
   其中的条目是相对于根目录的（`atmosphere/...`、`switch/...`、`config/...`）。
3. 可选：将 `ovlmenu.ovl` 复制到 `/switch/.overlays/`（它会替换原版 Ultrahand
   菜单）。
4. 重启主机。

| 文件 | 目标位置 | 说明 |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | 以 *sysmodule* 形式运行的系统核心 |
| toolbox.json | /atmosphere/contents/4200000000003103 | 供 Atmosphère 使用的描述文件 |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | 使 sysmodule 开机自启的必需文件 |
| parental_control.ovl | /switch/.overlays | overlay（需要 Ultrahand Overlay） |
| bridge.json.example | /config/parental_control | 可选的 Home Assistant 桥接模板，默认关闭。仅在使用桥接时复制为 `bridge.json` |
| ovlmenu.ovl（可选，附在 [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b) 中，由 [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) 构建） | /switch/.overlays | 带锁定请求的 Ultrahand 2.6.4 菜单，用于全屏锁定画面。替换原版菜单 |

> [!IMPORTANT]
> - **sysmodule 和 overlay 必须来自同一个安装包**：它们的 IPC 命令必须一致。
> - 切勿覆盖 `/config/parental_control/settings.bin` 或 `sessions.bin`
>   （PIN、限制和使用记录）。
> - 安装 `ovlmenu.ovl` 后**不要**使用 "Update Ultrahand"：它会重新安装原版
>   菜单，锁定画面将不再显示（其他功能照常工作）。
> - 使用其他 libultrahand 构建的 overlay（sys-clk、sys-patch...）在打开时
>   不会响应锁定请求：请在 Ultrahand 中隐藏它们。

---

## Home Assistant 集成

桥接来自 @duducs9 的
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)，并在本
fork 中得到扩展。完整参考：
[docs/home-assistant.md](../home-assistant.md)（实体、安全、限制），分步指南：
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md)，原始
topic：[docs/mqtt-api.md](../mqtt-api.md)。

主机始终是 MQTT **客户端**（一条出站 TCP 连接，主机上不开放任何端口）。实体
通过 **MQTT discovery** 创建，无需 YAML。

### 配置文件

将 `config/parental_control/bridge.json.example` 复制到 SD 卡上的
`/config/parental_control/bridge.json`，并填入你的值（文件会自动重新加载）：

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

- `broker_host` 必须是点分十进制 IPv4 地址；不支持 TLS。
- `token`：16 到 128 个字符，取自 `A-Z a-z 0-9 . _ -`；示例值会被拒绝。没有
  有效 token 时，桥接为只读。token 以明文存储，并嵌入保留（retained）的
  discovery payload 中：请使用专用的 broker 账号，并让 broker 留在局域网内。
- 远程写入同时需要 token 和主机端授权：overlay → `Admin`（PIN）→
  `Remote settings` → `Allowed`。管理员 PIN 从不发布，也无法远程修改。

### 实体

`<uid>` 是账号 UID，其中 `:` 替换为 `_`。

| 实体 | 类型 | 说明 |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | 今天已玩分钟数 |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | 今天剩余分钟数（限制 + 奖励 − 已用） |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | 今天授予的额外分钟数 |
| `number.pctrl_<uid>_limit` | number | 每日限制，0–1440 分钟，步长 5 |
| `time.pctrl_<uid>_bedtime` | time | 就寝时间（`00:00:00` = 未设置） |
| `time.pctrl_<uid>_start` | time | 最早游戏时间（`00:00:00` = 未设置） |
| `number.pctrl_<uid>_bonus_today` | number (min) | 本 fork：设置今天的额外分钟数（可调低，0–1440） |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | 为今天授予 15、30 或 60 分钟额外时间 |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | 有孩子在等待更多游戏时间（详情见属性） |
| `button.pctrl_extra_time_dismiss` | button | 忽略待处理的额外时间请求 |
| `switch.pctrl_enabled` | switch | 家长控制已启用 |
| `switch.pctrl_paused` | switch | 本 fork：临时暂停直到睡眠（仅在 token 有效时创建） |
| `sensor.pctrl_current_user` | sensor | 当前正在玩的用户（空闲时为 `none`） |
| `sensor.pctrl_running_game` | sensor | 正在运行的应用（空闲时为 `none`） |
| `binary_sensor.pctrl_remote_management` | binary sensor | 允许远程修改 |
| `sensor.pctrl_version` | sensor | Sysmodule 版本 |

两个 `time` 实体需要 Home Assistant 2026.5 或更高版本。

### 命令

使用默认的 `base_topic`；每个 payload 都携带 token。命令**不得**以 retained
方式发布（retained 命令会被忽略）。

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}`（15、30 或 60） |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}`（0–1440，本 fork） |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}`（1 开始、0 结束临时暂停，本 fork） |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

所有消息均为 QoS 0 且使用 clean session，因此主机睡眠时发送的命令会丢失：
Home Assistant 应定期重新发送目标值，或使用 `script.pctrl_grant_bonus`
（[`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)），它会等待
主机上线。现成的 Home Assistant 文件位于 [`ha/`](../../ha/)。

### 写入限制而不刷屏

主机每收到一次限制，都会显示 **"<user> settings updated remotely"**（官方
Nintendo 集成在其主机上也是如此）。你可以每分钟重新计算，但只在必要时才
**写入**限制：

| 情况 | 用户 | 时机 |
|--|--|--|
| 没有剩余分钟，或在时段之外 | 全部 | 立即 |
| 家长修改了额度或授予了额外时间 | 全部 | 立即 |
| 用户正在玩（`sensor.pctrl_current_user`） | 该用户 | 开始时，之后最多每 5 分钟一次，且仅当相差 2 分钟或以上 |
| 用户没有在玩 | — | 从不 |

实践中发现的陷阱：你写入后主机立即进行的同步不算活动；`used` 和 `remaining`
在不同的秒数更新，因此除非允许 2 分钟容差，目标值会来回跳动 ±1（60 → 61 → 60）；
`time_pattern` 加状态触发器会每分钟运行两次；`sensor.pctrl_current_user` 每隔
几分钟会变成 `none`。详情见 [docs/home-assistant.md](../home-assistant.md) 中的
*Writing limits without flooding the screen*。

对于由官方 Nintendo 集成管理的主机，规则相同，但容差为 **1 分钟**：它自身的使用时间和共享总时间在不同的秒更新。另外，当目标值由两个传感器计算得出时，在其中一个更新完成前，它可能会跳变几毫秒（60 → 69 → 60）；写入前应要求它 **稳定约 10 秒**。

---

## 测试环境

**需要 CFW（Atmosphère）。**

| 固件 | Atmosphere | 状态 |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ 可用 |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ 可用（已用本 fork 2.6.1-rs4b 验证，配合 [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) 的 Ultrahand 2.6.4 菜单：锁定画面、管理员 PIN、睡眠模式、额外时间以及 Home Assistant 桥接） |
| 21.2.0 | 1.10.2 | ✅ 可用 |
| 21.2.0 | 1.12.1 | ✅ 可用 |
| 23.0.1 | 1.12.1 | ✅ 可用 |

本 fork 只测试了 21.1.0；其他行来自上游表格（见 [Changelog](../../Changelog.md)）。

链接的库：
- libnx 4.12.0-1
- 来自 fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) 的 libultrahand（分支 `rachosol/parental-lock`，Ultrahand 2.6.4 加锁定请求）

---

## 架构与技术栈

- **语言：** 基于 libnx 的 C++20，使用 devkitPro devkitA64 构建。
- **Sysmodule**（`sysmodule/`，title ID `4200000000003103`）：常驻后端，监控
  游戏使用情况、执行游戏规则，并将设置和记录保存在 `/config/parental_control/`
  中（`settings.bin`、`sessions.bin`，见
  [docs/database-binary-format.md](../database-binary-format.md)）。
- **Overlay**（`overlay/`）：用于信息查看和设置的 Tesla/Ultrahand overlay，
  链接 libultrahand（[`libultrahand/`](../../libultrahand/) 子模块）。它从不读取
  数据库，而是通过 `pctrl` IPC 服务与 sysmodule 通信。
- **MQTT 桥接**（`sysmodule/source/bridge/`）：可选，在 sysmodule 自己的线程
  中运行，默认关闭。
- **睡眠监视器**（`sysmodule/source/sleep_watcher.cpp`）：结束临时暂停的电源
  管理线程。
- **锁定画面：** sysmodule 创建 `sdmc:/config/parental_control/lock.request`；
  打过补丁的 Ultrahand 菜单会打开 `parental_control.ovl --lock`。

IPC 命令列表在 `sysmodule/source/ipc/Command.hpp` 和 `overlay/src/Command.hpp`
中各有一份；两个枚举必须保持一致。本 fork 追加了：

| 值 | 命令 | 参数 / 返回 |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`：1 开始暂停，0 结束暂停。暂停不可用时失败 |
| 39 | `GetTemporaryPauseStatus` | 返回 `u32`：bit 0 = 已暂停，bit 1 = 暂停可用 |
| 40 | `GetParentalLockState` | 返回 `u32`：bit 0 = 锁定画面激活，bit 1 = 在游戏时段之外 |
| 41 | `RequestSleep` | 让主机进入睡眠模式，相当于短按 POWER。无法执行时失败 |

---

## 从源码构建

要求：装有 devkitPro **devkitA64** 工具链和 **libnx** 的 Linux，以及用于打包的
Python 3。主机端单元测试只需要 C++20 编译器。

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

> **网络提示：** `devkitpro.org` 受 Cloudflare 保护，会屏蔽数据中心 / 云服务
> 的出口 IP（HTTP 403）。请在普通（家庭 / 办公室）网络中运行安装脚本。手动步骤：
> [devkitPro pacman wiki](https://devkitpro.org/wiki/devkitPro_pacman)。

安装包从不包含实际使用的 `bridge.json`，因此升级不会覆盖现有的 Home Assistant
配置。

**CI：** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) 在
每次 push、pull request 时以及按需在 `devkitpro/devkita64` 容器中运行：测试、
sysmodule、overlay 和打包，并以 `nsparentalcontrol` 构件上传。发布流程和文档
规则：[docs/MAINTAINING.md](../MAINTAINING.md)。

---

## 作者与许可证

本 fork 由 **Ramiro Choperena** 维护 — [github.com/rachosol](https://github.com/rachosol)

原始项目：@TristanIsrael 的 [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
（[即将推出的功能](https://github.com/users/TristanIsrael/projects/6/views/1)）。

致谢：
- @TristanIsrael，原始 [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) 的作者。
- @duducs9，本 fork 所基于的 Home Assistant MQTT 桥接（[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)）。
- @SciresM，Atmosphère。
- @WerWolv，[Tesla 库](https://github.com/WerWolv/libtesla)。
- @ppkantorski，[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)。
- @tallbl0nde，IPC 服务器（来自 TriPlayer）。
- @[M3c4tr0x](https://github.com/M3c4tr0x)，错误修复和改进。
- **Brad Conte**，AES 和 SHA256 实现（[GitHub](https://github.com/B-Con/crypto-algorithms)）- 无许可证。

链接的库或复用的代码：Tesla、libNX、libultrahand，以及 Brad Conte 的 AES 和
SHA256。参考：https://github.com/switchbrew/switch-examples/tree/master

源代码和二进制文件采用 [GPL v3 许可证](../../LICENSE)
（[全文](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)）。

你可以：
- 自由使用，
- 修改它。

你必须：
- 通过向本仓库或你自己的 fork 提交来分享你的修改。
- 在你的 fork 中注明原始项目。

你不得：
- 闭源，
- 出售本产品，
- 在商业产品中复用源代码。
