---
title: Cyrillic glyphs and storage
description: Control virtual slots for Lcd2004ru, keep its Cyrillic font in flash and add your own custom icons.
icon: lucide/languages
tags:
  - Guide
  - Cyrillic
  - Virtual slots
  - Memory
---

# Cyrillic glyphs and storage

`Lcd2004ru::init()` initializes the display through `Lcd2004xs` and registers the 43 built-in Cyrillic glyphs in virtual codes `0..42`. It forces `LCD_VIRTUAL_SLOTS` to at least 43, so code can rely on those codes existing.

## Virtual slots

The default of 43 slots works for the built-in font, but 43 is not a multiple of 8. For clean bookkeeping and extra headroom for your own icons, define a multiple of 8 such as `48` before including the header:

```cpp
#define LCD_VIRTUAL_SLOTS 48
#include <Lcd2004ru.h>
```

Slots `43` and above are then free for custom glyphs. The registration-bitmap requirement and per-slot cost are in [Glyph slots and storage](glyph-slots.md#choosing-a-slot-count).

## Flash font

By default the 43 glyph bitmaps are copied from the built-in table into RAM. Define `LCD_PROGMEM_CHARS` before the include to keep them in flash instead; `Lcd2004ru` maps the macro to its built-in `LcdRuGlyphs` table. Setup and the custom-array limitation are in [PROGMEM glyphs](progmem-glyphs.md#cyrillic-font-in-flash), and the measured saving is in [Memory for Cyrillic](memory-cyrillic.md).

## Adding custom glyphs

With `LCD_VIRTUAL_SLOTS` set to 48, register your own 5-byte bitmap at code 43 and display it like any other virtual glyph:

```cpp
#define LCD_VIRTUAL_SLOTS 48
#define LCD_PROGMEM_CHARS
#include <Wire.h>
#include <Lcd2004ru.h>

Lcd2004ru lcd(0x27, 20, 4);

// A simple outlined battery icon, column-major
const uint8_t battery[5] = {0x7E, 0x41, 0x41, 0x41, 0x7E};

void setup() {
    Wire.begin();
    lcd.init();

    lcd.saveCustomChar(43, battery); // first free virtual code

    lcd.print("Привет, мир!");
    lcd.setPosition(0, 1);
    lcd.print("Заряд ");
    lcd.write(lcd.loadVirtualChar(43));
    lcd.print(" 87%");
}

void loop() {}
```

`saveCustomChar()` stores the bitmap in the virtual table, or marks it as registered when `LCD_PROGMEM_CHARS` is active. `loadVirtualChar(43)` copies it into a hardware slot and returns the slot number to write. Load it right before displaying it; the returned slot number is temporary.

As with any `Lcd2004xs` sketch, only eight custom patterns fit in hardware CGRAM at once; Cyrillic letters mapped to ASCII lookalikes do not use slots. See the [virtual glyph caveats](virtual-glyphs.md#caveats).
