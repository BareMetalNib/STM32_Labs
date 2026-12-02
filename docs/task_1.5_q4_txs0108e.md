---
title: Lab Note
Task: 1.5 Q4
Name: TXS0108E and the BUSY contention number
---

# Task 1.5 Q4: TXS0108E and the BUSY contention number

Part of [[ZeroWrite_Learning_Plan| ZeroWrite Task 1.5 Q4]]
State tracked in [[ZeroWrite_Status| ZeroWrite Status]]
Earlier notes: [[task_1.5_q1_spi_direction]], [[task_1.5_q2_PB5_MODER]], [[task_1.5_q3_rst_power]]

Date: 12.02.26
Branch: Lab.2_ePaper
Display connected? NO

## Goal
* Find which side of the TXS0108E (U1) is A and which is B, and which wires are on each
* Find the supply order
* Redo the BUSY contention estimate with the shifter in the path

## Sources
* [[Pico-ePaper/Pico-ePaper-2.9.pdf#page=1|Pico-ePaper-2.9 schematic p.1: U1, P1, J2, BUSY and BUSY']]
* [[Pico-ePaper/TXS0108E.pdf#page=4|TXS0108E p.4 Table 4-1 Pin Functions: pin 8 = A7, pin 13 = B7]]
* [[Pico-ePaper/TXS0108E.pdf#page=6|TXS0108E p.6 Table 5.3 Recommended Operating Conditions: VCCA 1.4 to 3.6 V, VCCB 1.65 to 5.5 V, VCCA <= VCCB]]
* [[Pico-ePaper/TXS0108E.pdf#page=18|TXS0108E p.18 section 7.3.5: pull-ups are 40 kOhm driving low, 4 kOhm driving high; off when OE is Low]]
* [[ZeroWrite_Reference#Results verified on hardware]]: 65 Ohm Nucleo switch, 25 mA pin limit

## Prediction
* The left side of U1 on the drawing is A and faces the Nucleo (wrong, see Surprise)

## Observation
* `BUSY'` (display, J2 ribbon) touches U1 pin 8 = A7
* `BUSY` (Nucleo, P1 harness) touches U1 pin 13 = B7
* So A is the display side and B is the Nucleo side
* Supplies: VCCA on net `3V3` (U2 output), VCCB on net `VCC` (pins 2 and 19 checked on the drawing 12.02.26)
* U2 gets its input from `VCC`, so `VCC` is present before `3V3`: VCCB first, then VCCA. The datasheet allows either supply first (p.1); the wiring sets the order here
* Worst case with the shifter in the path: Nucleo pin Low (about 65 Ohm) against the shifter's High pull-up (4 kOhm): 3.3 V / 4065 Ohm = 0.81 mA

## Surprise
* Where P1 is drawn on the page does not say which side of U1 it uses. The pin numbers do
* The shifter's pull-up, not the Nucleo or display switch, limits the current: about 0.8 mA instead of about 50 mA

## Answer
* A = display side, B = Nucleo side (schematic p.1 and TXS0108E p.4)
* Order: `VCC` (VCCB) comes up first because U2 makes `3V3` (VCCA) from it
* BUSY worst case in the steady state: about 0.81 mA, far below the 25 mA pin limit

## Open question
* The datasheet (p.17 to 18) says one-shot circuits briefly drive the pin harder. I found no current figure for them, so 0.81 mA covers the steady state only
* None on the wiring: `VCC_EN`, U2 VIN and U1 pins 2 and 19 are all checked on the drawing
