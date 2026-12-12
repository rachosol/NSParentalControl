<div align="center">

<img src="../../sysmodule/misc/pctrl_logo.png" alt="Logo do NS Parental Control" width="96">

# NS Parental Control (rachosol fork)

**Controle parental offline para o Nintendo Switch, com uma ponte MQTT opcional para o Home Assistant e uma tela de bloqueio em tela cheia.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://gbatemp.net/forums/nintendo-switch.283/?prefix_id=44)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.9.4%20%7C%201.10.1%20%7C%201.10.2%20%7C%201.12.1-555555?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0%20%28tested%20with%20rs4b%29-555555?style=for-the-badge)](#testado-com)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](../home-assistant.md)
[![License](https://img.shields.io/badge/License-GPLv3-189c11?style=for-the-badge)](#autor-e-licença)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/NSParentalControl?style=for-the-badge)](https://github.com/rachosol/NSParentalControl/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/NSParentalControl/build.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml)

<p><a href="../../Readme.md">English</a> · <a href="README.es.md">Español</a> · <strong>Português</strong> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

O NS Parental Control é um sistema simples de controle parental para o
Nintendo Switch que não precisa de acesso à Internet nem de um celular para
funcionar. Este repositório é um fork ativo do
[NSParentalControl](https://github.com/TristanIsrael/NSParentalControl) de
@TristanIsrael, construído sobre a ponte do Home Assistant proposta por
@duducs9 no [PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82).
A versão atual é
**[2.6.1-rs4b](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b)**
(mudanças no [Changelog](../../Changelog.md)). O controle parental continua
funcionando **offline e localmente** no console; a ponte de rede é opcional e
vem desativada.

Documentação (em inglês): [manual do usuário](../manual.md) ·
[integração com o Home Assistant](../home-assistant.md) ·
[início rápido com o Home Assistant](../quick-start-home-assistant.md) ·
[API MQTT](../mqtt-api.md) · [notificações sem Home Assistant](../notifications.md) ·
[manutenção deste fork](../MAINTAINING.md).

---

## Capturas de tela

| | |
|--|--|
| ![Menu principal do Tesla](../2025102321560900.jpg)<br>**Menu principal do Tesla** | ![Menu principal do controle parental](../2025102321561600.jpg)<br>**Menu principal do controle parental** |
| ![PIN de administrador](../2025102321562400.jpg)<br>**PIN de administrador** | ![Menu de administração](../2025102321564400.jpg)<br>**Menu de administração** |
| ![Configuração dos limites](../2025102321565700.jpg)<br>**Configuração dos limites** | |

---

## Principais recursos

Dois tipos de usuário: **jogadores** (cujo tempo de jogo é limitado) e o
**administrador** (que define as regras, protegido por um PIN).

### Recursos do projeto original

- **Tempo de jogo:** os jogadores consultam o tempo jogado e o restante (desde
  1.0); só conta o tempo dentro de um jogo em execução, não o menu HOME.
- **Bloqueio:** quando o tempo acaba, o jogo é interrompido (desde 1.0).
- **Notificações:** a cada 15 minutos e a cada minuto nos últimos 5 minutos
  (desde 1.2); histórico de uso (desde 1.2).
- **PIN de administrador:** protege a configuração - *o PIN padrão é A A A A*
  (desde 1.0).
- **Regras:** ativar ou desativar o controle parental e as notificações,
  limites diários individuais (desde 1.3), hora de dormir (desde 2.1), janela
  de jogo com horário mínimo de início e hora de dormir (desde 2.2), jogos
  bloqueados por usuário (desde 2.4), nível de log Debug/Information (desde
  1.2).
- **Idiomas:** inglês, francês e chinês simplificado (desde 2.3).
- **Home Assistant via MQTT** (desde 2.5): monitorar o uso, alterar limites,
  conceder tempo extra do dia; pedidos de tempo extra pelo console com
  concessões de 15, 30 ou 60 minutos e descarte (desde 2.6), respondidos pela
  notificação do celular (desde 2.6.1). As alterações remotas são autorizadas
  no console (`Remote settings`).

### Adicionado por este fork

- **Pausa temporária (2.6.1-rs1):** `Admin` (PIN) → `Pause until sleep`
  suspende a contagem e o bloqueio até o console entrar em repouso, desligar
  ou reiniciar. Fica só na RAM (nunca em `settings.bin`) e não é oferecida se
  o módulo de energia (`psc:m`, ID de módulo `0xA1`) não puder ser registrado.
  Pode ser revogada pelo Home Assistant (`switch.pctrl_paused`).
- **Tempo de jogo compartilhado entre consoles:** o Home Assistant lê o uso e
  grava o limite e a janela de jogo de cada usuário de cada console (veja
  *Shared play time across consoles* em
  [docs/home-assistant.md](../home-assistant.md)).
- **Suspender em vez de fechar (2.6.1-rs2):** quando o tempo acaba, o jogo é
  suspenso no menu HOME, sem perder o progresso; um jogo suspenso não conta
  como tempo de jogo.
- **Todos os idiomas do console (2.6.1-rs2):** espanhol, alemão, italiano,
  português, holandês, russo, japonês, coreano e chinês tradicional.
- **Tela de bloqueio em tela cheia (2.6.1-rs3):** aparece quando o limite
  diário acaba ou fora da janela de jogo, com `Request extra time`,
  `Sleep mode` (experimental) e `Disable parental control` (PIN de
  administrador, pausa temporária). B, HOME e o combo do overlay não a fecham;
  o motivo exibido acompanha as regras enquanto ela está na tela. Precisa do
  menu do Ultrahand de
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay).
- **Sem usuário escolhido (2.6.1-rs4b):** forwarders de homebrew, um jogo
  aberto com R (menu de homebrew) e os primeiros minutos após ligar não têm
  usuário; valem as regras do usuário mais restritivo do console e o tempo é
  contado para ele. O álbum (menu de homebrew em modo applet) conta como tempo
  de jogo e fica coberto pela tela de bloqueio quando o tempo acaba.
- **Tempo extra só dentro da janela de jogo (2.6.1-rs3):** fora dela o pedido
  é recusado.
- **Tempo extra editável (2.6.1-rs3):** `number.pctrl_<uid>_bonus_today`
  (tópico `bonus_set`) define os minutos extras do dia com um valor exato, de
  modo que o tempo extra retirado em um console também é retirado nos outros.

A ponte MQTT é um cliente MQTT padrão: o Home Assistant não é obrigatório.
Qualquer cliente MQTT pode usar a [API MQTT](../mqtt-api.md), há um
[painel MQTT](../../tools/mqtt-dashboard.html) independente, e as notificações
sem Home Assistant estão no [guia de notificações](../notifications.md)
(ntfy/Telegram por meio de um relé do Node-RED).

---

## Instalação e requisitos

### Requisitos

- Um Switch com o CFW **Atmosphère** (veja [Testado com](#testado-com)).
- **[Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay)**
  (obrigatório desde 2.0; veja a documentação dele para instalar e ativar as
  notificações). Para a tela de bloqueio, o menu do Ultrahand 2.6.4 de
  [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
  (`ovlmenu.ovl`, anexado à release).
- Opcional: Home Assistant **2026.5** ou posterior com um broker MQTT, para a
  ponte.

### Download

Baixe o pacote da
[**release 2.6.1-rs4b**](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b):

| Arquivo | Conteúdo |
|--|--|
| `NSParentalControl-2.6.1-rs4b-HA.zip` | Sysmodule, overlay, `bridge.json.example` e `INSTALL.txt` |
| `ovlmenu.ovl` | Menu opcional do Ultrahand 2.6.4 com o pedido de bloqueio, para a tela de bloqueio |
| `SHA256SUMS.txt` | SHA-256 dos downloads |

Confira os downloads antes de copiá-los:

    sha256sum -c SHA256SUMS.txt --ignore-missing

Builds de commits mais recentes são o artefato `nsparentalcontrol` do
[workflow Build](https://github.com/rachosol/NSParentalControl/actions/workflows/build.yml).
As releases do projeto original continuam disponíveis no
[GitHub](https://github.com/TristanIsrael/NSParentalControl/releases/latest).

### Instalar ou atualizar

1. Instale o Ultrahand Overlay.
2. **Descompacte a release na raiz do cartão SD**, não dentro de
   `/atmosphere/contents/`: as entradas são relativas à raiz
   (`atmosphere/...`, `switch/...`, `config/...`).
3. Opcionalmente copie `ovlmenu.ovl` para `/switch/.overlays/` (ele substitui o
   menu original do Ultrahand).
4. Reinicie o console.

| Arquivo | Destino | Descrição |
|--|--|--|
| exefs.nsp | /atmosphere/contents/4200000000003103 | O núcleo do sistema como *sysmodule* |
| toolbox.json | /atmosphere/contents/4200000000003103 | Arquivo de descrição para o Atmosphère |
| boot2.flag | /atmosphere/contents/4200000000003103/flags | Arquivo obrigatório para o sysmodule iniciar com o console |
| parental_control.ovl | /switch/.overlays | O overlay (precisa do Ultrahand Overlay) |
| bridge.json.example | /config/parental_control | Modelo opcional da ponte do Home Assistant, desativado. Copie para `bridge.json` só para usar a ponte |
| ovlmenu.ovl (opcional, anexado à [release](https://github.com/rachosol/NSParentalControl/releases/tag/v2.6.1-rs4b), compilado a partir de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)) | /switch/.overlays | Menu do Ultrahand 2.6.4 com o pedido de bloqueio, para a tela de bloqueio em tela cheia. Substitui o menu original |

> [!IMPORTANT]
> - Instale o **sysmodule e o overlay do mesmo pacote**: os comandos IPC
>   precisam coincidir.
> - Nunca sobrescreva `/config/parental_control/settings.bin` nem
>   `sessions.bin` (PIN, limites e histórico de uso).
> - **Não** use "Update Ultrahand" depois de instalar `ovlmenu.ovl`: ele
>   reinstala o menu original e a tela de bloqueio deixa de aparecer (todo o
>   resto continua funcionando).
> - Overlays compilados com outra libultrahand (sys-clk, sys-patch...) não
>   reagem ao pedido de bloqueio enquanto estão abertos: oculte-os no
>   Ultrahand.

---

## Integração com o Home Assistant

A ponte vem do
[PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82) de
@duducs9 e foi ampliada neste fork. Referência completa:
[docs/home-assistant.md](../home-assistant.md) (entidades, segurança,
limitações), passo a passo:
[docs/quick-start-home-assistant.md](../quick-start-home-assistant.md), tópicos
brutos: [docs/mqtt-api.md](../mqtt-api.md).

O console é sempre o **cliente** MQTT (uma conexão TCP de saída, nenhuma porta
aberta no console). As entidades são criadas por **MQTT discovery**, sem YAML.

### Arquivo de configuração

Copie `config/parental_control/bridge.json.example` para
`/config/parental_control/bridge.json` no cartão SD e preencha seus valores (o
arquivo é recarregado automaticamente):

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

- `broker_host` deve ser um endereço IPv4 com pontos; TLS não é suportado.
- `token`: de 16 a 128 caracteres de `A-Z a-z 0-9 . _ -`; o valor de exemplo é
  recusado. Sem um token válido a ponte é somente leitura. O token fica em
  texto puro e vai no payload de discovery retido: use uma conta dedicada no
  broker e mantenha o broker na LAN.
- As gravações remotas precisam do token e da autorização no console:
  overlay → `Admin` (PIN) → `Remote settings` → `Allowed`. O PIN de
  administrador nunca é publicado nem pode ser alterado remotamente.

### Entidades

`<uid>` é o UID da conta com `_` no lugar de `:`.

| Entidade | Tipo | Descrição |
|--|--|--|
| `sensor.pctrl_<uid>_used` | sensor (min) | Minutos jogados hoje |
| `sensor.pctrl_<uid>_remaining` | sensor (min) | Minutos restantes hoje (limite + bônus − usados) |
| `sensor.pctrl_<uid>_bonus` | sensor (min) | Minutos extras concedidos hoje |
| `number.pctrl_<uid>_limit` | number | Limite diário, 0–1440 min, passo 5 |
| `time.pctrl_<uid>_bedtime` | time | Hora de dormir (`00:00:00` = não definida) |
| `time.pctrl_<uid>_start` | time | Horário mínimo de jogo (`00:00:00` = não definido) |
| `number.pctrl_<uid>_bonus_today` | number (min) | Este fork: define os minutos extras de hoje (pode reduzi-los, 0–1440) |
| `button.pctrl_<uid>_bonus_add` / `_bonus_add_30` / `_bonus_add_60` | button | Concede 15, 30 ou 60 minutos extras para hoje |
| `binary_sensor.pctrl_extra_time_request` | binary sensor | Uma criança está esperando mais tempo de jogo (detalhes nos atributos) |
| `button.pctrl_extra_time_dismiss` | button | Descarta o pedido de tempo extra pendente |
| `switch.pctrl_enabled` | switch | Controle parental ativado |
| `switch.pctrl_paused` | switch | Este fork: pausa temporária até o repouso (só é criada com um token válido) |
| `sensor.pctrl_current_user` | sensor | Usuário jogando agora (`none` se ninguém) |
| `sensor.pctrl_running_game` | sensor | Aplicativo em execução (`none` se nenhum) |
| `binary_sensor.pctrl_remote_management` | binary sensor | Alterações remotas permitidas |
| `sensor.pctrl_version` | sensor | Versão do sysmodule |

As duas entidades `time` exigem o Home Assistant 2026.5 ou posterior.

### Comandos

Com o `base_topic` padrão; todo payload leva o token. Os comandos **não** devem
ser publicados como retidos (comandos retidos são ignorados).

| Tópico | Payload |
|--|--|
| `pctrl/cmd/<uid>/limit` | `{"token":"...","value":120}` |
| `pctrl/cmd/<uid>/bedtime` | `{"token":"...","value":"21:30:00"}` |
| `pctrl/cmd/<uid>/start` | `{"token":"...","value":"07:00:00"}` |
| `pctrl/cmd/<uid>/bonus` | `{"token":"...","value":15}` (15, 30 ou 60) |
| `pctrl/cmd/<uid>/bonus_set` | `{"token":"...","value":0}` (0–1440, este fork) |
| `pctrl/cmd/enabled` | `{"token":"...","value":1}` |
| `pctrl/cmd/paused` | `{"token":"...","value":0}` (1 inicia, 0 encerra a pausa temporária, este fork) |
| `pctrl/cmd/extra_time/dismiss` | `{"token":"..."}` |

Todas as mensagens usam QoS 0 com sessão limpa, então um comando enviado com o
console em repouso se perde: o Home Assistant deve reenviar os valores-alvo
periodicamente, ou usar `script.pctrl_grant_bonus`
([`ha/grant-bonus-script.yaml`](../../ha/grant-bonus-script.yaml)), que espera
o console ficar online. Os arquivos prontos para o Home Assistant estão em
[`ha/`](../../ha/).

### Gravar limites sem encher a tela de avisos

Cada limite que o console recebe mostra **"<usuário> settings updated
remotely"** (a integração oficial da Nintendo faz o mesmo nos consoles dela).
Dá para recalcular a cada minuto, mas só se deve **gravar** um limite quando
importa:

| Caso | Usuários | Quando |
|--|--|--|
| Não restam minutos ou fora da janela de jogo | todos | na hora |
| Um adulto mudou o orçamento ou deu tempo extra | todos | na hora |
| Usuário jogando (`sensor.pctrl_current_user`) | esse usuário | ao começar; depois no máximo a cada 5 min e só se diferir 2 min ou mais |
| Usuário que não está jogando | — | nunca |

Armadilhas encontradas na prática: a sincronização do console logo após a sua
própria gravação não é atividade; `used` e `remaining` mudam em segundos
diferentes, então o alvo oscila ±1 (60 → 61 → 60) sem uma tolerância de 2 min;
um `time_pattern` mais um gatilho de estado executam a automação duas vezes por
minuto; `sensor.pctrl_current_user` vira `none` a cada poucos minutos. Detalhes
em *Writing limits without flooding the screen* de
[docs/home-assistant.md](../home-assistant.md).

Para um console da integração oficial da Nintendo vale o mesmo, com uma
**tolerância de 1 minuto**: o uso dele e o total compartilhado se atualizam em
segundos diferentes. Além disso, quando o alvo é calculado a partir de dois
sensores, ele pode saltar por alguns milissegundos (60 → 69 → 60) enquanto um
deles se atualiza; exija que fique **estável por ~10 s** antes de escrever.

---

## Testado com

**Precisa de um CFW (Atmosphère).**

| Firmware | Atmosphere | Estado |
|--|--|--|
| 20.3.0 | 1.9.4 | ✅ Funciona |
| 21.1.0 | 1.10.1 (emuMMC) | ✅ Funciona (verificado com este fork, 2.6.1-rs4b, com o menu do Ultrahand 2.6.4 de [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay): tela de bloqueio, PIN de administrador, modo repouso, tempo extra e a ponte do Home Assistant) |
| 21.2.0 | 1.10.2 | ✅ Funciona |
| 21.2.0 | 1.12.1 | ✅ Funciona |
| 23.0.1 | 1.12.1 | ✅ Funciona |

Só o 21.1.0 foi testado com este fork; as outras linhas vêm da tabela do
projeto original (veja o [Changelog](../../Changelog.md)).

Vinculado com:
- libnx 4.12.0-1
- libultrahand do fork [rachosol/libultrahand](https://github.com/rachosol/libultrahand) (branch `rachosol/parental-lock`, Ultrahand 2.6.4 mais o pedido de bloqueio)

---

## Arquitetura e tecnologias

- **Linguagem:** C++20 sobre libnx, compilado com devkitPro devkitA64.
- **Sysmodule** (`sysmodule/`, title ID `4200000000003103`): backend residente
  que monitora o uso dos jogos, aplica as regras de jogo e guarda configurações
  e histórico em `/config/parental_control/` (`settings.bin`, `sessions.bin`,
  veja [docs/database-binary-format.md](../database-binary-format.md)).
- **Overlay** (`overlay/`): overlay Tesla/Ultrahand para informação e
  configuração, vinculado à libultrahand (submódulo
  [`libultrahand/`](../../libultrahand/)). Nunca lê o banco de dados: conversa
  com o sysmodule pelo serviço IPC `pctrl`.
- **Ponte MQTT** (`sysmodule/source/bridge/`): opcional, roda em uma thread
  própria do sysmodule, desativada por padrão.
- **Monitor de repouso** (`sysmodule/source/sleep_watcher.cpp`): thread de
  gerenciamento de energia que encerra a pausa temporária.
- **Tela de bloqueio:** o sysmodule cria
  `sdmc:/config/parental_control/lock.request`; o menu do Ultrahand modificado
  abre `parental_control.ovl --lock`.

A lista de comandos IPC é duplicada em `sysmodule/source/ipc/Command.hpp` e
`overlay/src/Command.hpp`; os dois enums devem ser idênticos. Este fork
acrescenta no final:

| Valor | Comando | Argumento / resposta |
|--|--|--|
| 38 | `SetTemporaryPause` | `u8`: 1 inicia a pausa, 0 encerra. Falha se a pausa não estiver disponível |
| 39 | `GetTemporaryPauseStatus` | Resposta `u32`: bit 0 = em pausa, bit 1 = pausa disponível |
| 40 | `GetParentalLockState` | Resposta `u32`: bit 0 = tela de bloqueio ativa, bit 1 = fora da janela de jogo |
| 41 | `RequestSleep` | Coloca o console em repouso, como um toque curto em POWER. Falha se não for possível |

---

## Compilar a partir do código-fonte

Requisitos: Linux com a toolchain devkitPro **devkitA64** e a **libnx**, e
Python 3 para empacotar. Os testes unitários no host só precisam de um
compilador C++20.

    git clone --recurse-submodules https://github.com/rachosol/NSParentalControl.git
    cd NSParentalControl
    bash scripts/setup-toolchain.sh     # Debian/Ubuntu: dkp-pacman + switch-dev
    export DEVKITPRO=/opt/devkitpro
    export PATH="$PATH:/opt/devkitpro/bin"

    make -C tests              # testes unitários no host
    make -C tests switch       # verificação de compilação cruzada para o Switch
    make -C sysmodule          # -> sysmodule/out.nosync/exefs.nsp
    make -C overlay            # -> overlay/parental_control.ovl
    python3 scripts/package.py # -> dist/NSParentalControl-<version>-HA.zip

> **Nota de rede:** `devkitpro.org` é protegido pelo Cloudflare e bloqueia IPs
> de saída de datacenters / nuvem (HTTP 403). Rode o script de instalação a
> partir de uma conexão comum (residencial / escritório). Passos manuais:
> [wiki do devkitPro pacman](https://devkitpro.org/wiki/devkitPro_pacman).

O pacote nunca contém o `bridge.json` real, então uma atualização não consegue
sobrescrever uma configuração existente do Home Assistant.

**CI:** [`.github/workflows/build.yml`](../../.github/workflows/build.yml) roda
a cada push, em pull requests e sob demanda no contêiner
`devkitpro/devkita64`: testes, sysmodule, overlay e pacote, enviados como o
artefato `nsparentalcontrol`. Processo de release e regras de documentação:
[docs/MAINTAINING.md](../MAINTAINING.md).

---

## Autor e licença

Fork mantido por **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Projeto original: [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl)
de @TristanIsrael ([próximos recursos](https://github.com/users/TristanIsrael/projects/6/views/1)).

Créditos:
- @TristanIsrael pelo [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) original.
- @duducs9 pela ponte MQTT do Home Assistant ([PR #82](https://github.com/TristanIsrael/NSParentalControl/pull/82)) na qual este fork se baseia.
- @SciresM pelo Atmosphère.
- @WerWolv pela [biblioteca Tesla](https://github.com/WerWolv/libtesla).
- @ppkantorski pelo [Ultrahand Overlay](https://github.com/ppkantorski/Ultrahand-Overlay).
- @tallbl0nde pelo servidor IPC (do TriPlayer).
- @[M3c4tr0x](https://github.com/M3c4tr0x) por correções e melhorias.
- **Brad Conte** pelas implementações de AES e SHA256 ([GitHub](https://github.com/B-Con/crypto-algorithms)) - sem licença.

Bibliotecas vinculadas ou código reutilizado: Tesla, libNX, libultrahand, AES
e SHA256 de Brad Conte. Referência: https://github.com/switchbrew/switch-examples/tree/master

O código-fonte e os binários estão sob a [licença GPL v3](../../LICENSE)
([texto](https://www.gnu.org/licenses/old-licenses/gpl-3.0.en.html)).

Você pode:
- usá-lo livremente,
- modificá-lo.

Você deve:
- compartilhar suas alterações com commits neste repositório ou no seu próprio fork.
- dar crédito ao projeto original nos seus forks.

Não é permitido:
- fechar o código-fonte,
- vender o produto,
- reutilizar o código-fonte em um produto comercial.
