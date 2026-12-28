---
title: Bundled examples
description: Tour of the examples included with Lcd2004, grouped by core usage, custom glyphs, Cyrillic text and graphics.
icon: lucide/flask-conical
tags:
  - Guide
  - Core
---

# Bundled examples

The `examples/` folder contains ten complete sketches grouped by feature. They are compiled in CI for Arduino Uno, Nano and Mega; graphics examples install GyverGFX as well.

Each sketch hard-codes a display size, connection mode and pin set in its constructor. If your hardware differs, edit the constructor before uploading.

## Core display examples

| Sketch | Connection | Shows |
| :--- | :--- | :--- |
| `core/hello-world` | I2C `0x27`, 16×2 | Minimal `Lcd2004` setup and `println()`. |
| `core/cursor-backlight` | 4-bit parallel, 20×4, backlight pin 10 | Underline cursor, blinking cursor, backlight and display on/off. |
| `core/buffer` | 8-bit parallel, 20×4 | Buffered updates with `flush()` and buffered `clear()`. |

## Custom character examples

| Sketch | Connection | Shows |
| :--- | :--- | :--- |
| `custom/custom-char` | 4-bit parallel, 20×4 | One 5-byte glyph in hardware slot 1 printed with `"\1"`. |
| `custom/animation` | I2C `0x3F`, 16×2 | Four preloaded frames in slots 0–3, redrawn in place with `'\b'`. |
| `custom/xs-many-glyphs` | I2C `0x27`, 16×2 | `Lcd2004xs` with 32 virtual slots and an LRU animation. |
| `custom/xs-progmem-animation` | I2C `0x27`, 16×2 | A 14-frame animation stored in flash with `LCD_PROGMEM_CHARS`. |

## Cyrillic example

| Sketch | Connection | Shows |
| :--- | :--- | :--- |
| `russian/russian-text` | 4-bit parallel, 20×4 | `Lcd2004ru` printing UTF-8 Russian strings on two rows. |

## Graphics examples

| Sketch | Connection | Shows |
| :--- | :--- | :--- |
| `gfx/large-mode` | 4-bit parallel, 20×4 | 2×3 cell mode and a 40×12 canvas with two lines. |
| `gfx/ball-bounce` | 4-bit parallel, 16×2 | A framebuffer animation bounded by `width()`/`height()`. |

## Opening an example

In the Arduino IDE, install the library and use **File → Examples → Lcd2004**, or open the `.ino` file directly from `examples/`. In PlatformIO, copy the sketch into `src/main.cpp` of a project with the library in `lib_deps`, or add it as a separate PlatformIO project. Graphics sketches need GyverGFX; see [Graphics setup](../guides/graphics-setup.md).
