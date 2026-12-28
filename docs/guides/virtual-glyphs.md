---
title: Virtual glyphs
description: Use Lcd2004xs to keep more than eight glyphs and map them onto the hardware CGRAM slots on demand.
icon: lucide/layers
tags:
  - Guide
  - Custom characters
  - Virtual slots
---

# Virtual glyphs

`Lcd2004xs` separates *registering* a glyph from *displaying* it. `saveCustomChar(code, symbol)` stores the 5-byte bitmap in a virtual table. Calling `loadVirtualChar(code)` copies that glyph into a free hardware slot — or replaces the least recently used one — and returns the slot number `0..7` to pass to `write()`. The bitmap format is the same as in [Custom glyph bitmaps](glyph-bitmaps.md#bitmap-format).

## Registering and loading a glyph

```cpp
#include <Lcd2004xs.h>

Lcd2004xs lcd(12, 11, 5, 4, 3, 2, 16, 2);

const uint8_t heart[5] = {0x06, 0x0F, 0x1F, 0x0F, 0x06};

void setup() {
    lcd.init();
    lcd.saveCustomChar(0, heart); // register virtual code 0

    lcd.print("Love ");
    lcd.write(lcd.loadVirtualChar(0)); // load into a hardware slot and print it
}

void loop() {}
```

`loadVirtualChar()` keeps a recency counter per hardware slot. An already loaded glyph is reused and its age refreshed; when all eight slots are busy, the least recently used glyph is evicted. The returned slot number is temporary: loading other glyphs later can overwrite the same slot.

## Methods

| Method | Purpose |
| :--- | :--- |
| `saveCustomChar(code, symbol)` | Register or replace a virtual glyph from a 5-byte column bitmap. Does not touch CGRAM. |
| `loadVirtualChar(code)` | Return the hardware slot holding `code`, loading or evicting a glyph if needed. |
| `freeCustomChar(code)` | Unregister a glyph and release its hardware slot if it is loaded. Bitmap bytes in the virtual table stay. |
| `isRegistered(code)` | Check whether a virtual glyph is registered. |
| `isLoaded(code)` | Check whether a glyph currently occupies a hardware slot. |

All `Lcd2004` constructors are inherited, so I2C and parallel wiring use the same forms as the base class.

## Choosing storage and slot count

The number of virtual glyphs, their RAM layout and PROGMEM tables are separate topics:

- [Glyph slots and storage](glyph-slots.md) — `LCD_VIRTUAL_SLOTS`, the registration-bitmap bug and RAM cost.
- [PROGMEM glyphs](progmem-glyphs.md) — keeping large glyph sets in flash.

## Caveats

!!! warning "Cells on screen share the eight hardware slots"

    Reusing a hardware slot changes every visible cell that still points at that slot. More than eight distinct custom glyphs visible at once cannot all stay correct: loading the ninth overwrites an earlier slot and changes characters already drawn. Keep the number of unique glyphs visible at the same time at or below eight, or reprint affected cells after loading new glyphs.

!!! warning "Do not combine with LCD_USE_BUFFER for dynamic glyphs"

    With `LCD_USE_BUFFER`, the shadow buffer stores temporary hardware slot numbers rather than bitmaps. A slot returned by `loadVirtualChar()` can be reassigned before `flush()`, so cells may show the wrong glyph. See [Buffered updates](buffered-updates.md#cost-and-caveats).

- `loadVirtualChar()` does not validate the code or check that it was registered first.
- `LCD_LOW_MEM` cannot be used with `Lcd2004xs` or its subclasses; the build stops with `Can't use LCD_LOW_MEM with Lcd2004xs`.
- `LCD_NO_I2C` is inherited from `Lcd2004`; see [Build flags](build-flags.md#without-i2c).
