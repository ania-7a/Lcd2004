---
title: Memory recipes for tight builds
description: Practical checklist for reducing flash and RAM with Lcd2004 compile-time options.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
---

# Memory recipes for tight builds

Use this checklist when a sketch approaches the flash or RAM limit of an AVR board. The options and their exact costs are explained in the linked pages.

- Use **`LCD_NO_I2C`** on parallel-wired displays; it is the single biggest saving after removing unused layers. See [Build flags](build-flags.md#without-i2c).
- On a 2 KB AVR part, combine `LCD_NO_I2C` with `LCD_LOW_MEM` on the base class to leave room for application code. Remember that `LCD_LOW_MEM` changes text behavior, so position lines manually. See [Low-memory mode](build-flags.md#low-memory-mode).
- On `Lcd2004xs` and `Lcd2004ru`, define **`LCD_PROGMEM_CHARS`** for fixed glyph sets. It moves bitmap data into flash, where large AVR parts have much more room. See [PROGMEM glyphs](progmem-glyphs.md).
- Keep **`LCD_VIRTUAL_SLOTS`** only as large as needed and always a multiple of 8. See [Glyph slots and storage](glyph-slots.md#choosing-a-slot-count).
- With `Lcd2004gfx`, avoid **`LCD_GFX_LARGE`** unless you need the third pixel row, and set **`LCD_MAX_RESOLUTION`** to your exact display size. See [Graphics canvas](graphics-canvas.md).
- Enable **`LCD_USE_BUFFER`** only when you actually need synchronized screen updates; it costs RAM and is unsafe with dynamic virtual glyphs. See [Buffered updates](buffered-updates.md#cost-and-caveats).
- Keep static strings in `F("...")` on AVR if RAM is tight; the library inherits Arduino's `Print`, so flash strings work without extra code.

For the measured totals behind these choices, start with the [memory overview](memory.md).
