---
title: Drawing and patterns
description: Use the GyverGFX drawing API, check coordinates and understand how Lcd2004gfx turns framebuffer bits into LCD glyphs.
icon: lucide/image
tags:
  - Guide
  - Graphics
  - Virtual slots
---

# Drawing and patterns

`Lcd2004gfx` inherits publicly from `GyverGFX`, so its shapes, fills and text helpers are available directly on the object.

## Drawing API

- **Shapes:** `dot()`, `line()`, `lineH()`, `lineV()`, `rect()`, `rectWH()`, `roundRect()`, `roundRectWH()`, `circle()`, `bezier()`, `bezier16()`, `drawBitmap()`.
- **Fill modes:** `GFX_CLEAR`, `GFX_FILL`, `GFX_STROKE`.
- **Text:** GyverGFX's `print()`/`println()` with `setCursor()`, `setScale()`, `invertText()`, `setTextBound()` and related helpers.
- **Buffer control:** `clear()`, `fill()`, `update()`, `width()`, `height()`.

`Lcd2004gfx` overrides `dot()`, `fill()`, `clear()` and `update()`. `clear()` and `fill()` only affect the RAM framebuffer; call `update()` to push the result to the LCD. The `Lcd2004xs` base is inherited **privately**, so the ordinary `Lcd2004` text and cursor methods are not part of the public interface — use the GyverGFX API on this class instead. The [GyverGFX repository](https://github.com/GyverLibs/GyverGFX) documents the complete drawing and text API.

## Coordinate bounds

`dot(x, y, fill)` writes a framebuffer bit directly and performs **no bounds check**. Check coordinates against `width()`/`height()` when they come from sensors, counters or animation state. Shape helpers are the safer option for ordinary drawing.

## How a frame becomes characters

For each character cell, `update()` reads the 2×2 (or 2×3) pixel bits, builds a pattern code from 1 to 15 (or 1 to 63), and displays the corresponding custom glyph:

- An empty cell is written as a space.
- Any non-empty pattern is loaded with `loadVirtualChar(code - 1)` and written using the returned hardware slot.

The non-blank patterns were registered during `init()`. This is why `init()` must run before drawing and why `update()` is the only call that changes the screen. The pattern table lives in the virtual glyph table; see [Virtual glyphs](virtual-glyphs.md).

## Limitations

- **Eight hardware glyphs per frame.** There are 15 possible non-blank patterns in 2×2 mode and 63 in 2×3 mode, but CGRAM holds only eight. `update()` loads patterns through `loadVirtualChar()`, so a frame with more than eight distinct patterns can overwrite a glyph still referenced by earlier cells. Keep drawings simple, or redraw affected cells after loading new patterns.
- **Do not combine with `LCD_USE_BUFFER`.** `update()` calls `flush()` when buffering is enabled, but the buffer stores temporary hardware slot numbers that `loadVirtualChar()` may reassign while rendering. See [Buffered updates](buffered-updates.md#cost-and-caveats).
- **Size the framebuffer for your display.** Set `LCD_MAX_RESOLUTION` to `cols * rows`; see [Graphics canvas](graphics-canvas.md).
- **`init()` takes no font argument** and always uses the 5×8 font.
- **`LCD_LOW_MEM` is not supported** because `Lcd2004gfx` builds on `Lcd2004xs`; see [Build flags](build-flags.md#low-memory-mode).
- **Tail-slot rounding.** The fixed counts 15 and 63 are not multiples of 8, so the caveat in [Glyph slots](glyph-slots.md#choosing-a-slot-count) applies to the last slots. Do not override the count on this class.
