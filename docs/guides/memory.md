---
title: Memory overview
description: How Lcd2004 memory figures are measured and where to read the numbers for each library layer.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
---

# Memory overview

Character LCDs are often paired with small AVR boards such as the ATmega328P, which has 2 KB of RAM and 32 KB of flash. Lcd2004 is header-only, but each layer adds tables and code. The pages below show what each layer costs in practice and how the compile-time options change the totals.

## How the numbers are measured

The measurements are totals for the whole sketch, including application code, the Arduino core and linked libraries. They were compiled for an **ATmega328P** (Arduino Uno) with PlatformIO (`platform = atmelavr`, `framework = arduino`) and GyverGFX 1.7.3 for graphics builds.

Absolute values change with board, core version, compiler flags and string literals, so compare configurations rather than treating a single number as fixed.

## Measurements by layer

| Page | What it covers |
| :--- | :--- |
| [Base driver](memory-base.md) | `Lcd2004` with every combination of `LCD_USE_BUFFER`, `LCD_NO_I2C` and `LCD_LOW_MEM`. |
| [Virtual glyphs](memory-glyphs.md) | `Lcd2004xs` slot counts, `LCD_PROGMEM_CHARS` and I2C overhead. |
| [Cyrillic text](memory-cyrillic.md) | `Lcd2004ru` with the default glyph copy and with `LCD_PROGMEM_CHARS`. |
| [Graphics](memory-graphics.md) | `Lcd2004gfx` on 16×2 and 20×4 displays in 2×2 and 2×3 modes, with a breakdown of RAM use. |
| [Practical recipes](memory-recipes.md) | Checklist for choosing options on tight builds. |
