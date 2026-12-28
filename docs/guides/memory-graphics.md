---
title: Memory for graphics
description: Measured flash and RAM totals for Lcd2004gfx on 16×2 and 20×4 displays, with a breakdown of framebuffer and glyph-table costs.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
  - Graphics
---

# Memory for graphics

Measured with `LCD_NO_I2C`, a 4-bit display and a small line/circle drawing followed by `update()`. The 16×2 builds define `LCD_MAX_RESOLUTION (16 * 2)`; the 20×4 builds use the default 80.

| Build | Flash | RAM |
| :--- | ---: | ---: |
| 16×2, 2×2 mode | 6,382 B | 244 B |
| 16×2, 2×3 mode (`LCD_GFX_LARGE`) | 6,426 B | 498 B |
| 20×4, 2×2 mode | 6,498 B | 268 B |
| 20×4, 2×3 mode (`LCD_GFX_LARGE`) | 6,542 B | 534 B |

Where the RAM goes:

- **Framebuffer:** 16 B (16×2, 2×2), 24 B (16×2, 2×3), 40 B (20×4, 2×2) or 60 B (20×4, 2×3).
- **Virtual glyph table:** 75 B for the 15 patterns in 2×2 mode, 315 B for the 63 patterns with `LCD_GFX_LARGE`.
- **`LCD_GFX_LARGE`** costs **254 B of extra RAM on 16×2** and **266 B on 20×4**, mostly the larger glyph table rather than the framebuffer.
- Enabling I2C adds roughly the same `Wire` cost as on the base class, about **182 B of RAM** and **1.8 KB of flash**.

For the canvas formula and mode switches, see [Graphics canvas](graphics-canvas.md).
