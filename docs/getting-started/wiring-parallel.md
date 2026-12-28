---
title: Wiring parallel
description: Connect an HD44780 display in 4-bit or 8-bit parallel mode and pass the right pins to the constructor.
icon: lucide/cpu
tags:
  - Guide
  - Core
---

# Wiring parallel

Bare displays use the parallel interface directly. Power, contrast and backlight wiring are common to both modes and are covered in [Power, contrast and backlight](power.md). The pin numbers below are examples for an Arduino Uno — use any free GPIO on other boards and pass the matching pins to the constructor.

In both modes the library only writes to the display, so `RW` must be tied to `GND`.

## 4-bit mode

4-bit mode uses `RS`, `E` and the upper data lines `D4..D7`. `D0..D3` stay unconnected. Each byte is sent in two halves, which is why this is the usual choice for direct wiring.

| LCD pin | Arduino Uno | Notes |
| :--- | :--- | :--- |
| `RS` | `12` | Register select |
| `RW` | `GND` | Write-only wiring |
| `E` | `11` | Enable |
| `D4` | `5` | Data bit 4 |
| `D5` | `4` | Data bit 5 |
| `D6` | `3` | Data bit 6 |
| `D7` | `2` | Data bit 7 |

The constructor order is `RS, E, D4, D5, D6, D7, cols, rows`:

```cpp
#include <Lcd2004.h>

Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2);

// Optional: GPIO 10 controls the backlight
// Lcd2004 lcd(12, 11, 5, 4, 3, 2, 16, 2, 10);
```

If the optional backlight pin is omitted or `-1`, the library does not control the backlight. On an Uno, avoid GPIO 0 and 1 for the display if you use `Serial`, because they are the UART pins.

The [quickstart](quickstart.md) contains the complete 4-bit sketch.

## 8-bit mode

8-bit mode uses all eight data lines, with `RS` and `E` for control. The full constructor order is `RS, E, D0, D1, D2, D3, D4, D5, D6, D7, cols, rows`:

| LCD pin | `RS` | `E` | `D0` | `D1` | `D2` | `D3` | `D4` | `D5` | `D6` | `D7` |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Uno pin | 12 | 11 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 |

```cpp
#include <Lcd2004.h>

// RS, E, D0, D1, D2, D3, D4, D5, D6, D7, cols, rows
Lcd2004 lcd(12, 11, 9, 8, 7, 6, 5, 4, 3, 2, 16, 2);
```

`D0` is the least significant data bit and `D7` the most significant. The bundled `examples/core/buffer` sketch uses 8-bit mode and is a useful reference. See [Bundled examples](examples.md).

## Parallel-only builds

If the project never uses I2C, `LCD_NO_I2C` removes the I2C code and the Wire dependency. See [Build flags](../guides/build-flags.md#without-i2c).

## Next steps

Check the [power guide](power.md), then run the [quickstart](quickstart.md). If nothing appears, start with [Troubleshooting](troubleshooting.md).
