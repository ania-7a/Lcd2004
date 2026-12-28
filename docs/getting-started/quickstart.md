---
title: Quickstart
description: Upload your first Lcd2004 sketch over I2C or 4-bit parallel wiring.
icon: lucide/rocket
tags:
  - Guide
  - Core
  - I2C
---

# Quickstart

This walkthrough uses an Arduino Uno and a 16×2 HD44780 display. Choose the wiring that matches your hardware — [Wiring I2C](wiring-i2c.md) or [Wiring parallel](wiring-parallel.md) — and check [Power, contrast and backlight](power.md) before powering on. Both sketches below produce the same text.

## First sketch

=== "I2C backpack"

    ```cpp
    #include <Wire.h>
    #include <Lcd2004.h>

    Lcd2004 lcd(0x27, 16, 2); // address, columns, rows

    void setup() {
        Wire.begin();          // required before lcd.init()
        lcd.init();
        lcd.println("Hello, world!");
    }

    void loop() {}
    ```

=== "4-bit parallel"

    ```cpp
    #include <Lcd2004.h>

    Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2); // RS, E, D4-D7, columns, rows

    void setup() {
        lcd.init();
        lcd.println("Hello, world!");
    }

    void loop() {}
    ```

Compile and upload the sketch. The display should show `Hello, world!` on the first row. If it stays empty, turn the contrast pot first, then check [Troubleshooting](troubleshooting.md).

## What the sketch does

- **Constructor:** stores the pins or I2C address and the display dimensions. Parallel constructors also configure their pins as outputs. It does not talk to the display yet.
- **`init()`:** waits for the display to power up, runs the HD44780 startup sequence, turns on the display and backlight, and clears the screen. It accepts `LCD_FONT_5X8` (`0`, default) or `LCD_FONT_5X10` (`1`) where the module supports the taller font. In I2C mode, `Wire.begin()` must run first.
- **`print()` / `println()`:** come from Arduino's `Print` class. `Lcd2004` tracks the cursor and handles `'\n'`, `'\r'` and `'\b'` by default.
- **`loop()`:** can stay empty for static text.

## Next steps

- [Text output and positioning](../guides/text-output.md) — printing values, cursor coordinates and control characters.
- [Screen, cursor and backlight](../guides/display-control.md) — clear, display on/off, cursor modes and updating values in place.
- [Bundled examples](examples.md) — ready-made sketches for every feature.
- [Custom glyphs](../guides/glyph-bitmaps.md), [Cyrillic text](../guides/cyrillic.md) and [Graphics](../guides/graphics-setup.md) when you need more than plain text.
