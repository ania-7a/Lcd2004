---
title: Text output and positioning
description: Print strings, numbers and formatted values, position the cursor and use control characters with Lcd2004.
icon: lucide/type
tags:
  - Guide
  - Core
---

# Text output and positioning

`Lcd2004` inherits Arduino's `Print`, so `print()`, `println()` and `write()` work as usual. Initialization is covered in the [quickstart](../getting-started/quickstart.md).

## Printing values

```cpp
lcd.print("Temp: ");
lcd.print(23.5, 1);   // float with one decimal
lcd.print(" C");
lcd.setPosition(0, 1);
lcd.print("Humidity: 41%");
```

Strings, characters, integers and floats are formatted by `Print`. The driver tracks the cursor position as characters are written.

## Positioning the cursor

`setPosition(x, y)` takes zero-based column and row coordinates:

```cpp
lcd.setPosition(0, 0);   // top-left cell
lcd.setPosition(0, 1);   // start of the second row
```

Both values wrap modulo the configured display size, so on a 16×2 display `setPosition(16, 0)` lands at `(0, 0)` and `setPosition(0, 2)` lands on row 0. The controller's display memory is not arranged as a simple rectangle on multi-row modules; the library translates logical coordinates to the correct controller address.

When a character is printed in the last column, the cursor automatically moves to column 0 of the next row. `clear()` and `returnHome()` move or erase the screen and are covered in [Screen, cursor and backlight](display-control.md).

## Control characters

In the default build, `write()` interprets three control bytes:

| Input | Result |
| :--- | :--- |
| `'\n'` | Moves to column 0 of the next row; from the last row it wraps to row 0. |
| `'\r'` | Returns to column 0 of the current row. |
| `'\b'` | Moves one cell back, erases it with a space and leaves the cursor there. |

`println()` ends with `\r\n`, which is why it leaves the cursor at the start of the following row. `'\b'` is useful for redrawing one cell in place without touching the rest of the screen.

With `LCD_LOW_MEM` defined, control characters are sent as raw display data and automatic wrapping is disabled. Position each line explicitly with `setPosition()` and keep it within `cols` characters; see [Build flags](build-flags.md#low-memory-mode).

For printing custom glyph codes with `write()`, see [Custom glyph bitmaps](glyph-bitmaps.md).
