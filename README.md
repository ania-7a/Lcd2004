# Lcd2004

[![PlatformIO Registry](https://badges.registry.platformio.org/packages/ania-7a/library/Lcd2004.svg)](https://registry.platformio.org/libraries/ania-7a/Lcd2004)
[![Arduino Library Manager](https://www.ardu-badge.com/badge/Lcd2004.svg)](https://www.ardu-badge.com/Lcd2004)
[![GitHub License](https://img.shields.io/github/license/ania-7a/Lcd2004)](https://github.com/ania-7a/Lcd2004/blob/main/LICENSE)
[![GitHub Downloads (all assets, latest release)](https://img.shields.io/github/downloads/ania-7a/Lcd2004/latest/total)](https://github.com/ania-7a/Lcd2004/releases/latest)
![GitHub last commit](https://img.shields.io/github/last-commit/ania-7a/Lcd2004)
![GitHub code size in bytes](https://img.shields.io/github/languages/code-size/ania-7a/Lcd2004)
[![Build Examples](https://github.com/ania-7a/Lcd2004/actions/workflows/build.yml/badge.svg)](https://github.com/ania-7a/Lcd2004/actions/workflows/build.yml)
[![Documentation](https://github.com/ania-7a/Lcd2004/actions/workflows/docs.yml/badge.svg)](https://ania-7a.github.io/Lcd2004/)

A clean, lightweight header-only library for HD44780-compatible character LCDs: parallel and I2C wiring, virtual custom glyphs, UTF-8 Cyrillic text and monochrome graphics. Full documentation is at [ania-7a.github.io/Lcd2004](https://ania-7a.github.io/Lcd2004/).

## Installation

**PlatformIO** — add to `platformio.ini`:

```ini
lib_deps = ania-7a/Lcd2004
```

For graphics (`Lcd2004gfx.h`) also install GyverGFX:

```ini
lib_deps =
    ania-7a/Lcd2004
    gyverlibs/GyverGFX
```

**Arduino IDE** — search for `Lcd2004` in *Sketch → Include Library → Manage Libraries...*, or download the archive from the [latest release](https://github.com/ania-7a/Lcd2004/releases/latest) and use *Sketch → Include Library → Add .ZIP Library...*. `Lcd2004gfx.h` additionally needs **GyverGFX** from the Library Manager.

## Hello, world!

4-bit parallel wiring:

```cpp
#include <Lcd2004.h>

// RS, E, D4, D5, D6, D7, cols, rows
Lcd2004 lcd(12, 11, 5, 4, 3, 2, 20, 4);

void setup() {
    lcd.init();
    lcd.println("Hello, world!");
}

void loop() {}
```

I2C backpack: call `Wire.begin()` before `lcd.init()` and pass the PCF8574 address instead of pins:

```cpp
#include <Wire.h>
#include <Lcd2004.h>

Lcd2004 lcd(0x27, 20, 4);

void setup() {
    Wire.begin();
    lcd.init();
    lcd.println("Hello, world!");
}

void loop() {}
```

## Привет, мир! (Russian "Hello, world!")

Cyrillic and UTF-8 support live in `Lcd2004ru`, which builds on `Lcd2004xs`:

```cpp
#include <Lcd2004ru.h>

Lcd2004ru lcd(12, 11, 5, 4, 3, 2, 20, 4);

void setup() {
    lcd.init();
    lcd.println("Привет, мир!");
}

void loop() {}
```

For I2C, use `Lcd2004ru lcd(0x27, 20, 4);`, include `<Wire.h>` and call `Wire.begin()` before `lcd.init()`. UTF-8 `Lcd2004ru::init()` takes no font argument. Define `LCD_PROGMEM_CHARS` before the include to keep the built-in glyph table in flash and save 215 bytes of RAM.

## Lcd2004xs — virtual glyph slots

The HD44780 has only **8 CGRAM slots** for user-defined characters. `Lcd2004xs` lifts that limit with a virtual glyph table:

- A virtual table controlled by `LCD_VIRTUAL_SLOTS` (16 slots by default; use a multiple of 8 below 255)
- A small LRU cache maps virtual codes onto the 8 hardware slots on demand
- Each registered glyph is stored once in RAM and rotated into hardware only when written

```cpp
#include <Wire.h>
#include <Lcd2004xs.h>

Lcd2004xs lcd(0x27, 16, 2);

void setup() {
    Wire.begin(); // for I2C
    lcd.init();
    // lcd.saveCustomChar(code, symbol);
    // lcd.write(lcd.loadVirtualChar(code));
}
```

`Lcd2004ru` is a UTF-8 layer on top of `Lcd2004xs`. Use `Lcd2004xs` directly when you want the extra slots without the Cyrillic support. Set `LCD_VIRTUAL_SLOTS` before including the header to change the default 16 slots; keep it a multiple of 8 (16, 24, 32, 48, 64) and below 255 because the registration bitmap is sized with integer division.

## Graphics

`Lcd2004gfx` provides a 1-bit framebuffer and the GyverGFX drawing API on top of `Lcd2004xs`:

```cpp
#include <Lcd2004gfx.h>

Lcd2004gfx lcd(12, 11, 5, 4, 3, 2, 20, 4);

void setup() {
    lcd.init();
    lcd.clear();
    lcd.line(0, 0, 39, 7);
    lcd.update();
}

void loop() {}
```

Each character cell is 2×2 pixels (canvas 40×8 on a 20×4 display), or 2×3 with `LCD_GFX_LARGE` (40×12). Set `LCD_MAX_RESOLUTION` to `cols * rows` before the include for displays smaller than 20×4.

## Configuration macros

All tuning is compile-time via `#define`. Define them **before** including the headers.

| Macro | Default | Effect |
| :--- | :--- | :--- |
| `LCD_NO_I2C` | off | Removes `Wire`, I2C state and the I2C constructor. Saves about 1.8 KB flash and 182 B RAM on ATmega328P. |
| `LCD_LOW_MEM` | off | Base `Lcd2004` only: removes display/cursor state, `setOn()`, `setCursor()`, `saveCustomChar()`, control-character handling and auto-wrap. `setBacklight()` stays, but `init()` no longer turns the backlight on. Incompatible with `Lcd2004xs`, `Lcd2004ru` and `Lcd2004gfx`. |
| `LCD_USE_BUFFER` | off | Adds a 104-byte shadow buffer, a position byte and `flush()`. Costs 105 B RAM; avoid with dynamic virtual glyphs. |
| `LCD_VIRTUAL_SLOTS` | `16` in `Lcd2004xs` | Number of virtual glyph slots. Use a multiple of 8 below 255. `Lcd2004ru` forces at least 43; `Lcd2004gfx` sets 15 or 63 itself. |
| `LCD_PROGMEM_CHARS` | undefined | Stores glyph bitmaps in `PROGMEM` instead of RAM. In `Lcd2004xs` it expands to a user array name; in `Lcd2004ru` it uses the built-in Cyrillic table and saves 215 B RAM. |
| `LCD_MAX_RESOLUTION` | `20 * 4` | Cell capacity used to size the `Lcd2004gfx` framebuffer. Set to `cols * rows`, preferably a multiple of 8. |
| `LCD_GFX_LARGE` | off | In `Lcd2004gfx`: 2×3 pixels per cell and 63 virtual patterns instead of 2×2 and 15. Costs about 254–266 B extra RAM. |

## Flash and RAM footprint

Measured on ATmega328P (Arduino Uno), 4-bit 20×4 hello-world sketch, PlatformIO (`platform = atmelavr`):

```cpp
#include <Arduino.h>

// #define LCD_USE_BUFFER
// #define LCD_NO_I2C
// #define LCD_LOW_MEM
#include <Lcd2004.h>

Lcd2004 lcd(9, 8, 7, 6, 5, 4, 20, 4);

void setup() {
    lcd.init();
    lcd.print("Hello, world!");
#ifdef LCD_USE_BUFFER
    lcd.flush();
#endif
}

void loop() {}
```

| `LCD_USE_BUFFER` | `LCD_NO_I2C` | `LCD_LOW_MEM` | Flash | RAM |
| :---: | :---: | :---: | ---: | ---: |
| off | off | off | 4,580 B | 256 B |
| on | off | off | 4,744 B | 361 B |
| off | on | off | 2,726 B | 74 B |
| on | on | off | 2,890 B | 179 B |
| off | off | on | 4,098 B | 251 B |
| on | off | on | 4,272 B | 356 B |
| off | on | on | 2,336 B | 69 B |
| on | on | on | 2,510 B | 174 B |

The leanest build (`LCD_LOW_MEM` + `LCD_NO_I2C`) is **2,336 B flash / 69 B RAM**; with buffering it is **2,510 B / 174 B**. More figures for virtual glyphs, Cyrillic and graphics are in the [documentation](https://ania-7a.github.io/Lcd2004/guides/memory/).

## License

MIT. See [LICENSE](LICENSE).

## Contributing

Contributions are welcome — see [CONTRIBUTING.md](CONTRIBUTING.md). If this library saved you some time, a ⭐ on [GitHub](https://github.com/ania-7a/Lcd2004) is appreciated.

## Feedback

If you find a bug, create an [Issue](https://github.com/ania-7a/Lcd2004/issues). Please include:

- library version or commit hash
- board/MCU
- Arduino IDE or PlatformIO version
- connection type (I2C or parallel) and display size (for example 16×2, 20×4)
- library class and compile-time macros in use
- a minimal sketch or the name of a bundled example that reproduces the problem
- expected and actual behavior
