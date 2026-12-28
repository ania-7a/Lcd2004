---
title: Troubleshooting
description: First checks for blank displays, garbled text and I2C problems, plus links to feature-specific help.
icon: lucide/life-buoy
tags:
  - Guide
  - Core
  - I2C
---

# Troubleshooting

Most problems are electrical or a mismatch between the sketch and the wiring. Check these first:

1. **Contrast:** turn the `V0` potentiometer or the backpack trim pot through its range. See [Power, contrast and backlight](power.md#contrast).
2. **Ground and power:** display, backpack and controller share a ground, and the supply matches the module. See [Power](power.md).
3. **Constructor mode:** 4-bit takes `RS, E, D4..D7`; 8-bit takes `RS, E, D0..D7`; I2C takes `addr, cols, rows`. See [Wiring parallel](wiring-parallel.md) or [Wiring I2C](wiring-i2c.md).
4. **Initialization:** `lcd.init()` runs once in `setup()`. On I2C, `Wire.begin()` must run before it.

## Display is blank, garbled or shifted

| Symptom | Check |
| :--- | :--- |
| Backlight on, no characters | Contrast setting and `V0` wiring. |
| Random blocks or gibberish | Common ground, loose wires, wrong constructor mode or data pin order. |
| Text wraps or positions incorrectly | Pass the real `columns` and `rows` to the constructor. |
| Display turns off unexpectedly | `LCD_LOW_MEM` skips automatic backlight setup; call `setBacklight(true)` yourself. |

## I2C backpack does not respond

- Confirm `SDA`/`SCL` are on the board's I2C pins and `Wire.begin()` runs before `lcd.init()`.
- Scan the bus and check the address (`0x27` or `0x3F` are common), including the backpack solder jumpers. The scanner sketch is in [Wiring I2C](wiring-i2c.md#finding-the-address).
- Make sure `LCD_NO_I2C` is not defined, otherwise the I2C constructor does not exist. See [Build flags](../guides/build-flags.md#without-i2c).

## Feature-specific problems

| Problem | Where to look |
| :--- | :--- |
| Glyph pixels are transposed, mirrored or missing | [Custom glyph bitmaps](../guides/glyph-bitmaps.md#bitmap-format) |
| A glyph changes other cells or slots stop working | [Virtual glyphs](../guides/virtual-glyphs.md#caveats) and [Glyph slots](../guides/glyph-slots.md) |
| Russian text is wrong or `Ё`/`ё` missing | [Cyrillic and UTF-8](../guides/cyrillic.md#supported-characters) |
| Graphics are missing, clipped or only partly drawn | [Graphics setup](../guides/graphics-setup.md), [canvas](../guides/graphics-canvas.md) and [drawing](../guides/graphics-drawing.md#limitations) |
| Compile errors or a macro has no effect | [Build flags](../guides/build-flags.md) |
| Sketch runs out of RAM or flash | [Memory recipes](../guides/memory-recipes.md) |

## Reporting a bug

Open an issue on [GitHub](https://github.com/ania-7a/Lcd2004/issues) with the library version or commit hash, board/MCU, Arduino IDE or PlatformIO version, connection type, display size, class and compile-time macros, a minimal sketch or example name, and the expected and actual result.
