# Contributing to Lcd2004

Thanks for wanting to contribute! Bug reports, example fixes, documentation improvements and code changes are all welcome.

## Getting started

1. Fork the repository.
2. Clone your fork: `git clone https://github.com/your-username/Lcd2004.git`
3. Create a branch: `git checkout -b feature/your-feature`

## Repository layout

- `src/` — header-only library: `Lcd2004.h`, `Lcd2004xs.h`, `Lcd2004ru.h`, `Lcd2004gfx.h`.
- `examples/` — sketches grouped by feature: `core/`, `custom/`, `russian/`, `gfx/`.
- `docs/` — documentation source for the Zensical site.
- `zensical.toml` — site navigation, theme and plugins.
- `library.json`, `library.properties` — PlatformIO and Arduino Library Manager metadata.
- `.github/workflows/` — example builds and strict documentation builds.

## Development

- Keep changes consistent with the existing C++ style: headers in `src/`, `#define`/`#ifdef` compile-time configuration, and no extra dependencies for the core classes.
- Make compile-time macros work before the first include and interact cleanly with `LCD_NO_I2C`, `LCD_LOW_MEM`, `LCD_USE_BUFFER`, `LCD_VIRTUAL_SLOTS`, `LCD_PROGMEM_CHARS`, `LCD_MAX_RESOLUTION` and `LCD_GFX_LARGE`.
- Keep the public API backwards compatible unless a breaking change is clearly described and justified.
- Update the relevant documentation page and, when appropriate, examples for changed public behavior.
- If you change the version, update both `library.json` and `library.properties`.

## Testing

Compile affected examples with Arduino CLI or PlatformIO for at least one AVR board before opening a pull request. CI compiles all examples for `arduino:avr:uno`, `arduino:avr:nano` and `arduino:avr:mega`; `Lcd2004gfx` examples also need GyverGFX.

For the repository's PlatformIO environment:

```bash
pio run -e uno
```

Test on real hardware if your change affects electrical timing, I2C behavior, CGRAM handling or memory usage, and mention the board, display size and connection in the pull request.

## Documentation

The site is built with [Zensical](https://zensical.org/). Write Markdown under `docs/`, keep `zensical.toml` navigation in sync when adding, renaming or removing pages, and build locally:

```bash
zensical build --clean --strict
zensical serve
```

CI runs the strict build, so warnings and broken links or anchors fail the check. Documentation is organized as Getting Started pages and task-oriented Guides; when a feature changes, update the guide that explains how to use it and any examples that demonstrate it.

## Pull requests and bug reports

- Keep each pull request focused on one change, describe what changed and why, link related issues, and fill out the PR template.
- Mention hardware testing: board, display size and connection.
- For bugs, use the GitHub issue form and include the library version (or commit hash), board/MCU, Arduino IDE or PlatformIO version, connection type, display size, class used, compile-time macros, a minimal sketch and expected/actual behavior. Mention whether a bundled example reproduces the problem.

By contributing, you agree that your contributions will be licensed under the [MIT License](LICENSE).
