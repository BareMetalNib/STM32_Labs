---
title: Bring-up Notes, Task 1.4
---

# Bring-up notes: Task 1.4 (control-pin verification, display unplugged)

Date: 11.20.2026
Branch: Lab.2_ePaper
Display connected? NO
How I made contact with the pins:
* Through 8-Wire harness connected to e column of the breadboard

## Sources
* UM1974 p.33 Fig.11 (Zio pinout) and p.38 Tbl.13: 3V3 pin on CN8 pin 7
* STM32F76x datasheet p.256 Tbl.15: I_IO sunk 25 mA, sourced -25 mA (as I noted it; confirm the document number)
* RM0410 GPIO chapter: BSRR, ODR, IDR register descriptions; the figure of one I/O pin
* (add more as I use them)

## Test A: powered check (display unplugged)

| Measurement            | Probes (red / black) | Meter range | Reading | Notes |
| ---------------------- | -------------------- | ----------- | ------- | ----- |
| VCC strip vs GND strip | col 24 / col 20      | 5 DVC       | ~3.3V   |       |

## Test B: control pins, driven from my code

Write the Expected column BEFORE measuring.

| Pin       | Moment             | Commanded     | ODR bit | IDR bit | Expected (meter) | Reading (meter) | Notes |
| --------- | ------------------ | ------------- | ------- | ------- | ---------------- | --------------- | ----- |
| CS (PD14) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| CS (PD14) | after BR14 write   | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| CS (PD14) | after set write    | High          | 1       | 1       | 3.3V             | 2.5V            |       |
| DC (PF13) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| DC (PF13) | after reset write  | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| DC (PF13) | after set write    | High          | 1       | 1       | 3.3V             | 2.5V            |       |
| RST (PE9) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| RST (PE9) | after reset write  | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| RST (PE9) | after set write    | High          | 1       | 1       | 3.3V             | 2.5V            |       |

My code for each write (paste the lines):
GPIOD->BSRR = GPIO_BSRR_BR14;
GPIOE->BSRR = GPIO_BSRR_BR9; 
GPIOF->BSRR = GPIO_BSRR_BR13; 

GPIOD->BSRR = GPIO_BSRR_BS14;
GPIOE->BSRR = GPIO_BSRR_BS9;
GPIOF->BSRR = GPIO_BSRR_BS13;

## BUSY (PF12 :: D8) GPIO Input Only
Tested with board powered off between wire moves

| Condition                   | IDR bit | Meter | Notes                                                  |
| --------------------------- | ------- | ----- | ------------------------------------------------------ |
| Floating (nothing attached) | 0       | 0.9V  | Undefined voltage. Set to NOPULL with nothing attached |
| Tied to 3V3                 | 1       | 3.3V  | Tied (Forced) High                                     |
| Tied to GND                 | 0       | 0.0V  | Tied (Forced) Low                                      |

## Contention Analysis

Data Sheet Limits:
* [[DS_stm32f767zi.pdf#page=108|p.108 Table 15: Current Characteristics]]
* IO Pins have a max of 25 mA

Switch Resistance:
* [[DS_stm32f767zi.pdf#page=159|p.159 Table 67: Output Voltage Characteristics]]
*  V<sub>OL</sub>
	* I<sub>IO</sub> = 20 mA
		* 2.7 V ≤ V<sub>DD</sub> ≤ 3.6 V
	* Max = 1.3 V
	* R = 65 Ω 
* V<sub>OH</sub>
	* I<sub>IO</sub> = -20 mA
		* 2.7 V ≤ V<sub>DD</sub> ≤ 3.6 V
	* Min = V<sub>DD</sub> – 1.3 V
* Assuming Switch Resistance of ~65 Ω

| Signal       | Driver  | Path                                    | Current vs Limit                                                                     |
| ------------ | ------- | --------------------------------------- | ------------------------------------------------------------------------------------ |
| CS           | Nucleo  | 3V3-><br>Switch-><br>PD14 -><br>GND<br> | Current Max:<br>* ~50 mA <br>Current Limit:<br>* 25 mA<br>May cause permanent damage |
| DC           | Nucleo  | 3V3-><br>Switch-><br>PF13 -><br>GND     | Same as CS                                                                           |
| RST          | Nucleo  | 3V3-><br>Switch-><br>PE9 -><br>GND      | Same as CS                                                                           |
| BUSY (Input) | Display | None                                    | Near Zero. Input Leakage Only                                                        |

* Mirror case (Low pin tied to 3V3) gives the same magnitude through the GND-side switch
* If BUSY is driven by the MCU and Display, it might cause a short. The signals fight it would heat up.
## Open questions / things to verify

-

## Self-check (answer without help first)

* Which of ODR and IDR says anything about an input pin, and why?
	* IDR tells you if the input pin is receiving information from a source.
* What does the meter tell me that ODR does not?
	* Meter tells me the exact voltage
		* What voltage is currently on the wire
	* ODR just tells me if the required voltage was met to flip a bit.
		* Was it brought high or low
