---
title: Graphics setup
description: Install GyverGFX and draw your first pixels, lines and shapes with Lcd2004gfx.
icon: lucide/image
tags:
  - Guide
  - Graphics
  - Virtual slots
---

# Graphics setup

`Lcd2004gfx` turns a character LCD into a small monochrome bitmap display. A RAM framebuffer stores pixels; each 2×2 (or 2×3) block of pixels is rendered as one custom character on the LCD. Drawing uses the [GyverGFX](https://github.com/GyverLibs/GyverGFX) API, while glyph swapping is handled by `Lcd2004xs`. All `Lcd2004` constructors are inherited.

## Install GyverGFX

`<Lcd2004gfx.h>` includes `<GyverGFX.h>` unconditionally, so GyverGFX must be installed even if your sketch only includes the graphics header. The other library headers have no external dependency.

Add both libraries in `platformio.ini`:

```ini title="platformio.ini" hl_lines="3"
lib_deps =
    ania-7a/Lcd2004
    gyverlibs/GyverGFX
```

In the Arduino IDE, install **GyverGFX** from **Tools → Manage Libraries...**. Without it, compiling a sketch that includes `<Lcd2004gfx.h>` fails with `GyverGFX.h: No such file or directory`.

## First drawing

```cpp
#include <Lcd2004gfx.h>

Lcd2004gfx lcd(12, 11, 5, 4, 3, 2, 20, 4);

void setup() {
    lcd.init();                    // LCD plus pixel-pattern glyphs
    lcd.clear();                   // clear framebuffer

    lcd.line(0, 0, 39, 7);         // 40×8 canvas in default 2×2 mode
    lcd.circle(20, 3, 3, GFX_STROKE);

    lcd.update();                  // render framebuffer to the LCD
}

void loop() {}
```

Coordinates start at `(0, 0)` in the top-left corner; `x` grows to the right and `y` down. `width()` and `height()` return the current canvas size in pixels.

## Next steps

- [Graphics canvas](graphics-canvas.md) — pixel grid, `LCD_MAX_RESOLUTION` and `LCD_GFX_LARGE`.
- [Drawing and patterns](graphics-drawing.md) — API, bounds checks and how frames become characters.
- [Graphics animation](graphics-animation.md) — updating a moving shape safely.
