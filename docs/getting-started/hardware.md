---
title: Hardware and displays
description: Understand HD44780 character LCDs, common sizes, module types and what you need to get started.
icon: lucide/circuit-board
tags:
  - Guide
  - Core
---

# Hardware and displays

Lcd2004 works with character LCD modules built around an HD44780-compatible controller. These are the familiar 16×2 and 20×4 modules with a 5×8 dot matrix for every character cell.

## What you need

- **An Arduino-compatible board.** The examples are tested in CI for Uno, Nano and Mega; the library only needs GPIO, `Print` and `Wire`, so other boards work if they have enough RAM.
- **An HD44780-compatible display.** 16×2 and 20×4 are the most common sizes. Pass the real `cols` and `rows` to the constructor.
- **Jumper wires** and a way to set contrast — a 10 kΩ potentiometer for a bare module, or the trim pot built into an I2C backpack.
- **An I2C backpack (optional).** A PCF8574 or PCF8574A adapter reduces the connection to two signal wires.

## Module types

| Connection | Signal pins | Best for | Keep in mind |
| :--- | :--- | :--- | :--- |
| I2C backpack | `SDA`, `SCL` | Simplest wiring, shared bus | Slower than parallel; needs the right address |
| 4-bit parallel | `RS`, `E`, `D4..D7` | A good default for direct wiring | `RW` to `GND`; `D0..D3` stay unconnected |
| 8-bit parallel | `RS`, `E`, `D0..D7` | Spare pins or legacy wiring | Uses four more GPIO than 4-bit mode |

Bare modules expose the parallel pins directly; I2C backpacks have a PCF8574/PCF8574A expander soldered to the back that drives the display for you. Wiring details are in [Wiring I2C](wiring-i2c.md) and [Wiring parallel](wiring-parallel.md).

## Display sizes and controller memory

A display is described as **columns × rows**, for example 16×2 (32 cells) or 20×4 (80 cells). The controller has 80 bytes of display memory, and the rows are not contiguous in it. `Lcd2004` translates logical column and row coordinates into the controller layout, so sketches always use zero-based `(x, y)` positions.

The same controller provides **eight hardware CGRAM slots** for custom 5×8 glyphs. The library can expose those directly or page larger glyph tables into them on demand; see [Custom glyph bitmaps](../guides/glyph-bitmaps.md).

Next: check [Power, contrast and backlight](power.md) before connecting power, then continue with [Installation](installation.md) and [Wiring](wiring-i2c.md).
