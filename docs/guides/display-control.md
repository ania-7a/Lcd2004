---
title: Screen, cursor and backlight
description: Clear or home the display, control the cursor and backlight, and update changing values without flicker.
icon: lucide/monitor-cog
tags:
  - Guide
  - Core
---

# Screen, cursor and backlight

These methods control the whole display rather than individual characters.

## Clearing and homing

```cpp
lcd.clear();        // erase everything, cursor to (0, 0)
lcd.returnHome();   // cursor to (0, 0), contents untouched
```

`clear()` sends the controller's clear command and waits about 1.5 ms for it to finish. `returnHome()` only moves the cursor. Avoid calling `clear()` on every loop iteration just to refresh a value: it blanks the whole screen and makes updates visibly flicker.

## Display, cursor and backlight

```cpp
lcd.setOn(false);            // hide display contents; DDRAM is kept
lcd.setOn(true);             // show them again

lcd.setCursor(true);         // underline cursor
lcd.setCursor(true, true);   // underline + blink
lcd.setCursor(false);        // hide cursor

lcd.setBacklight(false);     // backlight off
lcd.setBacklight(true);      // backlight on
```

The backlight is controlled only when a backlight pin was passed in parallel mode (see [Wiring parallel](../getting-started/wiring-parallel.md)) or in I2C mode, where it toggles expander bit `P3`. By default `init()` turns the backlight on.

`setOn()` and `setCursor()` are removed by `LCD_LOW_MEM`. `setBacklight()` remains available, but `init()` does not enable the backlight automatically in that mode; see [Build flags](build-flags.md#low-memory-mode).

## Updating values in place

Overwrite a fixed-width field instead of clearing the screen. This example keeps the static label on the first row and rewrites a ten-character time field on the second:

```cpp
#include <Wire.h>
#include <Lcd2004.h>
#include <stdio.h>

Lcd2004 lcd(0x27, 16, 2); // for parallel wiring, use the pin constructor

void setup() {
    Wire.begin();
    lcd.init();
    lcd.print("Uptime:");
}

void loop() {
    static unsigned long last = 0;
    if (millis() - last < 500)
        return;

    last = millis();
    char line[17];
    snprintf(line, sizeof(line), "Time: %-9lus", millis() / 1000);
    lcd.setPosition(0, 1);
    lcd.print(line);
}
```

`"Time: %-9lus"` always produces 16 characters on a 16-column display, so old digits never remain. With a 20-column display, widen the format or pad with spaces to clear the full row.

When several fields or lines change together, a single buffered redraw avoids showing intermediate states; see [Buffered updates](buffered-updates.md).
