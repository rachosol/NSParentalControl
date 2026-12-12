<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="NS Parental Control 로고" width="96">

# NS Parental Control (rachosol fork)

**Nintendo Switch용 오프라인 자녀 보호 기능. Home Assistant용 선택형 MQTT 브리지와 전체 화면 잠금 화면을 제공합니다.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#테스트-환경)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#작성자-및-라이선스)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <strong>한국어</strong> · <a href="README.ru.md">Русский</a></p>

</div>

NS Parental Control는 인터넷 연결이나 스마트폰 없이 작동하는 Nintendo Switch용
간단한 자녀 보호 시스템입니다. 이 저장소는 @TristanIsrael의
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl)의
활발한 fork로, @duducs9가
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)에서 제안한
Home Assistant 브리지를 기반으로 합니다. 현재 버전은
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
입니다(변경 사항은 [Changelog](../../Changelog.md) 참고). 자녀 보호 기능은 여전히
본체에서 **오프라인, 로컬로** 작동하며, 네트워크 브리지는 선택 사항이고 기본적으로
비활성화되어 있습니다.

문서(영어): [사용자 매뉴얼](../manual.md) ·
[Home Assistant 연동](../home-assistant.md) ·
[Home Assistant 빠른 시작](../quick-start-home-assistant.md) ·
[MQTT API](../mqtt-api.md) · [Home Assistant 없이 알림 받기](../notifications.md) ·
[이 fork의 유지 관리](../MAINTAINING.md).

---

## 스크린샷

| | |
|--|--|
| ![Tesla 메인 메뉴](../2025102321560900.jpg)<br>**Tesla 메인 메뉴** | ![자녀 보호 메인 메뉴](../2025102321561600.jpg)<br>**자녀 보호 메인 메뉴** |
| ![관리자 PIN](../2025102321562400.jpg)<br>**관리자 PIN** | ![관리자 메뉴](../2025102321564400.jpg)<br>**관리자 메뉴** |
| ![제한 설정](../2025102321565700.jpg)<br>**제한 설정** | |

---

## 주요 기능

사용자는 두 종류입니다: **플레이어**(플레이 시간이 제한됨)와 **관리자**(규칙을
정하며 PIN으로 보호됨).

### 원본 프로젝트의 기능

- **플레이 시간:** 플레이어는 플레이한 시간과 남은 시간을 확인할 수 있습니다
  (1.0부터). 실행 중인 게임 안에서 보낸 시간만 계산되며 HOME 메뉴는 포함되지
  않습니다.
- **차단:** 시간이 다 되면 게임이 중지됩니다(1.0부터).
- **알림:** 15분마다, 그리고 마지막 5분 동안은 1분마다(1.2부터). 사용 기록
  (1.2부터).
- **관리자 PIN:** 설정을 보호합니다 - *기본 PIN은 A A A A*(1.0부터).
- **규칙:** 자녀 보호 및 알림 켜기/끄기, 사용자별 일일 제한(1.3부터), 취침
  시간(2.1부터), 가장 이른 플레이 시작 시간과 취침 시간으로 정하는 플레이 시간대
  (2.2부터), 사용자별 게임 차단(2.4부터), 로그 수준 Debug/Information(1.2부터).
- **언어:** 영어, 프랑스어, 중국어 간체(2.3부터).
- **MQTT를 통한 Home Assistant 연동**(2.5부터): 사용량 모니터링, 제한 변경,
  당일 추가 시간 부여. 본체에서 보낸 추가 시간 요청에 15, 30, 60분 부여 또는
  거절로 응답(2.6부터), 휴대폰 알림에서 바로 처리(2.6.1부터). 원격 변경은 본체에서
  허용해야 합니다(`Remote settings`).

### 이 fork에서 추가된 기능

- **일시 정지(2.6.1-rs1):** `Admin`(PIN) → `Pause until sleep`은 본체가 절전
  모드로 들어가거나, 꺼지거나, 재시작될 때까지 시간 계산과 차단을 멈춥니다.
  RAM에만 존재하며(`settings.bin`에는 저장되지 않음), 전원 관리 모듈(`psc:m`,
  모듈 ID `0xA1`)을 등록할 수 없으면 아예 제공되지 않습니다. Home Assistant에서
  해제할 수 있습니다(`switch.pctrl_paused`).
- **여러 본체 간 플레이 시간 공유:** Home Assistant가 모든 본체의 모든 사용자의
  사용량을 읽고 제한과 플레이 시간대를 기록합니다
  ([docs/home-assistant.md](../home-assistant.md)의
  *Shared play time across consoles* 참고).
- **종료 대신 일시 중단(2.6.1-rs2):** 시간이 다 되면 게임이 HOME 메뉴에서 일시
  중단되므로 진행 상황을 잃지 않습니다. 일시 중단된 게임은 플레이 시간으로
  계산되지 않습니다.
- **본체의 모든 언어 지원(2.6.1-rs2):** 스페인어, 독일어, 이탈리아어,
  포르투갈어, 네덜란드어, 러시아어, 일본어, 한국어, 중국어 번체.
- **전체 화면 잠금 화면(2.6.1-rs3):** 일일 제한을 다 썼거나 플레이 시간대가
  끝났을 때 표시되며, `Request extra time`, `Sleep mode`(실험적),
  `Disable parental control`(관리자 PIN, 일시 정지)을 제공합니다. B, HOME,
  overlay 버튼 조합으로는 닫히지 않으며, 표시되는 동안 사유는 규칙에 따라
  갱신됩니다.
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)의
  Ultrahand 메뉴가 필요합니다.
- **사용자 미선택(2.6.1-rs4b):** homebrew forwarder, R을 누른 채 실행한 게임
  (homebrew 메뉴), 부팅 직후 처음 몇 분 동안은 사용자가 없습니다. 이때는 본체에서
  가장 제한이 엄격한 사용자의 규칙이 적용되고 시간도 그 사용자에게 계산됩니다.
  앨범(applet 모드의 homebrew 메뉴)은 플레이 시간으로 계산되며, 시간이 다 되면
  잠금 화면으로 가려집니다.
- **추가 시간은 플레이 시간대 안에서만(2.6.1-rs3):** 시간대 밖에서는 요청이
  거부됩니다.
- **쓰기 가능한 추가 시간(2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (topic `bonus_set`)는 오늘의 추가 시간(분)을 정확한 값으로 설정하므로, 한
  본체에서 회수한 추가 시간이 다른 본체에서도 제거됩니다.

MQTT 브리지는 표준 MQTT 클라이언트이므로 Home Assistant가 꼭 필요하지는
않습니다. 어떤 MQTT 클라이언트든 [MQTT API](../mqtt-api.md)를 사용할 수 있고,
독립 실행형 [MQTT 대시보드](../../tools/mqtt-dashboard.html)도 제공되며,
Home Assistant 없이 알림을 받는 방법은 [알림 가이드](../notifications.md)
(Node-RED 릴레이를 통한 ntfy/Telegram)에서 다룹니다.

---

## 설치 및 요구 사항

### 요구 사항

- **Atmosphère** CFW를 실행하는 Switch([테스트 환경](#테스트-환경) 참고).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (2.0부터 필수. 설치 방법과 알림 활성화는 해당 문서 참고). 잠금 화면에는
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)의
  Ultrahand 2.6.4 메뉴(`ovlmenu.ovl`, release에 첨부)가 필요합니다.
- 선택 사항: 브리지를 사용하려면 MQTT 브로커와 Home Assistant **2026.5** 이상.

### 다운로드

[**2.6.1-rs4b release**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)에서
패키지를 받습니다:

| 파일 | 내용 |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example`, `INSTALL.txt` |
| `ovlmenu.ovl` | 잠금 화면용, 잠금 요청을 지원하는 선택형 Ultrahand 2.6.4 메뉴 |
| `SHA256SUMS.txt` | 다운로드 파일의 SHA-256 |

복사하기 전에 다운로드 파일을 검증하세요:

    sha256sum -c SHA256SUMS.txt --ignore-missing

더 최근 커밋의 빌드는
[Build 워크플로](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)의
`nsparentalcontrol` 아티팩트입니다. 원본 프로젝트의 release는
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest)에서
계속 받을 수 있습니다.

### 설치 또는 업데이트

1. Ultrahand Overlay를 설치합니다.
2. **release를 SD 카드 루트에 압축 해제합니다**. `/atmosphere/contents/` 안이
   아닙니다. 항목들은 루트 기준 상대 경로입니다
   (`atmosphere/...`, `switch/...`, `config/...`).
3. 필요하면 `ovlmenu.ovl`을 `/switch/.overlays/`에 복사합니다(원래 Ultrahand
   메뉴를 대체합니다).
4. 본체를 재시작합니다.

| 파일 | 위치 | 설명 |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | *sysmodule* 형태의 시스템 핵심 |
| toolbox.json | /atmosphere/contents/4200000000003103 | Atmosphère용 설명 파일 |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | sysmodule이 부팅 시 시작되도록 하는 필수 파일 |
| parental_control.ovl | /switch/.overlays | overlay(Ultrahand Overlay 필요) |
| bridge.json.example | /config/parental_control | 선택형 Home Assistant 브리지 템플릿(비활성). 브리지를 사용할 때만 `bridge.json`으로 복사 |
| ovlmenu.ovl(선택, [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)에 첨부, [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)에서 빌드) | /switch/.overlays | 전체 화면 잠금 화면용, 잠금 요청을 지원하는 Ultrahand 2.6.4 메뉴. 원래 메뉴를 대체 |

> [!IMPORTANT]
> - **sysmodule과 overlay는 같은 패키지의 것**을 설치하세요. IPC 명령이 서로
>   일치해야 합니다.
> - `/config/parental_control/settings.bin`이나 `sessions.bin`(PIN, 제한, 사용
>   기록)을 절대 덮어쓰지 마세요.
> - `ovlmenu.ovl`을 설치한 후에는 "Update Ultrahand"를 사용하지 **마세요**. 원래
>   메뉴가 다시 설치되어 잠금 화면이 더 이상 표시되지 않습니다(나머지는 계속
>   작동합니다).
> - 다른 libultrahand로 빌드된 overlay(sys-clk, sys-patch...)는 열려 있는 동안
>   잠금 요청에 반응하지 않습니다. Ultrahand에서 숨기세요.

---

## Home Assistant 연동

브리지는 @duducs9의
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)에서
가져왔으며 이 fork에서 확장되었습니다. 전체 참고 문서:
[docs/home-assistant.md](../home-assistant.md)(엔티티, 보안, 제약 사항),
단계별 안내: [docs/quick-start-home-assistant.md](../quick-start-home-assistant.md),
원시 topic: [docs/mqtt-api.md](../mqtt-api.md).

본체는 항상 MQTT **클라이언트**입니다(나가는 TCP 연결 하나, 본체에는 열린 포트
없음). 엔티티는 **MQTT discovery**로 생성되며 YAML이 필요 없습니다.

### 설정 파일

`config/parental_control/bridge.json.example`을 SD 카드의
`/config/parental_control/bridge.json`으로 복사하고 값을 채웁니다(파일은 자동으로
다시 로드됩니다):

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

- `broker_host`는 점으로 구분된 IPv4 주소여야 합니다. TLS는 지원하지 않습니다.
- `token`: `A-Z a-z 0-9 . _ -` 중 16~128자. 예시 값은 거부됩니다. 유효한 token이
  없으면 브리지는 읽기 전용입니다. token은 평문으로 저장되며 retained discovery
  payload에 포함됩니다. 전용 브로커 계정을 사용하고 브로커는 LAN 안에 두세요.
- 원격 쓰기에는 token과 본체의 허용이 모두 필요합니다: overlay → `Admin`(PIN) →
  `Remote settings` → `Allowed`. 관리자 PIN은 절대 게시되지 않으며 원격으로
  변경할 수 없습니다.

### 엔티티

`<uid>`는 계정 UID에서 `:`를 `_`로 바꾼 값입니다.

| 엔티티 | 유형 | 설명 |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | 오늘 플레이한 시간(분) |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | 오늘 남은 시간(분)(제한 + 보너스 − 사용) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | 오늘 부여된 추가 시간(분) |
| `number.pctrl_<uid>_limit` | number | 일일 제한, 0–1440분, 5 단위 |
| `time.pctrl_<uid>_bedtime` | time | 취침 시간(`00:00:00` = 설정 안 함) |
| `time.pctrl_<uid>_start` | time | 가장 이른 플레이 시작 시간(`00:00:00` = 설정 안 함) |
| `number.pctrl_<uid>_bonus_today` | number (min) | 이 fork: 오늘의 추가 시간(분)을 설정(줄일 수도 있음, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | 오늘 15, 30, 60분의 추가 시간 부여 |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | 아이가 플레이 시간 연장을 기다리는 중(자세한 내용은 속성 참고) |
| `button.pctrl_extra_time_dismiss` | button | 대기 중인 추가 시간 요청을 거절 |
| `switch.pctrl_enabled` | switch | 자녀 보호 활성화 |
| `switch.pctrl_paused` | switch | 이 fork: 절전 모드까지 일시 정지(유효한 token이 있을 때만 생성) |
| `sensor.pctrl_current_user` | sensor | 현재 플레이 중인 사용자(대기 중이면 `none`) |
| `sensor.pctrl_running_game` | sensor | 실행 중인 애플리케이션(대기 중이면 `none`) |
| `binary_sensor.pctrl_remote_management` | binary sensor | 원격 변경 허용 |
| `sensor.pctrl_version` | sensor | Sysmodule 버전 |

두 `time` 엔티티에는 Home Assistant 2026.5 이상이 필요합니다.

### 명령

기본 `base_topic` 기준이며, 모든 payload에 token이 포함됩니다. 명령은 retained로
보내면 **안 됩니다**(retained 명령은 무시됩니다).

| Topic | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30, 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, 이 fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1은 시작, 0은 일시 정지 종료, 이 fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

모든 메시지는 QoS 0, clean session이므로 본체가 절전 모드일 때 보낸 명령은
사라집니다. Home Assistant는 목표 값을 주기적으로 다시 보내거나, 본체가 온라인이
될 때까지 기다리는 `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml))를 사용해야
합니다. 바로 쓸 수 있는 Home Assistant 파일은 [`ha/`](../../ha/)에 있습니다.

### 화면을 알림으로 도배하지 않고 제한 쓰기

본체가 제한을 받을 때마다 **"<user> settings updated remotely"**가 표시됩니다
(Nintendo 공식 연동도 자사 본체에서 똑같이 동작합니다). 재계산은 매분 해도
되지만, 제한을 **쓰는** 것은 필요할 때만 하세요:

| 경우 | 사용자 | 시점 |
|--|--|--|
| 남은 시간이 없거나 시간대 밖 | 전체 | 즉시 |
| 보호자가 예산을 바꾸거나 추가 시간을 부여함 | 전체 | 즉시 |
| 플레이 중인 사용자(`sensor.pctrl_current_user`) | 해당 사용자 | 시작 시, 이후 최대 5분마다, 그리고 차이가 2분 이상일 때만 |
| 플레이하지 않는 사용자 | — | 하지 않음 |

실제로 겪은 함정: 직접 쓴 직후 본체의 동기화는 활동이 아닙니다. `used`와
`remaining`은 서로 다른 초에 갱신되므로 2분의 허용 오차를 두지 않으면 목표 값이
±1로 흔들립니다(60 → 61 → 60). `time_pattern`과 상태 트리거를 함께 쓰면 1분에
두 번 실행됩니다. `sensor.pctrl_current_user`는 몇 분마다 `none`으로 바뀝니다.
자세한 내용은 [docs/home-assistant.md](../home-assistant.md)의
*Writing limits without flooding the screen*을 참고하세요.

공식 Nintendo 통합으로 관리하는 콘솔에도 같은 규칙을 **1분 허용 오차**로 적용합니다. 콘솔 자체 사용 시간과 공유 합계가 서로 다른 초에 갱신되기 때문입니다. 또한 목표값을 두 센서에서 계산하는 경우, 한쪽이 따라잡는 몇 밀리초 동안 값이 튈 수 있습니다(60 → 69 → 60). 쓰기 전에 **약 10초간 안정**되어 있는지 확인하세요.

---

## 테스트 환경

**CFW(Atmosphère)가 필요합니다.**

| 펌웨어 | Atmosphere | 상태 |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ 작동 |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ 작동(이 fork 2.6.1-rs4b와 [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)의 Ultrahand 2.6.4 메뉴로 확인: 잠금 화면, 관리자 PIN, 절전 모드, 추가 시간, Home Assistant 브리지) |
| 21.2.0 | 1.10.2 | ✅ 작동 |
| 21.2.0 | 1.12.1 | ✅ 작동 |
| 23.0.1 | 1.12.1 | ✅ 작동 |

이 fork에서는 21.1.0만 테스트했습니다. 나머지 행은 원본 프로젝트의 표에서
가져왔습니다([Changelog](../../Changelog.md) 참고).

링크된 라이브러리:
- libnx 4.12.0-1
- fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand)의 libultrahand(브랜치 `rachosol/parental-lock`, Ultrahand 2.6.4 + 잠금 요청)

---

## 아키텍처 및 기술 스택

- **언어:** libnx 기반 C++20, devkitPro devkitA64로 빌드.
- **Sysmodule**(`sysmodule/`, title ID `4200000000003103`): 상주 백엔드로, 게임
  사용량을 모니터링하고 플레이 규칙을 적용하며 설정과 기록을
  `/config/parental_control/`에 저장합니다(`settings.bin`, `sessions.bin`,
  [docs/database-binary-format.md](../database-binary-format.md) 참고).
- **Overlay**(`overlay/`): 정보 확인과 설정을 위한 Tesla/Ultrahand overlay로,
  libultrahand([`libultrahand/`](../../libultrahand/) 서브모듈)와 링크됩니다.
  데이터베이스를 직접 읽지 않고 `pctrl` IPC 서비스를 통해 sysmodule과
  통신합니다.
- **MQTT 브리지**(`sysmodule/source/bridge/`): 선택 사항이며, sysmodule의 별도
  스레드에서 실행되고 기본적으로 비활성화되어 있습니다.
- **절전 감시기**(`sysmodule/source/sleep_watcher.cpp`): 일시 정지를 종료하는
  전원 관리 스레드.
- **잠금 화면:** sysmodule이 `sdmc:/config/parental_control/lock.request`를
  생성하면, 패치된 Ultrahand 메뉴가 `parental_control.ovl --lock`을 엽니다.

IPC 명령 목록은 `sysmodule/source/ipc/Command.hpp`와 `overlay/src/Command.hpp`에
중복되어 있으며, 두 enum은 항상 동일해야 합니다. 이 fork는 끝에 다음을
추가합니다:

| 값 | 명령 | 인수 / 응답 |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1은 일시 정지 시작, 0은 종료. 일시 정지를 사용할 수 없으면 실패 |
| 39 | `GetTemporaryPauseStatus` | 응답 `u32`: bit 0 = 일시 정지 중, bit 1 = 일시 정지 사용 가능 |
| 40 | `GetParentalLockState` | 응답 `u32`: bit 0 = 잠금 화면 활성, bit 1 = 플레이 시간대 밖 |
| 41 | `RequestSleep` | POWER 버튼을 짧게 누른 것처럼 본체를 절전 모드로 전환. 불가능하면 실패 |

---

## 소스에서 빌드

요구 사항: devkitPro **devkitA64** 툴체인과 **libnx**가 설치된 Linux, 패키징용
Python 3. 호스트 단위 테스트에는 C++20 컴파일러만 있으면 됩니다.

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

> **네트워크 참고:** `devkitpro.org`는 Cloudflare로 보호되며 데이터센터 /
> 클라우드의 송신 IP를 차단합니다(HTTP 403). 설치 스크립트는 일반(가정 /
> 사무실) 회선에서 실행하세요. 수동 절차:
> [devkitPro pacman wiki](https://devkitpro.org/wiki/devkitPro_pacman).

패키지에는 실제 사용 중인 `bridge.json`이 절대 포함되지 않으므로, 업그레이드가
기존 Home Assistant 설정을 덮어쓸 수 없습니다.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml)은 모든
push, pull request, 그리고 수동 실행 시 `devkitpro/devkita64` 컨테이너에서
실행됩니다: 테스트, sysmodule, overlay, 패키지를 만들어 `nsparentalcontrol`
아티팩트로 업로드합니다. 릴리스 절차와 문서 규칙:
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## 작성자 및 라이선스

fork 관리자: **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

원본 프로젝트: @TristanIsrael의 [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
([예정된 기능](https://github.com/users/TristanIsrael/projects/6/views/1)).

크레딧:
- 원본 [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)을 만든 @TristanIsrael.
- 이 fork의 기반인 Home Assistant MQTT 브리지([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82))를 만든 @duducs9.
- Atmosphère를 만든 @SciresM.
- [Tesla 라이브러리](https://github.com/WerWolv/libtesla)를 만든 @WerWolv.
- [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)를 만든 @ppkantorski.
- IPC 서버(TriPlayer에서 가져옴)를 만든 @tallbl0nde.
- 버그 수정과 개선을 해 준 @[M3c4tr0x](https://github.com/M3c4tr0x).
- AES 및 SHA256 구현([GitHub](https://github.com/B-Con/crypto-algorithms))의 **Brad Conte** - 라이선스 없음.

링크된 라이브러리 또는 재사용한 코드: Tesla, libNX, libultrahand, Brad Conte의
AES와 SHA256. 참고: https://github.com/switchbrew/switch-examples/tree/master

소스 코드와 바이너리는 [GPL v3 라이선스](../../LICENSE)
([전문](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html))를 따릅니다.

할 수 있는 것:
- 자유롭게 사용,
- 수정.

해야 하는 것:
- 이 저장소나 자신의 fork에 커밋하여 변경 사항을 공유.
- 자신의 fork에 원본 프로젝트를 명시.

해서는 안 되는 것:
- 소스 비공개,
- 제품 판매,
- 상용 제품에서 소스 코드 재사용.
