---
title: Wiring I2C
description: Connect a PCF8574 I2C backpack, find its address and start the Wire bus.
icon: lucide/cable
tags:
  - Guide
  - I2C
---

# Wiring I2C

An I2C backpack uses two signal wires (`SDA`, `SCL`) and a PCF8574 or PCF8574A expander to drive the display in 4-bit mode. Power, contrast and backlight basics are on the [power page](power.md).

## Connections

| Backpack pin | Arduino Uno | Notes |
| :--- | :--- | :--- |
| `VCC` | `5V` | Check the module's supply rating |
| `GND` | `GND` | Common ground |
| `SDA` | `A4` (or `SDA`) | I2C data |
| `SCL` | `A5` (or `SCL`) | I2C clock |

On other boards use the board's hardware I2C pins. The lines are open-drain: Arduino boards usually provide pull-ups, but long wires or several devices may need extra ones.

## Backpack pin mapping

The library assumes the standard PCF8574 backpack wiring:

| Expander bit | LCD signal |
| :--- | :--- |
| `P0` | `RS` |
| `P1` | `RW` |
| `P2` | `E` |
| `P3` | Backlight |
| `P4..P7` | `D4..D7` |

## Finding the address

PCF8574 backpacks commonly use `0x27`; PCF8574A variants commonly use `0x3F`. Solder jumpers select other addresses in the `0x20..0x27` or `0x38..0x3F` ranges. If you are not sure which address your backpack uses, run an I2C scanner:

```cpp
#include <Wire.h>

void setup() {
    Serial.begin(115200);
    Wire.begin();

    for (uint8_t addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.print("Found device at 0x");
            Serial.println(addr, HEX);
        }
    }
}

void loop() {}
```

## Using the library

Create the object with the address and display size:

```cpp
#include <Wire.h>
#include <Lcd2004.h>

Lcd2004 lcd(0x27, 16, 2);
```

Call `Wire.begin()` in `setup()` before `lcd.init()`; the library uses the global `Wire` object and never starts the bus itself. The [quickstart](quickstart.md) has the complete I2C sketch.

Notes:

- `setBacklight()` toggles the backpack's backlight bit `P3`; there is no separate backlight pin argument.
- A wrong address or missing common ground produces no output; scan the bus and check the backpack jumpers.

For parallel-only projects, see [Build flags](../guides/build-flags.md#without-i2c); for the next step, continue with the [Quickstart](quickstart.md).
