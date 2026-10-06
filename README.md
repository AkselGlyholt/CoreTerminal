# Reactor Console

A PlatformIO firmware project for the Arduino GIGA R1 + GIGA Display Shield. It drives an LVGL touch UI (an "alignment" puzzle screen that hands off to a second screen once solved) alongside a 16x2 I2C LCD, three analog knobs, and a keypad fed over serial by a second device.

## Hardware

- Arduino GIGA R1 WiFi (STM32H7)
- Arduino GIGA Display Shield
- 16x2 I2C LCD at address `0x27` (`LiquidCrystal_I2C`)
- 3 potentiometers on `A0`, `A1`, `A2`
- A second Arduino (Uno) with a matrix keypad attached, wired to the GIGA's `Serial1` (9600 baud). The Uno runs the `Keypad` library locally and forwards key presses as single ASCII characters — the alignment screen advances to the second screen on `'A'` once the puzzle is solved, and `'D'` restarts the GIGA from the beginning at any point (relocks the lock and resets every screen). The Uno's own sketch isn't part of this repo.
- An 8-bit shift register (e.g. 74HC595) driving 8 LEDs, wired to data pin 7, clock pin 5, and latch pin 6. Used by the phase 3 screen's light-chase puzzle.
- USB cable for flashing/serial monitor

## Prerequisites

- [PlatformIO](https://platformio.org/install) — either the [VS Code extension](https://platformio.org/install/ide?install=vscode) or the [PlatformIO Core CLI](https://docs.platformio.org/en/latest/core/installation/index.html) (`pip install platformio` or `brew install platformio`)
- USB drivers for the GIGA R1 (usually automatic on macOS/Linux; PlatformIO installs what it needs)

You don't need to install the Arduino IDE or manually fetch libraries — PlatformIO resolves the `ststm32` platform, the `arduino` framework, and all `lib_deps` automatically on first build.

You will also need a second sketch (Arduino IDE or a separate PlatformIO project) flashed to the Uno that scans the keypad with the `Keypad` library and writes key presses out over its serial port to the GIGA. That sketch isn't part of this repo, but its `Serial.begin(...)` must be set to **9600 baud** to match the GIGA's `Serial1.begin(9600)` in `main.cpp` — a mismatch here means the GIGA reads garbage bytes instead of key presses.

## Setup

```bash
git clone <this-repo-url>
cd untitled
pio pkg install   # fetches the platform/framework/libraries declared in platformio.ini
```

## Build

```bash
pio run                        # build the default env (giga_r1_m7)
```

## Upload

```bash
pio run -t upload              # flash the main firmware
pio device monitor -b 115200   # open the serial monitor (Serial.begin(115200) in main.cpp)
```

Plug the GIGA R1 in over USB before running `upload`. If the board doesn't enumerate, tap its reset button once to drop into the bootloader.

### Start on a later screen for debugging

The debug firmware currently starts on screen 2, so it can run without the potentiometers needed to solve screen 1. To change the starting point, set `DEBUG_START_SCREEN` to `1`, `2`, or `3` in `[env:giga_r1_m7_debug]` in `platformio.ini`, then build and flash it:

```bash
pio run -e giga_r1_m7_debug -t upload
```

The choice is compiled into the firmware; changing it requires reflashing. Flash `giga_r1_m7` to restore the normal screen-1 start. An invalid screen number fails the build.

## Environments

`platformio.ini` defines firmware, debug, simulator, and diagnostic environments:

- **`giga_r1_m7`** (default) — the full firmware: LVGL UI, display shield, LCD, pots, and keypad input.
- **`giga_r1_m7_debug`** — the same firmware with a configurable starting screen.
- **`i2c_scanner`** — a standalone diagnostic build with no LVGL/display dependencies, used to find I2C device addresses on the bus. Run it, read the addresses, then reflash the real firmware:

  ```bash
  pio run -e i2c_scanner -t upload
  pio device monitor
  pio run -e giga_r1_m7 -t upload   # back to normal
  ```

## Project layout

```
src/
  main.cpp             setup()/loop(), display + LCD + pot/serial wiring
  audio/                tone/beeper helpers
  components/           reusable LVGL widgets (button, knob, panel, numberInput, statusItem, waveform)
  input/                analog pot reading
  screens/
    alignment/          phase 1: the coil-alignment puzzle screen
    second/              phase 2: keyed-in core parameters
    third/                phase 3: shift-register LED chase + light-sequence puzzle
  shell/                persistent chrome (top bar, core sidebar, bottom bar) shared across screens
  theme/                shared style tokens
  i2c_scanner.cpp       source for the i2c_scanner env only
include/lv_conf.h       LVGL 9.x configuration
```

## Notes

- `LV_CONF_PATH` is pointed at `include/lv_conf.h` via a build flag — don't move that file without updating `platformio.ini`.
- `lvgl` is pinned to `9.5.0` exactly; `include/lv_conf.h` matches that config layout, so bumping the version needs a matching config update.
- `lib_ignore = SPI` is intentional (LVGL's SPI-only backends are compiled out). If you ever wire up an SD card, an SPI sensor, or `LV_USE_TFT_ESPI`, remove that line first or you'll get a missing `SPI.h` error.
- The `Keypad` entry in `lib_deps` is a leftover: the library doesn't support the GIGA's CPU architecture, which is why keypad scanning was moved to a separate Uno that talks to the GIGA over `Serial1` instead of running on-board. Nothing in `src/` includes `Keypad.h`.
