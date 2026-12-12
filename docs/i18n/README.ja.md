<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="NS Parental Control のロゴ" width="96">

# NS Parental Control (rachosol fork)

**Nintendo Switch 向けのオフライン・ペアレンタルコントロール。Home Assistant 用のオプションの MQTT ブリッジと全画面ロック画面付き。**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#動作確認環境)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#作者とライセンス)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <strong>日本語</strong> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control は、インターネット接続もスマートフォンも不要で動作する、
Nintendo Switch 向けのシンプルなペアレンタルコントロールです。このリポジトリは
@TristanIsrael による
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl)
のアクティブな fork で、@duducs9 が
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) で提案した
Home Assistant ブリッジをベースにしています。現在のバージョンは
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
です（変更点は [Changelog](../../Changelog.md) を参照）。ペアレンタルコントロール
は引き続き本体上で**オフラインかつローカル**に動作します。ネットワークブリッジは
オプションで、既定では無効です。

ドキュメント（英語）：[ユーザーマニュアル](../manual.md) ·
[Home Assistant 連携](../home-assistant.md) ·
[Home Assistant クイックスタート](../quick-start-home-assistant.md) ·
[MQTT API](../mqtt-api.md) · [Home Assistant を使わない通知](../notifications.md) ·
[この fork のメンテナンス](../MAINTAINING.md)。

---

## スクリーンショット

| | |
|--|--|
| ![Tesla のメインメニュー](../2025102321560900.jpg)<br>**Tesla のメインメニュー** | ![ペアレンタルコントロールのメインメニュー](../2025102321561600.jpg)<br>**ペアレンタルコントロールのメインメニュー** |
| ![管理者 PIN](../2025102321562400.jpg)<br>**管理者 PIN** | ![管理メニュー](../2025102321564400.jpg)<br>**管理メニュー** |
| ![制限の設定](../2025102321565700.jpg)<br>**制限の設定** | |

---

## 主な機能

ユーザーは 2 種類です：**プレイヤー**（プレイ時間が制限される）と
**管理者**（ルールを決める。PIN で保護）。

### オリジナル版の機能

- **プレイ時間：** プレイヤーはプレイ済み時間と残り時間を確認できます（1.0 以降）。
  カウントされるのは実行中のゲーム内で過ごした時間だけで、HOME メニューは含まれ
  ません。
- **ブロック：** 時間切れになるとゲームが停止されます（1.0 以降）。
- **通知：** 15 分ごと、および最後の 5 分間は 1 分ごと（1.2 以降）。利用履歴
  （1.2 以降）。
- **管理者 PIN：** 設定を保護します - *既定の PIN は A A A A*（1.0 以降）。
- **ルール：** ペアレンタルコントロールと通知の有効化／無効化、ユーザーごとの
  1 日の上限（1.3 以降）、就寝時刻（2.1 以降）、開始可能時刻と就寝時刻による
  プレイ時間帯（2.2 以降）、ユーザーごとのゲームのブロック（2.4 以降）、
  ログレベル Debug/Information（1.2 以降）。
- **言語：** 英語、フランス語、簡体字中国語（2.3 以降）。
- **MQTT 経由の Home Assistant 連携**（2.5 以降）：利用状況の監視、上限の変更、
  その日の延長時間の付与。本体からの延長時間リクエストに 15・30・60 分の付与
  または却下で応答（2.6 以降）、スマートフォンの通知から操作可能（2.6.1 以降）。
  リモートでの変更は本体側で許可が必要です（`Remote settings`）。

### この fork で追加された機能

- **一時停止（2.6.1-rs1）：** `Admin`（PIN）→ `Pause until sleep` で、本体が
  スリープ、電源オフ、再起動するまでカウントとブロックを停止します。RAM 上にのみ
  保持され（`settings.bin` には保存されない）、電源管理モジュール（`psc:m`、
  モジュール ID `0xA1`）を登録できない場合はそもそも表示されません。
  Home Assistant から解除できます（`switch.pctrl_paused`）。
- **複数の本体でプレイ時間を共有：** Home Assistant が各本体の各ユーザーの
  利用状況を読み取り、上限とプレイ時間帯を書き込みます
  （[docs/home-assistant.md](../home-assistant.md) の
  *Shared play time across consoles* を参照）。
- **終了ではなく中断（2.6.1-rs2）：** 時間切れになるとゲームは HOME メニューで
  中断されるため、進行状況は失われません。中断中のゲームはプレイ時間に
  カウントされません。
- **本体のすべての言語に対応（2.6.1-rs2）：** スペイン語、ドイツ語、イタリア語、
  ポルトガル語、オランダ語、ロシア語、日本語、韓国語、繁体字中国語。
- **全画面ロック画面（2.6.1-rs3）：** 1 日の上限に達したときやプレイ時間帯が
  終わったときに表示され、`Request extra time`、`Sleep mode`（実験的）、
  `Disable parental control`（管理者 PIN、一時停止）を備えます。B、HOME、
  overlay のボタンの組み合わせでは閉じられません。表示中も、示される理由は
  ルールに追従します。
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  の Ultrahand メニューが必要です。
- **ユーザー未選択（2.6.1-rs4b）：** homebrew の forwarder、R を押しながら
  起動したゲーム（homebrew メニュー）、起動直後の数分間にはユーザーがいません。
  この場合、本体で最も制限の厳しいユーザーのルールが適用され、時間もその
  ユーザーにカウントされます。アルバム（applet モードの homebrew メニュー）は
  プレイ時間にカウントされ、時間切れになるとロック画面で覆われます。
- **延長時間はプレイ時間帯の中だけ（2.6.1-rs3）：** 時間帯の外ではリクエストが
  拒否されます。
- **書き込み可能な延長時間（2.6.1-rs3）：** `number.pctrl_<uid>_bonus_today`
  （topic `bonus_set`）で今日の延長分数を正確な値に設定できるため、ある本体で
  取り消した延長時間は他の本体からも取り除かれます。

MQTT ブリッジは標準的な MQTT クライアントなので、Home Assistant は必須では
ありません。どの MQTT クライアントからでも [MQTT API](../mqtt-api.md) を
利用でき、単体で動く [MQTT ダッシュボード](../../tools/mqtt-dashboard.html) も
同梱しています。Home Assistant を使わない通知については
[通知ガイド](../notifications.md)（Node-RED リレー経由の ntfy/Telegram）を
参照してください。

---

## インストールと要件

### 要件

- **Atmosphère** CFW が動作する Switch（[動作確認環境](#動作確認環境)を参照）。
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  （2.0 以降は必須。インストール方法と通知の有効化はそのドキュメントを参照）。
  ロック画面には
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  の Ultrahand 2.6.4 メニュー（`ovlmenu.ovl`、release に添付）が必要です。
- オプション：ブリッジを使う場合は、MQTT ブローカーと Home Assistant
  **2026.5** 以降。

### ダウンロード

[**2.6.1-rs4b release**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)
からパッケージを入手します：

| ファイル | 内容 |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule、overlay、`bridge.json.example`、`INSTALL.txt` |
| `ovlmenu.ovl` | ロック画面用の、ロック要求に対応したオプションの Ultrahand 2.6.4 メニュー |
| `SHA256SUMS.txt` | ダウンロードファイルの SHA-256 |

コピーする前にダウンロードを検証してください：

    sha256sum -c SHA256SUMS.txt --ignore-missing

より新しいコミットのビルドは
[Build ワークフロー](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)
の `nsparentalcontrol` アーティファクトです。オリジナル版の release は引き続き
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest)
で入手できます。

### インストールまたは更新

1. Ultrahand Overlay をインストールします。
2. **release を SD カードのルートに展開します**。`/atmosphere/contents/` の中では
   ありません。エントリはルートからの相対パスです
   （`atmosphere/...`、`switch/...`、`config/...`）。
3. 必要に応じて `ovlmenu.ovl` を `/switch/.overlays/` にコピーします（元の
   Ultrahand メニューを置き換えます）。
4. 本体を再起動します。

| ファイル | 配置先 | 説明 |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | *sysmodule* として動作するシステムの中核 |
| toolbox.json | /atmosphere/contents/4200000000003103 | Atmosphère 用の説明ファイル |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | sysmodule を起動時に開始させるための必須ファイル |
| parental_control.ovl | /switch/.overlays | overlay（Ultrahand Overlay が必要） |
| bridge.json.example | /config/parental_control | Home Assistant ブリッジ用のオプションのテンプレート（無効）。ブリッジを使う場合のみ `bridge.json` にコピー |
| ovlmenu.ovl（オプション、[release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b) に添付、[rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) からビルド） | /switch/.overlays | 全画面ロック画面用の、ロック要求に対応した Ultrahand 2.6.4 メニュー。元のメニューを置き換えます |

> [!IMPORTANT]
> - **sysmodule と overlay は同じパッケージのもの**をインストールしてください。
>   IPC コマンドが一致している必要があります。
> - `/config/parental_control/settings.bin` や `sessions.bin`（PIN、上限、
>   利用履歴）は決して上書きしないでください。
> - `ovlmenu.ovl` をインストールした後に "Update Ultrahand" を使わないで
>   **ください**。元のメニューが再インストールされ、ロック画面が表示されなく
>   なります（それ以外は引き続き動作します）。
> - 別の libultrahand でビルドされた overlay（sys-clk、sys-patch...）は、
>   開いている間はロック要求に反応しません。Ultrahand で非表示にしてください。

---

## Home Assistant 連携

ブリッジは @duducs9 の
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) に由来し、
この fork で拡張されています。完全なリファレンス：
[docs/home-assistant.md](../home-assistant.md)（エンティティ、セキュリティ、
制約）、手順：
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md)、生の
topic：[docs/mqtt-api.md](../mqtt-api.md)。

本体は常に MQTT の**クライアント**です（外向きの TCP 接続 1 本のみ。本体側で
ポートは開きません）。エンティティは **MQTT discovery** で作成され、YAML は
不要です。

### 設定ファイル

`config/parental_control/bridge.json.example` を SD カード上の
`/config/parental_control/bridge.json` にコピーし、値を入力します（ファイルは
自動で再読み込みされます）：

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

- `broker_host` はドット区切りの IPv4 アドレスでなければなりません。TLS は
  非対応です。
- `token`：`A-Z a-z 0-9 . _ -` からなる 16〜128 文字。例の値は拒否されます。
  有効な token がない場合、ブリッジは読み取り専用です。token は平文で保存され、
  retained の discovery payload に埋め込まれます。専用のブローカーアカウントを
  使い、ブローカーは LAN 内に置いてください。
- リモートからの書き込みには、token と本体側の許可の両方が必要です：overlay →
  `Admin`（PIN）→ `Remote settings` → `Allowed`。管理者 PIN は公開されず、
  リモートから変更することもできません。

### エンティティ

`<uid>` はアカウントの UID で、`:` を `_` に置き換えたものです。

| エンティティ | 種類 | 説明 |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | 今日プレイした分数 |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | 今日の残り分数（上限 + ボーナス − 使用済み） |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | 今日付与された延長分数 |
| `number.pctrl_<uid>_limit` | number | 1 日の上限、0〜1440 分、5 分刻み |
| `time.pctrl_<uid>_bedtime` | time | 就寝時刻（`00:00:00` = 未設定） |
| `time.pctrl_<uid>_start` | time | プレイ開始可能時刻（`00:00:00` = 未設定） |
| `number.pctrl_<uid>_bonus_today` | number (min) | この fork：今日の延長分数を設定（減らすことも可、0〜1440） |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | 今日の延長時間として 15・30・60 分を付与 |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | 子どもがプレイ時間の延長を待っている（詳細は属性） |
| `button.pctrl_extra_time_dismiss` | button | 保留中の延長時間リクエストを却下 |
| `switch.pctrl_enabled` | switch | ペアレンタルコントロール有効 |
| `switch.pctrl_paused` | switch | この fork：スリープまでの一時停止（有効な token がある場合のみ作成） |
| `sensor.pctrl_current_user` | sensor | 現在プレイ中のユーザー（アイドル時は `none`） |
| `sensor.pctrl_running_game` | sensor | 実行中のアプリケーション（アイドル時は `none`） |
| `binary_sensor.pctrl_remote_management` | binary sensor | リモート変更を許可 |
| `sensor.pctrl_version` | sensor | Sysmodule のバージョン |

2 つの `time` エンティティには Home Assistant 2026.5 以降が必要です。

### コマンド

既定の `base_topic` の場合。すべての payload に token を含めます。コマンドは
retained にしては**いけません**（retained のコマンドは無視されます）。

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}`（15、30、60） |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}`（0〜1440、この fork） |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}`（1 で開始、0 で一時停止を終了、この fork） |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

すべてのメッセージは QoS 0、clean session のため、本体がスリープ中に送った
コマンドは失われます。Home Assistant は目標値を定期的に再送するか、本体が
オンラインになるまで待つ `script.pctrl_grant_bonus`
（[`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)）を使って
ください。すぐに使える Home Assistant 用ファイルは [`ha/`](../../ha/) にあります。

### 画面を通知で埋めずに上限を書き込む

本体が上限を受け取るたびに **"<user> settings updated remotely"** と表示されます
（Nintendo 公式の連携でも本体上で同じ表示が出ます）。再計算は毎分行っても
かまいませんが、上限を**書き込む**のは必要なときだけにしてください：

| ケース | ユーザー | タイミング |
|--|--|--|
| 残り時間がない、または時間帯の外 | 全員 | すぐに |
| 保護者が予算を変更した、または延長時間を付与した | 全員 | すぐに |
| プレイ中のユーザー（`sensor.pctrl_current_user`） | そのユーザー | 開始時、その後は最大 5 分ごと、かつ差が 2 分以上ある場合のみ |
| プレイしていないユーザー | — | しない |

実際に遭遇した落とし穴：自分で書き込んだ直後の本体の同期はアクティビティでは
ありません。`used` と `remaining` は異なる秒で更新されるため、2 分の許容幅を
設けないと目標値が ±1 で揺れます（60 → 61 → 60）。`time_pattern` と状態
トリガーを併用すると 1 分に 2 回実行されます。`sensor.pctrl_current_user` は
数分おきに `none` になります。詳細は
[docs/home-assistant.md](../home-assistant.md) の
*Writing limits without flooding the screen* を参照してください。

公式 Nintendo 連携で管理する本体にも同じルールを **1 分の許容幅** で適用します。本体の使用時間と共有の合計は別々の秒に更新されるためです。また、目標値を 2 つのセンサーから計算している場合、片方が追いつくまでの数ミリ秒だけ値が跳ねることがあります（60 → 69 → 60）。書き込む前に **約 10 秒安定している** ことを条件にしてください。

---

## 動作確認環境

**CFW（Atmosphère）が必要です。**

| ファームウェア | Atmosphere | 状態 |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ 動作 |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ 動作（この fork 2.6.1-rs4b と [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay) の Ultrahand 2.6.4 メニューで確認済み：ロック画面、管理者 PIN、スリープモード、延長時間、Home Assistant ブリッジ） |
| 21.2.0 | 1.10.2 | ✅ 動作 |
| 21.2.0 | 1.12.1 | ✅ 動作 |
| 23.0.1 | 1.12.1 | ✅ 動作 |

この fork でテストしたのは 21.1.0 のみです。その他の行はオリジナル版の表に
基づきます（[Changelog](../../Changelog.md) を参照）。

リンクしているライブラリ：
- libnx 4.12.0-1
- fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) の libultrahand（ブランチ `rachosol/parental-lock`、Ultrahand 2.6.4 + ロック要求）

---

## アーキテクチャと技術スタック

- **言語：** libnx 上の C++20、devkitPro devkitA64 でビルド。
- **Sysmodule**（`sysmodule/`、title ID `4200000000003103`）：常駐バックエンド。
  ゲームの利用状況を監視し、プレイルールを適用し、設定と履歴を
  `/config/parental_control/` に保存します（`settings.bin`、`sessions.bin`。
  [docs/database-binary-format.md](../database-binary-format.md) を参照）。
- **Overlay**（`overlay/`）：情報表示と設定のための Tesla/Ultrahand overlay。
  libultrahand（[`libultrahand/`](../../libultrahand/) サブモジュール）と
  リンクしています。データベースを直接読むことはなく、`pctrl` IPC サービスを
  通じて sysmodule と通信します。
- **MQTT ブリッジ**（`sysmodule/source/bridge/`）：オプション。sysmodule 内の
  専用スレッドで動作し、既定では無効です。
- **スリープ監視**（`sysmodule/source/sleep_watcher.cpp`）：一時停止を終了させる
  電源管理スレッド。
- **ロック画面：** sysmodule が
  `sdmc:/config/parental_control/lock.request` を作成し、パッチを当てた
  Ultrahand メニューが `parental_control.ovl --lock` を開きます。

IPC コマンドの一覧は `sysmodule/source/ipc/Command.hpp` と
`overlay/src/Command.hpp` に重複して定義されており、2 つの enum は常に同一で
なければなりません。この fork では末尾に次を追加しています：

| 値 | コマンド | 引数 / 応答 |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`：1 で一時停止を開始、0 で終了。一時停止が利用できない場合は失敗 |
| 39 | `GetTemporaryPauseStatus` | 応答 `u32`：bit 0 = 一時停止中、bit 1 = 一時停止が利用可能 |
| 40 | `GetParentalLockState` | 応答 `u32`：bit 0 = ロック画面が有効、bit 1 = プレイ時間帯の外 |
| 41 | `RequestSleep` | POWER ボタンを短く押したときと同様に本体をスリープさせる。不可能な場合は失敗 |

---

## ソースからのビルド

要件：devkitPro **devkitA64** ツールチェーンと **libnx** を備えた Linux、
パッケージ作成用の Python 3。ホスト上のユニットテストに必要なのは C++20
コンパイラだけです。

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

> **ネットワークに関する注意：** `devkitpro.org` は Cloudflare で保護されており、
> データセンター / クラウドの送信元 IP をブロックします（HTTP 403）。セットアップ
> スクリプトは通常の回線（家庭 / オフィス）から実行してください。手動の手順：
> [devkitPro pacman wiki](https://devkitpro.org/wiki/devkitPro_pacman)。

パッケージには実運用の `bridge.json` が含まれることはないため、アップグレードで
既存の Home Assistant 設定が上書きされることはありません。

**CI：** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) は
push ごと、pull request 時、および手動実行時に `devkitpro/devkita64`
コンテナ内で動作します：テスト、sysmodule、overlay、パッケージを実行し、
`nsparentalcontrol` アーティファクトとしてアップロードします。リリース手順と
ドキュメントのルール：[docs/MAINTAINING.md](../MAINTAINING.md)。

---

## 作者とライセンス

fork のメンテナー：**Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

オリジナルプロジェクト：@TristanIsrael による [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
（[今後の予定機能](https://github.com/users/TristanIsrael/projects/6/views/1)）。

クレジット：
- オリジナルの [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) を作った @TristanIsrael。
- この fork のベースとなった Home Assistant MQTT ブリッジ（[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)）を作った @duducs9。
- Atmosphère の @SciresM。
- [Tesla ライブラリ](https://github.com/WerWolv/libtesla) の @WerWolv。
- [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay) の @ppkantorski。
- IPC サーバー（TriPlayer 由来）の @tallbl0nde。
- バグ修正と改善を行った @[M3c4tr0x](https://github.com/M3c4tr0x)。
- AES と SHA256 の実装（[GitHub](https://github.com/B-Con/crypto-algorithms)）の **Brad Conte** - ライセンスなし。

リンクしているライブラリまたは再利用したコード：Tesla、libNX、libultrahand、
Brad Conte による AES と SHA256。参考：https://github.com/switchbrew/switch-examples/tree/master

ソースコードとバイナリは [GPL v3 ライセンス](../../LICENSE)
（[本文](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)）の下で
提供されています。

できること：
- 自由に使用すること、
- 改変すること。

しなければならないこと：
- このリポジトリまたは自分の fork にコミットして、変更を共有すること。
- 自分の fork でオリジナルプロジェクトのクレジットを表記すること。

してはならないこと：
- ソースを非公開にすること、
- 製品を販売すること、
- ソースコードを商用製品で再利用すること。
