---
title: ePaper Pin Table
---


# ePaper pin table 
* NUCLEO-F767ZI
* Pico-ePaper-2.9

## Sources: 
* UM1974 Rev 11 
	* [REF1] p.33 Fig.11 (Zio Pinout)
	* [REF2] p.61 Tbl.19 (F767ZI Pin Assignments)
* 2.9 inch ePaper V2
	* [REF3] p.14 Clock Cycle (CC) for CS, DC, RST

| Display | Function         | Nucleo | Zio              | Why                            | Continuity | BreadB |
| ------- | ---------------- | ------ | ---------------- | ------------------------------ | ---------- | ------ |
| VCC     | 3.3 V power      | 3V3    | CN8 pin 7        | Only Zio 3.3v                  | [x]        | 8      |
| GND     | Ground           | GND    | CN8 pin 11       | Same Zio Block                 | [x]        | 7      |
| DIN     | SPI1_MOSI (AF5)  | PB5    | CN7 pin 13 (D22) | Marked MOSI<br>No ETH Conflict | [x]        | 6      |
| CLK     | SPI1_SCK (AF5)   | PA5    | CN7 pin 10 (D13) | Same Block<br>Marked SCK       | [x]        | 5      |
| CS      | GPIO Output High | PD14   | CN7 pin 16 (D10) | Free per [REF2]                | [x]        | 4      |
| DC      | GPIO Output High | PF13   | CN10 pin 2 (D7)  | Free per [REF2]                | [x]        | 3      |
| RST     | GPIO Output High | PE9    | CN10 pin 4 (D6)  | Free per [REF2]                | [x]        | 2      |
| BUSY    | GPIO Input       | PF12   | CN7 pin 20 (D8)  | Free per [REF2]                | [x]        | 1      |

BreadB: row number. Nucleo wire in column `a`, jumper `e` to `f` across the center gap, ePaper wire in column `j`.

## SPI1 settings
- Transmit Only Master, 8-bit, MSB first, CPOL low, CPHA 1 edge (mode 0)
- Prescaler 32 from 96 MHz APB2 = 3 MHz SCK (display limit about 20 MHz)
- NSS: software (CS driven by a GPIO pin)

## Checks before power
- [x] VCC to GND not shorted
- [x] Display VCC goes to 3V3, not 5V
	* Display has a VCC Max of 4 V

[REF1]: [[F767ZI/UM1974.pdf#page=33]]
[REF2]: [[F767ZI/UM1974.pdf#page=61]] 
[REF3]: [[Pico-ePaper/2.9inch-e-paper-v2-specification.pdf#page=14]]