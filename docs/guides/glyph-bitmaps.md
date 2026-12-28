---
title: Custom glyph bitmaps
description: Design 5×8 character bitmaps, save them in the eight hardware CGRAM slots and animate them.
icon: lucide/smile
tags:
  - Guide
  - Custom characters
---

# Custom glyph bitmaps

An HD44780 controller has **eight hardware CGRAM slots**, each holding one 5×8 pixel glyph. `Lcd2004` writes directly to those slots. More than eight glyphs require `Lcd2004xs` and are covered in [Virtual glyphs](virtual-glyphs.md).

## Bitmap format

A glyph is five bytes, one per column from left to right. Inside each byte, bit 0 is the top pixel and bit 7 the bottom pixel. Here is a small heart in a 5×8 grid:

```text
        col 0 1 2 3 4
row 0    . # # # .
row 1    # # # # #
row 2    # # # # #
row 3    . # # # .
row 4    . . # . .
row 5    . . . . .
row 6    . . . . .
row 7    . . . . .
```

Reading down each column gives the five bytes:

| Byte | Column | Rows that are on | Value |
| :---: | :---: | :--- | :---: |
| `symbol[0]` | 0 | 1, 2 | `0b00000110` = `0x06` |
| `symbol[1]` | 1 | 0–3 | `0b00001111` = `0x0F` |
| `symbol[2]` | 2 | 0–4 | `0b00011111` = `0x1F` |
| `symbol[3]` | 3 | 0–3 | `0b00001111` = `0x0F` |
| `symbol[4]` | 4 | 1, 2 | `0b00000110` = `0x06` |

```cpp
const uint8_t heart[5] = {0x06, 0x0F, 0x1F, 0x0F, 0x06};
```

The format is **column-major**. If glyphs come out transposed or mirrored, check that the five bytes are columns and that bit 0 is the top row — it is easy to write rows by mistake.

## Drawing with Lcd2004

`saveCustomChar(code, symbol)` converts the five column bytes into controller row bytes and writes them to hardware slot `code % 8`. It restores the previous cursor position when done.

```cpp
#include <Lcd2004.h>

Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2);

const uint8_t heart[5] = {0x06, 0x0F, 0x1F, 0x0F, 0x06};

void setup() {
    lcd.init();
    lcd.saveCustomChar(1, heart); // slot 1
    lcd.print("I \1 you");        // "\1" prints character code 1
}

void loop() {}
```

Slots `1..7` fit in string literals as octal escapes such as `"\1"`. Slot 0 works too, but `"\0"` is the string terminator, so print it with `lcd.write(0)` instead. Codes passed to `saveCustomChar()` wrap modulo 8 onto the same eight slots.

`LCD_LOW_MEM` removes `saveCustomChar()`; see [Build flags](build-flags.md#low-memory-mode).

## Animating a slot

Overwrite a slot's bitmap and print the same code again. Use `'\b'` to step back and erase the previous cell, then draw the new frame:

```cpp
const uint8_t frames[4][5] = {
    {0x00, 0x00, 0x14, 0x00, 0x00},
    {0x00, 0x10, 0x00, 0x04, 0x00},
    {0x00, 0x08, 0x00, 0x08, 0x00},
    {0x00, 0x08, 0x00, 0x10, 0x00},
};

void setup() {
    lcd.init();
    lcd.print(' '); // reserve one cell for the animation
}

void loop() {
    for (uint8_t f = 0; f < 4; f++) {
        lcd.print('\b'); // return to the cell and erase it
        lcd.saveCustomChar(1, frames[f]);
        lcd.write(1);    // draw the new frame
        delay(200);
    }
}
```

The bundled `examples/custom/animation` and `examples/custom/custom-char` sketches show complete setups.
