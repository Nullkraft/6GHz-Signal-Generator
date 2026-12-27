# 6 GHz Signal Generator

This sketch turns an Arduino Uno and a MAX2871 board into a signal generator. You type a frequency in the Serial Monitor, and the board outputs that frequency.

It covers **23.5 MHz to 6000 MHz**. When the sketch starts, the output is **35.113 MHz**. The board's reference clock is **60 MHz**. Both RF outputs are on, at **+5 dBm**.

The Project 3 board. Both RF connectors are in use.

![Project 3 signal-generator board](images/SigGen.jpg)

The same setup tuned to 73.5 MHz. The scope reads about 73.53 MHz.

![Scope capture at 73.5 MHz](images/scope_capture_73.5MHz.jpg)

The board drawings, gerbers, and parts list are in this same repository.

## What you need

- The Project 3 signal-generator board
- An Arduino Uno
- [PlatformIO](https://platformio.org/) in Visual Studio Code
- The MAX2871 driver and `bitfield.h`, below

## Get the driver and bitfield.h

The sketch does not contain the chip driver. PlatformIO reads the `lib_deps` line in `platformio.ini` and compiles that library with the sketch.

**MAX2871 driver.** The updated library is at [github.com/Nullkraft/MAX2871](https://github.com/Nullkraft/MAX2871). This project's `platformio.ini` currently points at a folder on this computer:

```ini
lib_deps =
  /home/mark/projects/embedded-device-drivers/MAX2871_library_dev
```

If your copy is somewhere else, change that line to your folder. To have PlatformIO download the GitHub copy instead, use:

```ini
lib_deps =
  https://github.com/Nullkraft/MAX2871.git
```

**bitfield.h.** The driver calls `bitMask()` and `fieldValue()` from that header. It is not part of the MAX2871 repository, and it does not have a GitHub repository yet. The driver is built with this include path:

```text
-I/home/mark/projects/embedded-libs/include
```

That line is in the driver's `library.json` and `platformio.ini`. Create the folder and put the header here:

```text
~/projects/embedded-libs/include/bitfield.h
```

The compile fails if that file is missing. If you keep the header in a different folder, change the `-I` path in both of those driver files so it matches.

Open this folder in PlatformIO and upload the `uno` environment. Then open the Serial Monitor at **115200** baud.

## Wiring on this board

| Signal | Arduino pin |
| --- | --- |
| CLK | A1 |
| DATA | A2 |
| LE | A3 |
| RF enable | D5 |
| Lock detect | D3 |

The sketch sets these pins for you. D5 is driven high so the RF output path is enabled.

## Using the Serial Monitor

Type a frequency in megahertz and press Enter.

| What you type | What happens |
| --- | --- |
| `100` | Output goes to 100 MHz |
| `2400.5` | Output goes to 2400.5 MHz |
| `help` | Prints the command list |
| `status` | Prints the current frequency |
| `info` | Prints the pin list |

A number below 23.5 or above 6000 is rejected, and the output stays where it was.

## License

GPL-3.0. See [LICENSE](LICENSE).
