---
title: Power, contrast and backlight
description: Supply voltage, contrast adjustment and backlight wiring for character LCD modules.
icon: lucide/zap
tags:
  - Guide
  - Core
---

# Power, contrast and backlight

These electrical checks apply to both bare parallel modules and I2C backpacks. Getting them right first prevents most blank-screen surprises.

## Supply and logic level

Most character modules are designed for **5 V** logic and power:

| LCD pin | Connect to | Notes |
| :--- | :--- | :--- |
| `VSS` | `GND` | Ground |
| `VDD` | `5V` | Logic power |
| `V0` | Contrast wiper | See below |
| `A` / `BLA` | Supply via resistor | Backlight anode; often built into the module |
| `K` / `BLK` | `GND` | Backlight cathode |

Join the grounds of the display, backpack and controller. If you use a 3.3 V board, check the module's datasheet first; a 5 V module may need level shifting on the logic lines or a 3.3 V-compatible replacement display.

## Contrast

`V0` expects a voltage between `VDD` and `VSS`. For a bare module, connect a 10 kΩ potentiometer with its ends on `5V` and `GND` and its wiper to `V0`. I2C backpacks usually have a small trim pot on the board.

A lit backlight with no visible characters is very often a contrast setting rather than a broken display. Turn the pot slowly through its range while the sketch is running.

## Backlight

Many modules already have a series resistor for the LED backlight wired on the board. If `A`/`K` or `BLA`/`BLK` are exposed separately, use a current-limiting resistor on the anode instead of connecting the LED directly across 5 V.

- In **parallel mode**, an optional backlight control pin can be passed as the last constructor argument (`BLA`); see [Wiring parallel](wiring-parallel.md).
- In **I2C mode**, backpacks control the backlight through expander bit `P3`. There is no extra backlight pin argument; use `setBacklight()` in code.

Next: verify the supply, contrast and common ground above, then follow [Wiring I2C](wiring-i2c.md) or [Wiring parallel](wiring-parallel.md). If nothing appears after wiring, use [Troubleshooting](troubleshooting.md).
