# TinyUF2 Bootloader

[![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](https://opensource.org/licenses/MIT)[![Build Status](https://github.com/adafruit/tinyuf2/workflows/Build/badge.svg)](https://github.com/adafruit/tinyuf2/actions)![CodeRabbit Pull Request Reviews](https://img.shields.io/coderabbit/prs/github/adafruit/tinyuf2?utm_source=oss&utm_medium=github&utm_campaign=adafruit%2Ftinyuf2&labelColor=171717&color=FF570A&link=https%3A%2F%2Fcoderabbit.ai&label=CodeRabbit+Reviews)[![Greptile: The War on Bugs](https://www.greptile.com/badge.svg)](https://www.greptile.com/?utm_source=oss_badge&utm_medium=readme&utm_campaign=greptile_for_open_source)

> **Dwenguino fork.** This is Dwengo's fork of [adafruit/tinyuf2](https://github.com/adafruit/tinyuf2). It adds the
> UF2 bootloader for the **Dwenguino v3** (ESP32-S3, 8 MB flash). Everything else is upstream TinyUF2, kept in sync
> with Adafruit's `master`. See [Dwenguino v3](#dwenguino-v3) below; the rest of this README is upstream's.

## Dwenguino v3

The board definition is in [`ports/espressif/boards/dwenguino_v3`](ports/espressif/boards/dwenguino_v3). With the
bootloader installed, the Dwenguino shows up as a USB drive named `DWENGUINO3`; copy a `.uf2` file onto it to install
a program.

### Enter UF2 mode

Press reset, then press the **S** button within half a second (or hold **S** while pressing reset). The board also
enters UF2 mode when it has no valid program yet. The board has no status LED for the bootloader, so watch for the
`DWENGUINO3` drive.

Holding the **C** button (GPIO0) while pressing reset starts the ESP32-S3 ROM serial bootloader instead. Use that to
install or repair TinyUF2 itself.

### Build and flash the bootloader

Install [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/) (TinyUF2 is tested
with v6.1), then from the repository root:

```
git submodule update --init
. ~/esp/esp-idf/export.sh   # use the folder where you installed ESP-IDF
idf.py -C ports/espressif -B build-dwenguino_v3 -DBOARD=dwenguino_v3 build
idf.py -C ports/espressif -B build-dwenguino_v3 -DBOARD=dwenguino_v3 -p /dev/ttyACM0 flash
```

Run the `export.sh` line in every new terminal before using `idf.py`; it sets `IDF_PATH` and puts `idf.py` on your
`PATH`. `~/esp/esp-idf` is the default install folder in Espressif's guide; if you installed ESP-IDF elsewhere, use
that path instead.

The images, including `combined.bin` (all images merged at offset 0), land in `ports/espressif/_bin/dwenguino_v3`.
To flash only that file: `esptool --chip esp32s3 write-flash 0x0 combined.bin`.

### Make a UF2 file for your program

Convert the application `.bin` with [`uf2conv.py`](https://github.com/microsoft/uf2/blob/master/utils/uf2conv.py),
base address `0x00` and family `ESP32S3`:

```
uf2conv.py firmware.bin -c -b 0x00 -f ESP32S3
```

### Status

- The USB ID `0x303A:0x7002` is a placeholder until Dwengo's own product ID is approved; don't ship boards with it.
- There is no double-reset circuit, so double-tapping reset does not enter UF2 mode; use the S button.

## About TinyUF2

This repo is cross-platform UF2 Bootloader projects for MCUs based on [TinyUSB](https://github.com/hathach/tinyusb)

```
.
├── apps              # Useful applications such as self-update, erase firmware
├── lib               # Sources from 3rd party such as tinyusb, mcu drivers ...
├── ports             # Port/family specific sources
│   ├── espressif
│   │   └── boards/   # Board specific sources
│   │   └── CMakeLists.txt  # CMake project for this port
│   └── mimxrt10xx
├── src               # Cross-platform bootloader sources files
```

## Features

Supported features are

- Double tap to enter DFU, reboot to DFU and quick reboot from application
- DFU with MassStorage (MSC)
- Self update with uf2 file
- Indicator: LED, RGB, TFT
- Debug log with uart/swd

Not all features are implemented for all MCUs, following is supported MCUs and its feature

| MCU                | MSC  | Double Reset | Self-update | Write Protection | Neopixel | TFT  |
|:-------------------| :--: | :----------: |:-----------:| :--------------: |:--------:| :--: |
| ESP32 S2/S3/S31/P4 |  ✔   |   Need RC    |      ✔      |                  |    ✔     |  ✔   |
| K32L2              |  ✔   |      ✔       |             |                  |          |      |
| LPC55              |  ✔   |      ✔       |             |                  |    ✔     |      |
| MAX32              |  ✔   |      ✔       |      ✔      |                  |          |      |
| iMXRT              |  ✔   |      ✔       |      ✔      |                  |    ✔     |      |
| SAMD51             |  ✔   |              |      ✔      |        ✔         |    ✔     |      |
| STM32F3            |  ✔   |      ✔       |      ✔      |        ✔         |    ✔     |      |
| STM32F4            |  ✔   |      ✔       |      ✔      |        ✔         |    ✔     |      |
| STM32H5            |  ✔   |      ✔       |      ✔      |        ✔         |          |      |
| STM32H7            |  ✔   |      ✔       |             |                  |          |  ✔   |
| STM32L4            |  ✔   |      ✔       |             |                  |    ✔     |      |

## Supported MCUs and Boards

Please refer to [supported boards](./supported_boards.md) for the complete list of supported MCUs and boards.

## Build and Flash

Following is generic compiling information. Each port may require extra set-up and slight different process e.g esp32s2
require ESP-IDF.

### Clone

Clone this repo with its submodule

```
git clone git@github.com:adafruit/tinyuf2.git tinyuf2
cd tinyuf2
git submodule update --init
```

### Compile

Firstly we need to get all submodule dependency for our board using `tools/get_deps.py` script with either family input or using --board option. You only need to do this once for each family

```
python tools/get_deps.py stm32f4
python tools/get_deps.py --board feather_stm32f405_express
```

Then build a board from the repository root with CMake, the way CI builds it (Espressif uses ESP-IDF's `idf.py`, see
[its README](ports/espressif/README.md)):

```
cmake -B build -G Ninja -DBOARD=feather_stm32f405_express ports/stm32f4
cmake --build build
```

The bootloader images land in `ports/<port>/_bin/<board>` (`-DARTIFACT_PATH=<dir>` puts them elsewhere). Each
application the port supports (self-update, blinky, ...) is built as its own CMake project in `build/apps/<app>`, its
UF2 in `_bin/<board>/apps`.

### Flash

Each port adds a flash target for each tool it supports; install the tool first, then build the target. For example
feather_stm32f405_express through the STM32 ROM DFU bootloader:

```
cmake --build build --target tinyuf2-dfu-util
```

| Target                         | Tool                                             | Ports                                                    |
|--------------------------------|--------------------------------------------------|----------------------------------------------------------|
| `tinyuf2-jlink`                | J-Link `JLinkExe`                                | boards whose `board.cmake` sets `JLINK_DEVICE`           |
| `tinyuf2-stlink`               | `STM32_Programmer_CLI`                           | stm32f3, stm32f4, stm32h5, stm32h7, stm32l4              |
| `tinyuf2-pyocd`                | pyOCD                                            | kinetis_k32l2, lpc55, mimxrt10xx                         |
| `tinyuf2-dfu-util`             | dfu-util to the STM32 ROM DFU bootloader         | stm32f4, stm32h5, stm32l4                                |
| `tinyuf2-openocd`              | OpenOCD                                          | ch32v20x (WCH's fork), maxim (ADI's)                     |
| `tinyuf2-sdp`                  | `sdphost`/`blhost` to the i.MX RT ROM            | mimxrt10xx, see [its README](ports/mimxrt10xx/README.md) |
| `tinyuf2-teensy`               | `teensy_loader_cli`                              | teensy40, teensy41                                       |
| `tinyuf2-erase-jlink`          | J-Link `JLinkExe` erase                          | boards whose `board.cmake` sets `JLINK_DEVICE`           |
| `tinyuf2-erase-external-jlink` | J-Link `JLinkExe` erase of the external flash    | mimxrt10xx                                               |
| `<app>-uf2`                    | `uf2conv.py --deploy` to the bootloader drive    | each application a port builds, except espressif         |

Make's ST-LINK, st-flash, pyOCD and DFU erase helpers are removed: erase with the tool's own command for your chip.

### Debug

To compile for debugging configure with `-DCMAKE_BUILD_TYPE=Debug`, this will mostly change the compiler optimization
(`-Og` in place of the default MinSizeRel's `-Os`)

```
cmake -B build -G Ninja -DBOARD=feather_stm32f405_express -DCMAKE_BUILD_TYPE=Debug ports/stm32f4
cmake --build build
```

#### Log

Should you have an issue running example and/or submitting an bug report. You could enable TinyUSB built-in debug logging with optional `-DLOG=`.
- **LOG=1** will print message from bootloader and error if any from TinyUSB stack.
- **LOG=2** and **LOG=3** will print more information with TinyUSB stack events

```
cmake -B build -G Ninja -DBOARD=feather_stm32f405_express -DCMAKE_BUILD_TYPE=MinSizeRel -DLOG=1 ports/stm32f4
cmake --build build
```

#### Logger

By default log message is printed via on-board UART which is slow and take lots of CPU time comparing to USB speed. If your board support on-board/external debugger, it would be more efficient to use it for logging. There are 2 protocols:

- `-DLOGGER=RTT`: use [Segger RTT protocol](https://www.segger.com/products/debug-probes/j-link/technology/about-real-time-transfer/)
  - Cons: requires jlink as the debugger.
  - Pros: work with most if not all MCUs
  - Software viewer is JLink RTT Viewer/Client/Logger which is bundled with JLink driver package.

```
cmake -B build -G Ninja -DBOARD=feather_stm32f405_express -DCMAKE_BUILD_TYPE=MinSizeRel -DLOG=2 -DLOGGER=RTT ports/stm32f4
cmake --build build
```
