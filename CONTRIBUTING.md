# Contributing to ESP.IoT.Display

Thanks for taking the time to look into contributing! Bug reports, feature
requests, board/display support, code, and translations — everything is
welcome.

The English documentation is the master; see [docs/en/README.md](docs/en/README.md)
for the user manual.

## Reporting bugs

Use the [bug report template](.github/ISSUE_TEMPLATE/bug_report.md). Please
include:

- Your board (PlatformIO env name, e.g. `heltec-wifi-kit-32-v3`).
- Firmware version (from `GET /api/info`).
- Reproduction steps.
- Serial monitor output (`pio device monitor -p <port> -b 115200`).
- A WebUI screenshot if the issue is visual.

## Suggesting features

Use the [feature request template](.github/ISSUE_TEMPLATE/feature_request.md).
Brief is fine — the use case matters more than the implementation idea.

## Development setup

Prerequisites:

- [PlatformIO Core](https://platformio.org/install) (CLI) or VSCode + PlatformIO IDE extension
- Python 3.11+
- (Windows, optional) MinGW or any host C++ compiler for native unit tests

Clone and build:

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
pio run -e ttgo-lora32        # or any of the 14 envs
```

Run native unit tests (host-side):

```bash
pio test -e native -v
```

Run integration tests against a connected board (read-only is safe):

```bash
cd test/integration
python -m venv .venv && source .venv/bin/activate     # Windows: .venv\Scripts\activate
pip install -r requirements.txt
ESP32_HOST=<your-board-ip> pytest -v -m "not destructive"
```

## Code style

- Use `clang-format` with the repo's `.clang-format` config:
  ```bash
  clang-format -i $(find src include test/test_native -name '*.cpp' -o -name '*.h')
  ```
- 4-space indentation, 100-column line limit, attached braces.
- Header guards via `#pragma once`.
- ArduinoJson 7 (use `JsonDocument`, not `StaticJsonDocument`/`DynamicJsonDocument`).

## Commit messages

Conventional Commits encouraged but not required:

- `feat:` new feature
- `fix:` bug fix
- `refactor:` code change without behavior change
- `docs:` documentation only
- `test:` adding/updating tests
- `ci:` CI config changes
- `chore:` build/tooling/meta

Subject line ≤ 70 characters. Body explains the *why*, not the *what*.

**Do not include `Co-Authored-By: Claude` or AI-attribution trailers.**

## Pull request process

1. Fork the repo and create a feature branch from `main`.
2. Make focused changes; one PR per feature.
3. Update `CHANGELOG.md` under `## [Unreleased]`.
4. Update documentation in `docs/en/` if you change behavior or add features.
   For other languages, either translate yourself OR open a tracking issue
   labelled `docs:translation-needed`.
5. Make sure CI is green (all 14 build envs + native tests + lint).
6. Open the PR using the [PR template](.github/pull_request_template.md).

## Adding a new board

1. Identify the pinout from the board's datasheet.
2. Add a new `[env:<name>]` block to `platformio.ini` with appropriate
   `DISPLAY_DRIVER_*`, `BOARD_*`, and `PIN_SDA`/`PIN_SCL` build flags.
3. If the board needs a special power-on sequence (Vext, RST pulse), add a
   `BOARD_*` macro and corresponding `#if defined(BOARD_*)` block at the top
   of `DisplayEngine::begin()` in `include/display_engine.h`.
4. Add the new env to the matrix in `.github/workflows/ci.yml`.
5. Add the row to the README hardware table and to `docs/en/installation.md`.
   Translating to other languages is encouraged but not required.
6. If you have the hardware, test! Add a note in the PR.

## Adding a new display driver

1. Find the U8g2 class name from the [U8g2 setup wiki](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp).
2. Add a `#elif defined(DISPLAY_DRIVER_<NAME>)` block in
   `include/display_engine.h` with the class, width, height, driver name,
   and (if SPI) `#define DISPLAY_BUS_SPI`.
3. Add a corresponding env to `platformio.ini`.
4. Document it in `docs/en/installation.md` and the README.

## Adding a translation

1. Pick a language code (e.g. `ja` for Japanese).
2. Copy `docs/en/` to `docs/<code>/`.
3. Translate each of the 6 files. Keep code blocks, commands, JSON, file
   paths, and URLs verbatim.
4. Update the language switcher table in every `docs/<lang>/README.md` —
   add a row for your new language.
5. Update the language switcher in the master `README.md`.
6. Open a PR.

## For maintainers — Cutting a release

1. Make sure `main` is up-to-date and CI is green.
2. Run integration tests against actual hardware:
   ```
   ESP32_HOST=<test-board-ip> pytest test/integration/ -v
   ```
3. Verify all 14 builds locally:
   ```
   for env in $(awk -F'[][]' '/^\[env:/{print $2}' platformio.ini | sed 's/env://'); do
     pio run -e $env || echo "FAILED: $env"
   done
   ```
4. Move the `## [Unreleased]` block in `CHANGELOG.md` to the new version.
   Add the date. Categorise entries: Added / Changed / Deprecated / Removed
   / Fixed / Security.
5. Commit: `chore: release vX.Y.Z`.
6. Tag: `git tag vX.Y.Z && git push --tags`.
7. Wait for `release.yml` to finish — verify the GitHub Release was created
   on GitHub. The workflow auto-generates release notes from commits since
   the previous tag. Source tarball and zip are auto-attached by GitHub.
8. (optional) Announce on the iobroker forum, Reddit r/esp32, etc.
