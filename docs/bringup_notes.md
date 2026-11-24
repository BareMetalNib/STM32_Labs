---
title: Bring-up Notes, Task 1.4
---

# Bring-up notes: Task 1.4 (control-pin verification, display unplugged)

Date: 11.24.2026
Branch: Lab.2_ePaper
Display connected? NO
How I made contact with the pins:
* Through 8-Wire harness connected to e column of the breadboard

## Sources
* UM1974 p.33 Fig.11 (Zio pinout) and p.38 Tbl.13: 3V3 pin on CN8 pin 7
* STM32F767 datasheet p.108 Table 15 (Current Characteristics): I_IO sunk 25 mA, sourced -25 mA
* STM32F767 datasheet p.159 Table 67 (Output Voltage Characteristics): V_OL / V_OH, used for the 65 Ω switch resistance
* Waveshare 2.9 inch e-paper V2 specification p.12 Table 3.2-1 (DC Characteristics): V_OL / V_OH, used for the display's switch resistance
* RM0410 GPIO chapter: BSRR, ODR, IDR register descriptions; the figure of one I/O pin

## Test A: powered check (display unplugged)

| Measurement            | Probes (red / black) | Meter range | Reading | Notes |
| ---------------------- | -------------------- | ----------- | ------- | ----- |
| VCC strip vs GND strip | row 24 / row 20      | 5 DCV       | ~3.3V   |       |

## Test B: control pins, driven from my code

Write the Expected column BEFORE measuring.

| Pin       | Moment             | Commanded     | ODR bit | IDR bit | Expected (meter) | Reading (meter) | Notes |
| --------- | ------------------ | ------------- | ------- | ------- | ---------------- | --------------- | ----- |
| CS (PD14) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| CS (PD14) | after BR14 write   | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| CS (PD14) | after set write    | High          | 1       | 1       | 3.3V             | 3.3V            |       |
| DC (PF13) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| DC (PF13) | after reset write  | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| DC (PF13) | after set write    | High          | 1       | 1       | 3.3V             | 3.3V            |       |
| RST (PE9) | after MX_GPIO_Init | High (CubeMX) | 1       | 1       | 3.3V             | 3.3V            |       |
| RST (PE9) | after reset write  | Low           | 0       | 0       | 0.0V             | 0.0V            |       |
| RST (PE9) | after set write    | High          | 1       | 1       | 3.3V             | 3.3V            |       |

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
| Floating (nothing attached) | 0       | 0.9V  | Undefined voltage. Set to NOPULL with nothing attached. Measured with the digital meter. |
| Tied to 3V3                 | 1       | 3.3V  | Tied (Forced) High                                     |
| Tied to GND                 | 0       | 0.0V  | Tied (Forced) Low                                      |

## Contention Analysis

Data Sheet Limits:
* [[DSF767ZI.pdf#page=108|p.108 Table 15: Current Characteristics]]
* IO Pins have a max of 25 mA

Switch Resistance:
* [[DSF767ZI.pdf#page=159|p.159 Table 67: Output Voltage Characteristics]]
*  V<sub>OL</sub>
	* I<sub>IO</sub> = 20 mA
		* 2.7 V ≤ V<sub>DD</sub> ≤ 3.6 V
	* Max = 1.3 V
	* R = 65 Ω
* V<sub>OH</sub>
	* I<sub>IO</sub> = -20 mA
		* 2.7 V ≤ V<sub>DD</sub> ≤ 3.6 V
	* Min = V<sub>DD</sub> – 1.3 V
	* R = 65 Ω (1.3 V ÷ 20 mA)
* Assuming Switch Resistance of ~65 Ω
* [REF1] ≈ 50 mA (3.3V ÷ 65 Ω) V<sub>OL</sub>
* ≈ 50 mA (3.3V ÷ 65 Ω) V<sub>OH</sub>

| Signal       | Driver  | Path                                    | Current vs Limit                                                                                                                                            |     |
| ------------ | ------- | --------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- | --- |
| CS           | Nucleo  | 3V3-><br>Switch-><br>PD14 -><br>GND<br> | Current Max:<br>* ≈ 50 mA [REF1]<br>		* A worst case figure<br>		* Real current is at least this<br>Current Limit:<br>* 25 mA<br>May cause permanent damage |     |
| DC           | Nucleo  | 3V3-><br>Switch-><br>PF13 -><br>GND     | Same as CS                                                                                                                                                  |     |
| RST          | Nucleo  | 3V3-><br>Switch-><br>PE9 -><br>GND      | Same as CS                                                                                                                                                  |     |
| BUSY (Input) | Display | None                                    | Near Zero. Input Leakage Only                                                                                                                               |     |

* Mirror case (Low pin tied to 3V3) gives the same magnitude through the GND-side switch
* If BUSY is driven by the MCU and Display, one driven High, the other Low, would create a path from 3V3 to GND whose current was only limited by the resistance of the two devices switches
	* V<sub>OL</sub>
		* I<sub>OL</sub> = 100 µA
		* Max = 0.1 V<sub>DDIO</sub> = 0.33 V (V<sub>DDIO</sub> assumed 3.3 V, display VCC is on 3V3)
		* R = 3.3K Ω 
			* 0.33 V ÷ 100 µA
	* V<sub>OH</sub>
		* I<sub>OH</sub> = 100 µA
		* Min = 0.9 V<sub>DDIO</sub> = 2.97 V
		* Drop = 3.3 V - 2.97 V
		* R = 3.3K Ω
			* 0.33 V ÷ 100 µA
	* [[2.9inch-e-paper-v2-specification.pdf#page=12|p.12 Table 3.2-1 DC Characteristics]]
	* Case A (Nucleo High, display Low): at least ≈ 1 mA (3.3V ÷ (65 Ω + 3.3K Ω))
	* Case B (Nucleo Low, display High): at least ≈ 1 mA (3.3V ÷ (65 Ω + 3.3K Ω))
	* About 25 times below the Nucleo's 25 mA pin limit; the display's weaker switch limits the current
	* Display's own current limit: none listed. Waveshare spec Table 3.1-1 (Maximum Ratings) gives only V<sub>CI</sub> -0.5 to +4.0 V and temperature/humidity ranges, so the display's tolerance for this fault is unknown

## Open questions / things to verify
* SPI Direction Mismatch
	* Transmist Only vs 2 LINES (SPI_MOSI)
* Skipped SPI Loopback test
	* Waiting for 22 AWG Solid Core wire for jumpers
* liveWatch Works
	* Kind of? Keep an eye on it.

## Self-check (answer without help first)

* Which of ODR and IDR says anything about an input pin, and why?
	* IDR tells you if the input pin is receiving information from a source.
* What does the meter tell me that ODR does not?
	* Meter tells me the exact voltage
		* What voltage is currently on the wire
	* ODR tells me the command value.
		* Should it be high or low
* #### ODR vs IDR
	* ODR is the MCU's requested value for the pin
	* IDR is the *actual* value of the pin
	* Mnemonic
		* O<sub>h</sub> D<sub>o you</sub> R<sub>eckon?</sub>
		* I D<sub>o</sub> R<sub>eckon!</sub>
* #### BSRR
	* Write only (Set or Reset) and *atomic* by nature
		* Prevents pin corruption
* #### Accidental Drain without Resistance
	* Calculated the resistance of the switch in the GPIO to 65 Ω
	* If continuity is formed between 3V3 through a High Pin to GND the resulting amperage of 50 mA exceeds the 25 mA limit
		* [[DSF767ZI.pdf#page=159|p.159 Table 67: Output Voltage Characteristics]]
		* [[DSF767ZI.pdf#page=108|p.108 Table 15: Current Characteristics]]
