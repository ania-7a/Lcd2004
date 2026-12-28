---
title: Buffered updates
description: Use LCD_USE_BUFFER to redraw the screen in one flush and avoid partial frames.
icon: lucide/refresh-cw
tags:
  - Guide
  - Core
---

# Buffered updates

By default every character is sent to the controller as soon as it is printed. Defining `LCD_USE_BUFFER` switches the driver to a 104-byte shadow buffer: prints update RAM, and `flush()` transfers the whole screen in one go. This is the only place `LCD_USE_BUFFER` is configured.

## Enabling the buffer

Define the macro before including the header:

```cpp
#define LCD_USE_BUFFER
#include <Lcd2004.h>

Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2);

void setup() {
    lcd.init(); // also flushes the blank buffer

    lcd.println("Line one");
    lcd.setPosition(0, 1);
    lcd.print("Line two"); // still invisible
    lcd.flush();           // both lines appear now
}

void loop() {}
```

## What changes with buffering

| Call | Buffered behavior |
| :--- | :--- |
| `print()`, `println()`, `write()` | Store characters at the current buffer position. |
| `clear()` | Fill the buffer with spaces and return home; the display clears on the next `flush()`. |
| `returnHome()` | Return home immediately and reset the buffer position. |
| `setPosition(x, y)` | Update the buffer position and send the matching DDRAM address. |
| `flush()` | Send return-home and write the whole buffer to the display. |

The buffer is always `0x68` (104) bytes, matching the 20×4 DDRAM map. `flush()` writes 40 characters, jumps to DDRAM `0x40` and writes 40 more; single-row displays get an 80-character flush. `flush()` does not restore the stored cursor or buffer position, so call `setPosition()` before printing another field if you need a known location.

## Cost and caveats

The buffer's RAM cost is measured in [Memory for the base driver](memory-base.md). It is safe for ordinary text and static glyphs, but not for dynamic virtual glyphs:

!!! warning "Buffering stores character codes, not glyphs"

    Virtual glyph APIs return temporary hardware slot numbers `0..7`. If you buffer those numbers and flush after a slot has been reassigned, cells can show the wrong glyph. Avoid `LCD_USE_BUFFER` with dynamic virtual glyphs; see [Virtual glyphs](virtual-glyphs.md#caveats).

`LCD_USE_BUFFER` also works with the derived classes, but the same glyph-slot caveat applies to `Lcd2004gfx` and buffered animations. Keep buffering for text and static content.
