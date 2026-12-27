# 6 GHz Signal Generator

This sketch turns an Arduino Uno and a MAX2871 board into a signal generator. You type a frequency in the Serial Monitor, and the board outputs that frequency.

It covers **23.5 MHz to 6000 MHz**. When the sketch starts, the output is **35.113 MHz**. The board's reference clock is **60 MHz**. Both RF outputs are on, at **+5 dBm**.

The board drawings, gerbers, and parts list are in this same repository.

## What you need

- The Project 3 signal-generator board
- An Arduino Uno
- The [MAX2871 library](https://github.com/Nullkraft/MAX2871)
- [PlatformIO](https://platformio.org/) in Visual Studio Code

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
