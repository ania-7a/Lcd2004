---
title: Glyph slots and storage
description: Size the virtual glyph table with LCD_VIRTUAL_SLOTS and understand its RAM layout and tail-slot limitation.
icon: lucide/table-2
tags:
  - Guide
  - Custom characters
  - Virtual slots
  - Memory
---

# Glyph slots and storage

`Lcd2004xs` and its subclasses keep glyph bitmaps in a virtual table sized by `LCD_VIRTUAL_SLOTS`. This page covers the count, what is stored and the multiple-of-8 requirement. For flash storage see [PROGMEM glyphs](progmem-glyphs.md); for measured RAM totals see [Memory for glyphs](memory-glyphs.md).

## Current slot setting

- `Lcd2004xs` defaults to **16** virtual slots.
- `Lcd2004ru` raises the count to at least **43** for the built-in Cyrillic font and keeps a larger value you define.
- `Lcd2004gfx` sets **15** slots in 2×2 mode or **63** with `LCD_GFX_LARGE`. Do not define `LCD_VIRTUAL_SLOTS` yourself for this class.

Define the macro before including the header:

```cpp
#define LCD_VIRTUAL_SLOTS 32
#include <Lcd2004xs.h>
```

## Choosing a slot count

Use a multiple of 8 — 16, 24, 32, 48, 64 — and keep it below 255, because codes are bytes and `255` is reserved as the "not loaded" marker. Each slot needs 5 bytes of bitmap data plus one registration bit:

| Virtual slots | Bitmap + registration bits |
| :---: | :---: |
| 16 | 82 B |
| 24 | 123 B |
| 32 | 164 B |
| 48 | 246 B |
| 64 | 328 B |

The registration bitmap is declared as `registered_[LCD_VIRTUAL_SLOTS / 8]`, which uses integer division. With a count that is not a multiple of 8, the last slots do not get their own bits; in the current implementation those accesses spill into adjacent storage, so `isRegistered()`, `isLoaded()`, `freeCustomChar()` and slot reuse can be wrong for the tail slots.

The built-in counts in `Lcd2004ru` (43) and `Lcd2004gfx` (15 or 63) are not multiples of 8 either. For `Lcd2004ru`, define 48 or 64 if you need clean bookkeeping or free slots above code 42. Do not change the count for `Lcd2004gfx`.

## Storage layout

Without `LCD_PROGMEM_CHARS`, each `Lcd2004xs` instance holds:

- `bitmap_[LCD_VIRTUAL_SLOTS][5]` — five column bytes per virtual slot.
- `registered_[LCD_VIRTUAL_SLOTS / 8]` — one registration bit per virtual code.
- `hwCode_[8]` — which virtual code currently owns each hardware slot, or `LCD_NO_HW_SLOT` (`255`) when free.
- `hwAge_[8]` and an 8-bit clock — recency counters for the LRU policy.

The header constants `LCD_HW_SLOTS` (`8`) and `LCD_NO_HW_SLOT` (`255`) describe the hardware side of that map. With `LCD_PROGMEM_CHARS`, `bitmap_` is removed and glyph bytes are read from flash when loaded; see [PROGMEM glyphs](progmem-glyphs.md).
