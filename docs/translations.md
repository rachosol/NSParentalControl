# Translations

This document describes the translation mechanism of the two components and how to extend it.

## Scope

Only the strings that reach the user are translated:

- **Overlay**: every string rendered on screen (frame titles and subtitles, list items, category headers, toggles, drawn hints and error messages).
- **Sysmodule**: every string sent in Ultrahand notifications (the attention title, the "monitoring started" message, the remaining-time messages and their time units, the "game not allowed" message, and the extra time request/grant/dismiss messages).

What is **not** translated: log messages, debug/error sentinels (`Err#...`, `ERR#...`), IPC names, setting keys, and file names.

Supported languages (since 2.6.1-rs2, rachosol fork): every language of the console. **English** (source and fallback), **French**, **Simplified Chinese**, **Traditional Chinese**, **Spanish**, **German**, **Italian**, **Portuguese**, **Dutch**, **Russian**, **Japanese** and **Korean**.

The translations added in 2.6.1-rs2 (all but French and Simplified Chinese) were written for the fork and have not been reviewed by native speakers yet: corrections are welcome in `tools/i18n/translations.json`.

## Language detection

The language is the one configured on the console, read with the SET service:

```cpp
setInitialize();
i18n::detectSystemLanguage();
setExit();
```

- `setGetSystemLanguage()` returns the console `LanguageCode`;
- `setMakeLanguage()` converts it to the `SetLanguage` enum;
- every console language selects its table; the regional variants use the table of their language:

| Console language (`SetLanguage_*`) | Table |
|---|---|
| `ENUS`, `ENGB` | English (source, no table) |
| `FR`, `FRCA` | French |
| `ZHCN`, `ZHHANS` | Simplified Chinese |
| `ZHTW`, `ZHHANT` | Traditional Chinese |
| `ES`, `ES419` | Spanish |
| `PT`, `PTBR` | Portuguese (European wording) |
| `DE`, `IT`, `NL`, `RU`, `JA`, `KO` | German, Italian, Dutch, Russian, Japanese, Korean |

- an unknown language (or an error) falls back to English.

Detection happens once at startup:

- **Sysmodule**: in `main()`, before the IPC service and the monitor threads start (see `sysmodule/source/main.cpp`). To apply a console language change to the notifications, the sysmodule must be restarted.
- **Overlay**: in `main()`, each time the overlay is opened (see `overlay/src/main.cpp`). No restart is needed on the overlay side.

On the host (unit tests, no `__SWITCH__`), `detectSystemLanguage()` always falls back to English and the tests switch the language explicitly with `setLanguage()`.

## Mechanism

Each component has its own translation module in its own `i18n/` directory (the two builds do not share sources — same convention as the duplicated IPC command enum):

| Component | Header | Implementation |
|-----------|--------|----------------|
| Sysmodule | `sysmodule/source/i18n/i18n.h` | `sysmodule/source/i18n/i18n.cpp` |
| Overlay   | `overlay/src/i18n/i18n.h`      | `overlay/src/i18n/i18n.cpp`      |

Both modules expose the same API in the namespace `alefbet::pctrl::i18n`:

- `enum class Language { English, French, ChineseSimplified, Spanish, German, Italian, Portuguese, Dutch, Russian, Japanese, Korean, ChineseTraditional }`
- `Language current()` — the active language.
- `void setLanguage(Language)` — override the language (used by the host tests).
- `void detectSystemLanguage()` — read the console language (SET service, target only).
- `const char* tr(const char* sourceText)` — the string in the active language. The argument is the **English source text**; it is returned unchanged when no translation exists.
- `std::string trf(const char* sourceTemplate, const std::string& value)` — like `tr`, but replaces the single `%s` placeholder of the translated template (e.g. the remaining-time notification: `"%s left"` / `"Il reste %s"`). Named `trf` (and not `format`) to avoid clashing with `std::format`.

### Translation tables (one file per language, generated)

English is the source language: it has **no table**, the English strings live in the call sites themselves. Every other language has its own table file in the same `i18n/` directory (`i18n_<code>.cpp`, a `std::unordered_map<std::string, const char*>` from the English source text to the translated text), for example `i18n_fr.cpp` (`french()`), `i18n_es.cpp` (`spanish()`) or `i18n_zh_hant.cpp` (`chineseTraditional()`).

Since 2.6.1-rs2 the tables are **generated**: the only source is `tools/i18n/translations.json`, with one entry per English string and one value per language, separately for the overlay and the sysmodule. Run `python3 tools/i18n/generate.py` after changing it; the script refuses to write anything while a translation is missing, and `--check` reports the files that are out of date. Do not edit the `i18n_<code>.cpp` files by hand.

`tr()` looks the source text up in the active language's table and falls back to the source text itself when the language has no table (English) or the entry is missing (a stale or missing translation therefore degrades to English, never to an empty string). The tables are function-local statics, so they are initialized on first use (after the heap is up on the target). The SET-service call is isolated in `detectSystemLanguage()` behind `#ifdef __SWITCH__`, which keeps the module host-compilable and unit-testable.

### Time units

Durations are formatted from the `"h"` / `"mn"` source strings:

- **Sysmodule** (`i18n::formatDuration`, used by the notifications): English `"2h 30mn"`, French `"2h 30 min"`, Japanese `"2時間 30分"`. The minutes unit carries its leading space in the table when the language needs one (`" min"`).
- **Overlay** (usage values, history, setup-limits): the panels insert their own spacing around the unit strings (`"mn"` / `"min"`).

## Temporary pause strings

The overlay strings added for the temporary pause in 2.6.1-rs1 (rachosol fork)
are translated like the others:

| English (source) | French | Simplified Chinese |
|---|---|---|
| `Pause until sleep` | `Pause jusqu'à la mise en veille` | `暂停至休眠` |
| `Paused` | `En pause` | `已暂停` |
| `Off` | `Désactivée` | `关闭` |

The Home Assistant entity name `Temporary pause` is part of the discovery
payload and stays in English on purpose, like the other entity names.

## Rules for contributors

- Every string that is rendered on screen (overlay) or sent in a notification (sysmodule) must go through `tr()` / `trf()` with the English source text; do not hardcode user-facing literals in the panels or in `NotificationsController` / `UltraHandInterface`.
- To add a translatable string: call `tr("English text")` at the call site, add the English text with one value per language to the component's section of `tools/i18n/translations.json`, and run `tools/i18n/generate.py`.
- To add a language: add it to `LANGUAGES` in `tools/i18n/generate.py` and to `translations.json`, extend the `Language` enum and the table declarations in both `i18n.h`, add its case to `tableFor()` and to the `detectSystemLanguage()` mapping in both `i18n.cpp`.
- Keep the Doxygen comments and this document in sync when the mechanism changes.

## Tests

- Host: `make -C tests` runs `i18n_test.cpp`, which checks the English/French strings, the fallback to the source text for untranslated strings, the `%s` substitution, the duration formatting, the host fallback of `detectSystemLanguage()`, and that every sysmodule table has exactly the keys of the French table.
- The overlay tables cannot be host-tested (the overlay needs the Tesla framework). The generator guarantees that every language has every string of `translations.json`; keep that file in sync with the `tr("...")` / `trf("...")` arguments used in `overlay/src`.
