---
title: Installation
description: Add Lcd2004 to PlatformIO or Arduino IDE and verify that the headers are visible.
icon: lucide/package
tags:
  - Guide
---

# Installation

Lcd2004 is distributed through the PlatformIO Registry and the Arduino Library Manager. It is header-only, so installation is just adding the library to your project.

## PlatformIO

Add the library to `lib_deps` in `platformio.ini`:

```ini title="platformio.ini" hl_lines="5"
[env:uno]
platform = atmelavr
board = uno
framework = arduino
lib_deps = ania-7a/Lcd2004
```

PlatformIO resolves and downloads the library on the next build. From the project directory:

```bash
pio run -t upload
```

To pin a release or a compatible range, use the usual PlatformIO syntax, for example `ania-7a/Lcd2004@^2.4.1`. Remove the constraint to follow the latest release.

## Arduino IDE

1. Open **Sketch → Include Library → Manage Libraries...**.
2. Search for **Lcd2004**, select the library and click **Install**.
3. Select your board and port, then open an example from **File → Examples → Lcd2004**.

For an offline or manual install, download the archive from the [latest release](https://github.com/ania-7a/Lcd2004/releases/latest) and use **Sketch → Include Library → Add .ZIP Library...**. Keep the `src/` folder intact if you copy files into the sketchbook libraries folder by hand.

## What gets installed

The library provides four headers: `<Lcd2004.h>`, `<Lcd2004xs.h>`, `<Lcd2004ru.h>` and `<Lcd2004gfx.h>`. Include only the one for the class you use; higher layers include the ones below them. The class overview is on the [home page](../index.md#classes), and the bundled `examples/` folder is described in [Bundled examples](examples.md).

## Verify the installation

Open `examples/core/hello-world` and compile it for your board. A successful compile confirms that the header is visible and the board package is installed. Wiring and upload come next.

If compilation fails with `Lcd2004.h: No such file or directory`, the library is not in the active project or sketchbook; recheck `lib_deps` in PlatformIO or the installation entry in the Arduino Library Manager.

Next: [Quickstart](quickstart.md) for a full first sketch, or [Wiring I2C](wiring-i2c.md) / [Wiring parallel](wiring-parallel.md) if the display is not connected yet.
