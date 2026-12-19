# STM32 Labs

Hardware bring-up and bare-metal/HAL peripheral labs on the STM32F767ZI (ARM Cortex-M7). Current lab: driving a Waveshare Pico-ePaper 2.9" V2 (black/white) over SPI1.

![NUCLEO-F767ZI wired to Waveshare 2.9" e-Paper displaying test pattern](docs/setup.jpg)

## Hardware

- NUCLEO-F767ZI (STM32F767ZIT6, Cortex-M7)
- Waveshare Pico-ePaper-2.9 V2, 296x128, 3.3 V logic
- Breadboard and jumper wires

## Wiring

| Display | Nucleo pin | Zio    |
| ------- | ---------- | ------ |
| VCC     | 3V3        | CN8-7  |
| GND     | GND        | CN8-11 |
| DIN     | PB5 (SPI1 MOSI) | CN7-13 |
| CLK     | PA5 (SPI1 SCK)  | CN7-10 |
| CS      | PD14       | CN7-16 |
| DC      | PF13       | CN10-2 |
| RST     | PE9        | CN10-4 |
| BUSY    | PF12       | CN7-20 |

Power the display from 3V3 only. Its VCC maximum is 4 V.

SPI1: transmit-only master, mode 0, 8-bit, MSB first, 3 MHz (prescaler 32 on 96 MHz APB2). CS is a plain GPIO.

Full table with sources: [docs/pin_table.md](docs/pin_table.md).

## Layout

- `Base/` is the CubeMX/CMake project. `Base/Base.ioc` is the pin and clock source of truth.
- `Base/Core/Src/main.c` holds the lab code.
- `Base/Drivers/epd/` is the Waveshare display driver, lightly adapted for HAL SPI.
- `docs/` holds lab notes: pin table, bring-up measurements, and short write-ups of what I checked and why.

## Build and flash

Open `Base/` in VS Code with the STM32Cube extension, pick the `Debug` CMake preset, build, and launch the ST-Link configuration in `Base/.vscode/launch.json`.

Toolchain: GNU Arm Embedded from the STM32Cube bundle, CMake, Ninja. Firmware package: STM32Cube FW_F7 V1.17.4.

## Behavior

On reset the board draws a test pattern, puts the panel to sleep, and lights the blue LED. The user button re-initializes the panel and clears it.

## Docs notes

The notes cite datasheets and reference manuals by document and page. The PDFs are not in this repo:

- UM1974 (Nucleo-144 user manual)
- RM0410 (STM32F76xxx reference manual)
- STM32F767 datasheet
- Waveshare 2.9 inch e-paper V2 specification

## Roadmap

- Replace HAL SPI and GPIO calls with register-level drivers (`SPI1`, `GPIOx->BSRR`) using RM0410.
- Add non-blocking DMA transfers for the e-Paper frame buffer.

## Licenses

- Waveshare driver in `Base/Drivers/epd/`: MIT, header kept in each file.
- ST HAL and CMSIS in `Base/Drivers/`: see the `LICENSE.txt` in each folder.
- Everything else: see [LICENSE](LICENSE).
