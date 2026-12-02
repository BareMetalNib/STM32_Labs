---
title: Lab Note
Task: 1.5 Q3
Name: Does RST gate panel power?
---

# Task 1.5 Q3: Does RST gate panel power?

Part of [[ZeroWrite_Learning_Plan| ZeroWrite Task 1.5 Q3]]
State tracked in [[ZeroWrite_Status| ZeroWrite Status]]
Earlier notes: [[task_1.5_q1_spi_direction]], [[task_1.5_q2_PB5_MODER]]

Date: 12.02.26
Branch: Lab.2_ePaper
Display connected? NO

## Goal
* Find out whether `RST` also switches the display's power (Q31/Q32, net `VCC_EN`)
* Decide how first contact waits after a reset

## Sources
* [[Pico-ePaper/Pico-ePaper-2.9.pdf#page=1|Pico-ePaper-2.9 schematic p.1: Q31, Q32, R33 to R37]]
* [[Pico-ePaper/AO3401.pdf#page=2|AO3401 p.2: V_GS(th) -0.5 / -0.9 / -1.3 V]]
* Demo source `EPD_2in9_V2.c`: `EPD_2IN9_V2_Reset` (lines 107-115), `EPD[[AO3401.pdf#page=2|AO3401 datasheet p.2: V_GS(th) -0.5 / -0.9 / -1.3 V]]rong, see Surprise)

## Observation
* `RST` goes through R35 (1K) to the base of Q32 (S8050, NPN bipolar); Q32's emitter is on ground
* Q32's collector joins Q31's gate and R33 (100K to `VCC_INT`)
* Q31 (AO3401) is a P-channel MOSFET between `VCC_INT` and the display's `VCC`
* Q32 off: R33 holds the gate at `VCC_INT`, V_GS = 0 V, Q31 off, `VCC` unpowered
* Q32 on: gate about 0 V, V_GS = 0 - 3.3 = -3.3 V, below -1.3 V, Q31 on, `VCC` powered
* `RST` High = display powered, `RST` Low = display unpowered
* `VCC_EN` is the midpoint of a divider: R36 (1K) from `RST` to `VCC_EN`, R37 (47K) from `VCC_EN` to ground, about 98% of `RST` (about 3.2 V when High). It feeds U2's EN (pin 3); R3 (100K) also pulls EN to ground. Checked on the drawing 12.02.26. U2 pin 1 (VIN) is on `VCC`
* Demo reset: `RST` High 10 ms, Low 2 ms, High 10 ms; `Init` then waits 100 ms, then `ReadBusy`, then command `0x12`

## Surprise
* `RST` is also the power switch, not just a reset line
* A reset pulse briefly cuts the display's power

## Answer
* Yes: `RST` High powers the display through Q32 and Q31, so the display only works while `RST` is High
* First contact: after `RST` goes High, wait (demo: 10 ms, then 100 ms), then wait for BUSY low with a timeout (Plan Task 2.3). No commands while `RST` is Low

## Open question
* How far `VCC` droops during the 2 ms Low pulse (sources do not say). Measure in Task 2.3
