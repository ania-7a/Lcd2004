---
title: Lcd2004
description: A clear, lightweight Arduino library for HD44780 character LCDs with I2C, virtual custom glyphs, Cyrillic text and graphics.
icon: lucide/monitor
hide:
  - navigation
  - toc
tags:
  - Guide
---

# Lcd2004

A small, header-only Arduino library for HD44780 character LCDs such as 16×2 and 20×4. It drives displays over 4-bit or 8-bit parallel wiring and PCF8574 I2C backpacks, with optional layers for virtual custom glyphs, UTF-8 Cyrillic text and monochrome graphics. Compile-time macros let you drop unused features when flash or RAM is tight.

<div class="grid cards" markdown>

-   :material-rocket-launch-outline:{ .lg .middle } **Get started**

    ---

    Install the library, wire a display and run your first sketch.

    [:material-arrow-right: Quickstart](getting-started/quickstart.md)

-   :material-circuit-board:{ .lg .middle } **Hardware and displays**

    ---

    Understand HD44780 modules, sizes, I2C backpacks, power and contrast.

    [:material-arrow-right: Hardware guide](getting-started/hardware.md)

-   :material-book-open-variant:{ .lg .middle } **Use the display**

    ---

    Text output, cursor control, backlight, control characters and buffered updates.

    [:material-arrow-right: Display guide](guides/text-output.md)

-   :material-emoticon-outline:{ .lg .middle } **Custom glyphs**

    ---

    Design 5×8 characters, animate them, or keep more than eight with virtual slots.

    [:material-arrow-right: Glyph guide](guides/glyph-bitmaps.md)

-   :material-translate:{ .lg .middle } **Cyrillic text**

    ---

    Print UTF-8 Russian text with `Lcd2004ru` and its 43 built-in glyphs.

    [:material-arrow-right: Cyrillic guide](guides/cyrillic.md)

-   :material-image-outline:{ .lg .middle } **Graphics**

    ---

    Draw pixels, shapes and simple animations with `Lcd2004gfx` and GyverGFX.

    [:material-arrow-right: Graphics guide](guides/graphics-setup.md)

-   :material-tune-variant:{ .lg .middle } **Build flags**

    ---

    Save flash and RAM with compile-time switches and low-memory mode.

    [:material-arrow-right: Build flags](guides/build-flags.md)

-   :material-memory:{ .lg .middle } **Memory usage**

    ---

    Measured flash and RAM footprints and practical ways to reduce them.

    [:material-arrow-right: Memory guide](guides/memory.md)

</div>

## Classes

| Class | Header | What it adds | Guide |
| :--- | :--- | :--- | :--- |
| `Lcd2004` | `<Lcd2004.h>` | Base driver: parallel/I2C, `Print` text output, cursor, display and backlight control, 8 hardware glyph slots. | [Text output](guides/text-output.md) |
| `Lcd2004xs` | `<Lcd2004xs.h>` | Virtual glyph table with an LRU cache over the 8 hardware slots. | [Virtual glyphs](guides/virtual-glyphs.md) |
| `Lcd2004ru` | `<Lcd2004ru.h>` | UTF-8 Cyrillic support with 43 built-in glyphs, built on `Lcd2004xs`. | [Cyrillic and UTF-8](guides/cyrillic.md) |
| `Lcd2004gfx` | `<Lcd2004gfx.h>` | 1-bit framebuffer and GyverGFX drawing API, built on `Lcd2004xs`. | [Graphics setup](guides/graphics-setup.md) |

Ready-made sketches are described in [Bundled examples](getting-started/examples.md). If the display stays blank or behaves oddly, start with [Troubleshooting](getting-started/troubleshooting.md).
