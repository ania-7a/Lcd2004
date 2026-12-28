---
title: Graphics canvas
description: Size the Lcd2004gfx framebuffer for your display and choose between 2×2 and 2×3 character cells.
icon: lucide/image
tags:
  - Guide
  - Graphics
  - Virtual slots
  - Memory
---

# Graphics canvas

The canvas is the pixel grid backed by the framebuffer. Each character cell holds 2×2 pixels by default, or 2×3 pixels with `LCD_GFX_LARGE`.

## Canvas modes

| Mode | Pixels per cell | 16×2 canvas | 20×4 canvas | Pattern glyphs |
| :--- | :---: | :---: | :---: | :---: |
| Default | 2×2 | 32×4 | 40×8 | 15 |
| `LCD_GFX_LARGE` | 2×3 | 32×6 | 40×12 | 63 |

Framebuffer sizes and measured RAM totals are in [Memory for graphics](memory-graphics.md). The framebuffer size is derived at compile time:

```text
LCD_GFX_BUFFER_SIZE = (LCD_MAX_RESOLUTION / 8) * (LCD_GFX_PPS_X * LCD_GFX_PPS_Y)
```

`LCD_GFX_PPS_X` is fixed at `2`. `LCD_GFX_PPS_Y` is `2` in normal mode and `3` when `LCD_GFX_LARGE` is defined.

## Setting the display size

`LCD_MAX_RESOLUTION` defaults to `20 * 4` (80 cells), which fits a 20×4 display. For a smaller display, set it to your cell count before including the header — ideally a multiple of 8 so the integer division does not truncate below the needed size:

```cpp
#define LCD_MAX_RESOLUTION (16 * 2)
#include <Lcd2004gfx.h>
```

If `LCD_MAX_RESOLUTION` is smaller than `cols * rows`, drawing and `update()` can access memory outside the framebuffer. Set it before including the header.

## Large cells

Define `LCD_GFX_LARGE` before including the header to use 2×3 pixels per cell and raise the virtual glyph table from 15 to 63 patterns:

```cpp
#define LCD_GFX_LARGE
#include <Lcd2004gfx.h>
```

The header sets `LCD_VIRTUAL_SLOTS` to 15 or 63; do not override it. See [Glyph slots and storage](glyph-slots.md).
