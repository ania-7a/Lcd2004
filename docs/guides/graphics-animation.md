---
title: Graphics animation
description: Animate a shape on an Lcd2004gfx canvas while keeping its coordinates inside the framebuffer.
icon: lucide/image
tags:
  - Guide
  - Graphics
  - Virtual slots
---

# Graphics animation

Redraw the framebuffer each frame, call `update()`, then move the coordinates. Keep the moving shape inside the real canvas dimensions returned by `width()` and `height()`.

```cpp
#define LCD_MAX_RESOLUTION (16 * 2)
#include <Lcd2004gfx.h>

Lcd2004gfx lcd(12, 11, 5, 4, 3, 2, 16, 2); // 32×4 canvas in 2×2 mode

int16_t x = 2;
int8_t y = 1;
int8_t dx = 1;
int8_t dy = 1;

void setup() {
    lcd.init();
    lcd.clear();
}

void loop() {
    lcd.clear();
    lcd.circle(x, y, 1, GFX_FILL);
    lcd.update();

    x += dx;
    y += dy;
    if (x <= 1 || x >= lcd.width() - 2) dx = -dx;
    if (y <= 1 || y >= lcd.height() - 2) dy = -dy;

    delay(120);
}
```

The circle has radius 1, so its center stays between `1` and `width() - 2` horizontally and `1` and `height() - 2` vertically. On a 32×4 canvas that means `x` in `1..30` and `y` in `1..2`.

The bundled `examples/gfx/ball-bounce` sketch is the same idea with one axis of motion. For the drawing API and frame limits, see [Drawing and patterns](graphics-drawing.md).
