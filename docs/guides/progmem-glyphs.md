---
title: PROGMEM glyphs
description: Keep glyph bitmaps in flash with LCD_PROGMEM_CHARS for Lcd2004xs custom tables and the built-in Cyrillic font.
icon: lucide/hard-drive
tags:
  - Guide
  - Custom characters
  - Cyrillic
  - Memory
---

# PROGMEM glyphs

By default virtual glyph bitmaps live in RAM. When the glyph set is fixed, `LCD_PROGMEM_CHARS` keeps the bitmaps in flash instead. The macro must be defined before the first include.

## Custom Lcd2004xs tables

Define the macro as the name of a `PROGMEM` array containing 5 bytes per glyph, laid out contiguously:

```cpp
constexpr uint8_t IconCount = 2;
const uint8_t Icons[IconCount * 5] PROGMEM = {
    0x06, 0x0F, 0x1F, 0x0F, 0x06, // heart
    0x1C, 0x22, 0x22, 0x22, 0x1C  // circle
};

#define LCD_PROGMEM_CHARS Icons
#include <Lcd2004xs.h>

Lcd2004xs lcd(12, 11, 5, 4, 3, 2, 16, 2);

void setup() {
    lcd.init();
    for (uint8_t code = 0; code < IconCount; code++)
        lcd.saveCustomChar(code, nullptr); // mark as registered

    lcd.print("Hi ");
    lcd.write(lcd.loadVirtualChar(0));
}

void loop() {}
```

`saveCustomChar()` ignores the bitmap argument and marks the code as registered; `loadVirtualChar()` reads the bytes from `LCD_PROGMEM_CHARS + code * 5` with `memcpy_P()`. The macro must expand to the array name, not a quoted string. The per-instance `bitmap_` table is removed from RAM; see [Memory for glyphs](memory-glyphs.md) for measured totals and [Glyph slots and storage](glyph-slots.md) for slot sizing.

## Cyrillic font in flash

`Lcd2004ru` ships with its own glyph table and redefines `LCD_PROGMEM_CHARS` to `LcdRuGlyphs`. Define the macro empty before including the header:

```cpp
#define LCD_PROGMEM_CHARS
#include <Lcd2004ru.h>

Lcd2004ru lcd(0x27, 16, 2);
```

`init()` then only marks the 43 glyphs as registered instead of copying 43 × 5 = 215 bytes into RAM. You cannot pass a custom array name through `Lcd2004ru`; use `Lcd2004xs` directly for custom flash tables. The saving is reflected in [Memory for Cyrillic](memory-cyrillic.md).
