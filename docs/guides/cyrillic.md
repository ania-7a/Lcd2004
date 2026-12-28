---
title: Cyrillic and UTF-8
description: Print UTF-8 Russian text with Lcd2004ru and understand which Cyrillic characters are supported.
icon: lucide/languages
tags:
  - Guide
  - Cyrillic
  - Virtual slots
---

# Cyrillic and UTF-8

`Lcd2004ru` extends `Lcd2004xs` with a byte-by-byte UTF-8 decoder and a 43-glyph Cyrillic font. Write normal UTF-8 strings in your sketch; the class maps them to ASCII lookalikes and virtual glyphs automatically.

## Quick start

=== "I2C backpack"

    ```cpp
    #include <Wire.h>
    #include <Lcd2004ru.h>

    Lcd2004ru lcd(0x27, 16, 2);

    void setup() {
        Wire.begin();
        lcd.init();
        lcd.println("Привет, мир!");
        lcd.setPosition(0, 1);
        lcd.print("Температура: 23 C");
    }

    void loop() {}
    ```

=== "4-bit parallel"

    ```cpp
    #include <Lcd2004ru.h>

    Lcd2004ru lcd(12, 11, 5, 4, 3, 2, 16, 2);

    void setup() {
        lcd.init();
        lcd.println("Привет, мир!");
        lcd.setPosition(0, 1);
        lcd.print("Температура: 23 C");
    }

    void loop() {}
    ```

`Lcd2004ru` inherits every `Lcd2004` constructor, so the display size, pins and optional backlight pin work as usual. Save the source file as UTF-8 and pass ordinary string literals. In I2C mode call `Wire.begin()` before `init()`. `Lcd2004ru::init()` takes no arguments and always uses the default 5×8 font. The bundled `examples/russian/russian-text` sketch is the same setup in a complete file.

## Supported characters

`LCD_RU_START` (`0x0410`) and `LCD_RU_END` (`0x044F`) define the supported block: 64 letters from А to я. `LCD_RU_GLYPHS_COUNT` is `43`; the remaining letters reuse ASCII characters with a similar shape, which keeps the glyph table smaller.

- **Included:** А–Я, а–я, plus normal ASCII text, digits and punctuation.
- **Not included:** `Ё` and `ё` (U+0401/U+0451). They fall outside the range; substitute `Е`/`е` or draw your own glyph.
- **Outside the range:** other scripts and symbols are not translated. The decoder emits the last raw byte of the UTF-8 sequence, so they will not display as intended.
- **Invalid UTF-8:** treated as U+FFFD and also falls back to the raw writer.

The 43-shape font is fixed in the header; for different Russian shapes, build on `Lcd2004xs` directly.

## How UTF-8 becomes pixels

`write()` feeds incoming bytes to a small UTF-8 parser. Once a codepoint is complete:

1. If it is inside **U+0410–U+044F**, `LcdRuIndexes` selects an output.
2. Small indices map to digits, `?`, space or Latin letters that look similar to the Cyrillic shape. These are written as plain ASCII and cost no CGRAM slots.
3. The remaining indices point to one of the 43 shapes in `LcdRuGlyphs`. The matching virtual glyph is loaded with `loadVirtualChar()` and written using the returned hardware slot.
4. Anything outside the supported range falls back to writing the last raw byte of its UTF-8 sequence.

```mermaid
flowchart LR
    A[UTF-8 bytes] --> B[parseUtf8]
    B --> C{Complete codepoint?}
    C -->|no| A
    C -->|yes| D{0x0410–0x044F?}
    D -->|yes| E[LcdRuIndexes lookup]
    E --> F{Index 0–63?}
    F -->|yes| G[ASCII digit, space, ? or Latin lookalike]
    F -->|no| H[loadVirtualChar index - 64]
    D -->|no| I[Write last raw byte]
    G --> J[Lcd2004xs::write]
    H --> J
    I --> J
```

Continue with [Cyrillic glyphs and storage](cyrillic-custom.md) for virtual slots, flash storage and custom icons.
