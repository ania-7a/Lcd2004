---
title: Memory for Cyrillic text
description: Measured flash and RAM totals for Lcd2004ru with and without PROGMEM glyph storage.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
  - Cyrillic
---

# Memory for Cyrillic text

Measured with a 4-bit 20×4 sketch that initializes the display and prints a short Russian string. `Lcd2004ru` forces at least 43 virtual slots.

| Configuration | Flash | RAM |
| :--- | ---: | ---: |
| Default glyph copy, `LCD_NO_I2C` | 3,894 B | 351 B |
| `LCD_PROGMEM_CHARS`, `LCD_NO_I2C` | 3,804 B | 136 B |
| Default glyph copy, I2C enabled | 5,748 B | 533 B |
| `LCD_PROGMEM_CHARS`, I2C enabled | 5,658 B | 318 B |

`LCD_PROGMEM_CHARS` saves **215 B of RAM** (43 glyphs × 5 bytes) because `init()` no longer copies the built-in Cyrillic table into `bitmap_`. It also removes the copy loop, which slightly reduces flash in this sketch.

If you need extra custom glyphs on `Lcd2004ru`, increasing `LCD_VIRTUAL_SLOTS` beyond the default 43 adds 5 bytes per slot. See [Cyrillic glyphs and storage](cyrillic-custom.md) for setup and [Glyph slots and storage](glyph-slots.md) for sizing.
