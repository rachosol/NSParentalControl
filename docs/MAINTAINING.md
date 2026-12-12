# Maintaining this fork

Notes for the maintainer of `rachosol/NSParentalControl`. Code rules (IPC,
play rules, storage, i18n) are in [`AGENTS.md`](../AGENTS.md).

## Releasing

1. **Version name:** upstream version plus a fork suffix, `x.y.z-rsN`
   (e.g. `2.6.1-rs3`); the tag is `vx.y.z-rsN`. Set the same value in
   `APP_VERSION` of `sysmodule/Makefile` and `overlay/Makefile` and in the
   `version` field of `sysmodule/toolbox.json`.
2. **IPC changes:** new commands are appended at the **end** of the `Command`
   enum, identically in `sysmodule/source/ipc/Command.hpp` and
   `overlay/src/Command.hpp` (never insert or renumber), with the handler in
   `sysmodule/source/service.{h,cpp}`, the client helper in
   `overlay/src/helpers/ipc_helpers.{h,cpp}` and the contract test in
   `tests/command_test.cpp`. Because of this, the sysmodule and the overlay are
   always released and installed **from the same package**.
3. **Build in GitHub Actions** of the fork (Build workflow, see below). Use the
   `nsparentalcontrol` artifact of the commit being released and note the
   commit and the run ID; do not publish local builds.
4. **Assets:**
   - `NSParentalControl-x.y.z-rsN-HA.zip` (from the artifact; produced by
     `scripts/package.py`);
   - `ovlmenu.ovl`, the Ultrahand menu built from
     [rachosol/Ultrahand-Overlay](https://github.com/rachosol/Ultrahand-Overlay)
     with the patched libultrahand, needed for the lock screen;
   - `SHA256SUMS.txt` with the hashes of the zip, `exefs.nsp`,
     `parental_control.ovl` and `ovlmenu.ovl`.
5. **Changelog:** add a `## Release x.y.z-rsN (rachosol fork)` entry in
   [`Changelog.md`](../Changelog.md) with the changes and a `### Tested with`
   table (firmware, Atmosphère, state), stating which firmwares were not tested
   with this fork, and the link to the release.
6. **README:** update the release link and version in `Readme.md` and in both
   translations (see below).
7. **Release notes** (`gh release create vx.y.z-rsN ...`): which commit and run
   built it, the assets table with install paths (sysmodule and overlay
   together, `ovlmenu.ovl` optional and never followed by "Update Ultrahand"),
   the short SHA-256 values, the **Tested with** table and the libultrahand
   reference ([rachosol/libultrahand](https://github.com/rachosol/libultrahand),
   branch and Ultrahand version).
   Write them in **all three languages**: English first, then `## Español`
   and `## Português (Brasil)` with the full text (not a summary), separated
   by `---`, like the README. Documentation-only releases follow the same rule.
8. **Verify:** download the published assets and check them with
   `sha256sum -c SHA256SUMS.txt`; the hashes must match the CI artifact.

## Updating the README

- **Languages:** `Readme.md` (English) is the source. `docs/i18n/README.es.md`
  (Spanish) and `docs/i18n/README.pt-BR.md` (Brazilian Portuguese) are full
  translations with the same structure, order and tables, updated **in the same
  commit** as the English file. Code identifiers, file paths, config keys, MQTT
  topics and entity IDs are never translated; anchor links must match the
  translated headings.
- **Adding a language:** create `docs/i18n/README.<lang>.md` and add it to the
  language switcher of `Readme.md` and of every existing translation.
- **Badges** (in this order): Platform, Atmosphère, Firmware, Home Assistant
  MQTT, License, Latest Release, Build. Latest Release and Build are automatic
  (shields.io reads GitHub). Platform, Atmosphère, Firmware, Home Assistant and
  License are static: the Atmosphère and Firmware badges must match the
  **Tested With** table and change only after testing on a console.
- **Keep in sync:** the Tested With table, the release link and the Changelog
  entry of the same version.
- **Never** write credentials, tokens, real hosts or IP addresses; use
  placeholders such as `<broker-ipv4>` and `<random-token>`.
- Keep the upstream attribution and credits (@TristanIsrael, @duducs9's
  PR #82, the other credits) and the license links.
- Check every relative link and image from the repository root and from
  `docs/i18n/` (translations use `../../` for root files and `../` for `docs/`).
  `Readme.md` keeps this exact case: links to it must not use `README.md`.

## Continuous integration

[`.github/workflows/build.yml`](../.github/workflows/build.yml) (**Build**)
runs on every push to any branch, on pull requests and on demand
(`workflow_dispatch`), in the `devkitpro/devkita64:latest` container, with the
submodules checked out recursively:

1. toolchain report;
2. host unit tests (`make -C tests`);
3. Switch cross-compile check (`make -C tests switch`);
4. sysmodule (`make -C sysmodule`) and overlay (`make -C overlay`);
5. release package (`python3 scripts/package.py`);
6. upload of `dist/` as the **`nsparentalcontrol`** artifact (zip package and
   the unzipped tree).

It does not create releases: publishing is manual (see [Releasing](#releasing)).
