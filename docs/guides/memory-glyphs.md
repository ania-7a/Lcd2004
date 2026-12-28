---
title: Memory for virtual glyphs
description: Measured flash and RAM totals for Lcd2004xs with different LCD_VIRTUAL_SLOTS counts, PROGMEM glyphs and I2C.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
  - Custom characters
  - Virtual slots
---

# Memory for virtual glyphs

This measurement used a 4-bit 20×4 sketch that registers one glyph, loads it and writes it. The PROGMEM build stores one 80-byte table (16 glyphs) in flash.

| Configuration | Flash | RAM |
| :--- | ---: | ---: |
| 16 slots, `LCD_NO_I2C` | 3,088 B | 185 B |
| 32 slots, `LCD_NO_I2C` | 3,096 B | 267 B |
| 64 slots, `LCD_NO_I2C` | 3,100 B | 431 B |
| 16 slots + `LCD_PROGMEM_CHARS`, `LCD_NO_I2C` | 3,114 B | 105 B |
| 16 slots, I2C enabled | 4,942 B | 367 B |

What the table shows:

- RAM growth between slot counts matches the **5 bytes + one registration bit** per slot described in [Glyph slots and storage](glyph-slots.md#choosing-a-slot-count).
- Defining `LCD_PROGMEM_CHARS` removes `bitmap_` from RAM (80 B saved for 16 slots) and moves the glyph bytes to flash.
- Enabling I2C adds roughly **182 B of RAM** and **1,854 B of flash**, the same Wire cost seen on the base class.

Use a slot count that matches your glyphs — 16 slots is enough for small icon sets, 32 or 64 for animations — and keep it a multiple of 8 as explained in [Glyph slots and storage](glyph-slots.md#choosing-a-slot-count). See [PROGMEM glyphs](progmem-glyphs.md) for the flash table setup.
