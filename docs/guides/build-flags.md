---
title: Build flags
description: How compile-time macros work and how to build parallel-only or low-memory Lcd2004 sketches.
icon: lucide/sliders-horizontal
tags:
  - Guide
  - Core
  - Memory
---

# Build flags

Lcd2004 has no runtime configuration. Features are enabled or removed with preprocessor macros, which keeps unused code out of the binary.

## How macros work

Define a flag **before including the first Lcd2004 header**, either at the top of the sketch or as a build flag such as `-DLCD_NO_I2C`:

```cpp
#define LCD_NO_I2C
#include <Lcd2004.h>
```

Headers use `#pragma once`, so a `#define` placed after an include will not reconfigure classes that were already processed. If a switch seems to have no effect, check the order of lines in the sketch or the build flags.

## Without I2C

`LCD_NO_I2C` is for parallel-wired projects. It removes the I2C path, the I2C constructor and the `<Wire.h>` include, and pin writes become direct `digitalWrite()` calls:

```cpp
#define LCD_NO_I2C
#include <Lcd2004.h>

Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2);
```

Defining `LCD_NO_I2C` and still calling `Lcd2004 lcd(0x27, 16, 2);` is a compile error. On an ATmega328P this switch saves about **1.8 KB of flash** and **182 bytes of RAM**; see [Memory for the base driver](memory-base.md).

## Low-memory mode

`LCD_LOW_MEM` is for the base `Lcd2004` class when flash or RAM is tight:

```cpp
#define LCD_LOW_MEM
#include <Lcd2004.h>

Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2);

void setup() {
    lcd.init();
    lcd.setBacklight(true); // init() no longer enables it
    lcd.setPosition(0, 0);
    lcd.print("Hello");
}
```

It removes the display and cursor state plus `setOn()`, `setCursor()` and `saveCustomChar()`. Control characters (`\n`, `\r`, `\b`) are sent as raw data and automatic end-of-row wrapping is disabled, so position each line explicitly and keep it within `cols` characters. `setBacklight()` remains, but `init()` no longer turns the backlight on automatically.

`LCD_LOW_MEM` cannot be combined with `Lcd2004xs`, `Lcd2004ru` or `Lcd2004gfx`: compilation stops with `Can't use LCD_LOW_MEM with Lcd2004xs`.

## Where the other options live

Each feature guide owns its own switches:

- Screen buffering and `LCD_USE_BUFFER`: [Buffered updates](buffered-updates.md).
- Virtual slot count, `LCD_VIRTUAL_SLOTS` and storage: [Glyph slots](glyph-slots.md).
- Flash glyph tables and `LCD_PROGMEM_CHARS`: [PROGMEM glyphs](progmem-glyphs.md).
- Graphics canvas size and `LCD_GFX_LARGE`: [Graphics canvas](graphics-canvas.md).

## Combining flags

| Combination | Result |
| :--- | :--- |
| `LCD_NO_I2C` + `LCD_LOW_MEM` + `LCD_USE_BUFFER` | Allowed on `Lcd2004`; a small buffered parallel build. |
| `LCD_LOW_MEM` + `Lcd2004xs` / `Lcd2004ru` / `Lcd2004gfx` | Compile error. |
| `LCD_NO_I2C` + I2C constructor | Compile error; use a parallel constructor. |
| `LCD_USE_BUFFER` + dynamic virtual glyphs | Compiles, but buffered hardware slot numbers can go stale; applies to `Lcd2004xs` and `Lcd2004gfx`. See [Buffered updates](buffered-updates.md#cost-and-caveats). |
| `LCD_PROGMEM_CHARS` + `Lcd2004ru` | Uses the built-in Cyrillic table in flash; custom array names are overwritten. See [PROGMEM glyphs](progmem-glyphs.md#cyrillic-font-in-flash). |
| `LCD_GFX_LARGE` + `Lcd2004gfx` | Sets 2×3 cells and 63 virtual slots; do not define `LCD_VIRTUAL_SLOTS` yourself. See [Graphics canvas](graphics-canvas.md). |

The `LCD_CMD_*` values in `Lcd2004.h` are raw HD44780 command constants used internally by the driver.
