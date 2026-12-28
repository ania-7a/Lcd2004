---
title: Memory for the base driver
description: Measured flash and RAM totals for Lcd2004 with buffering, parallel-only and low-memory switches.
icon: lucide/memory-stick
tags:
  - Guide
  - Memory
  - Core
---

# Memory for the base driver

This sketch toggles the three base flags in comments:

```cpp
#include <Arduino.h>

// #define LCD_USE_BUFFER
// #define LCD_NO_I2C
// #define LCD_LOW_MEM
#include <Lcd2004.h>

Lcd2004 lcd(9, 8, 7, 6, 5, 4, 20, 4);

void setup() {
    lcd.init();
    lcd.print("Hello, world!");
#ifdef LCD_USE_BUFFER
    lcd.flush();
#endif
}

void loop() {}
```

| `LCD_USE_BUFFER` | `LCD_NO_I2C` | `LCD_LOW_MEM` | Flash | RAM |
| :---: | :---: | :---: | ---: | ---: |
| off | off | off | 4,580 B | 256 B |
| on | off | off | 4,744 B | 361 B |
| off | on | off | 2,726 B | 74 B |
| on | on | off | 2,890 B | 179 B |
| off | off | on | 4,098 B | 251 B |
| on | off | on | 4,272 B | 356 B |
| off | on | on | 2,336 B | 69 B |
| on | on | on | 2,510 B | 174 B |

What the table shows:

- `LCD_NO_I2C` saves **1,762–1,854 B of flash** and **182 B of RAM** by dropping the Wire library and the I2C state fields.
- `LCD_USE_BUFFER` adds **105 B of RAM** (104-byte buffer plus position byte) and **164–174 B of flash**.
- `LCD_LOW_MEM` saves **380–482 B of flash** and **5 B of RAM** in this simple sketch. The real saving grows when a sketch would otherwise use cursor/display methods or control-character handling.
- The leanest build is **2,336 B flash / 69 B RAM**; with buffering it is **2,510 B / 174 B**.

The switches themselves are described in [Build flags](build-flags.md), and buffering behavior is in [Buffered updates](buffered-updates.md).
