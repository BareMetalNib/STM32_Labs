---
title: Lab Note
Task: 2.3 prep
Name: Logic analyzer check
---

# Task 2.3 prep: Logic analyzer check

Part of [[ZeroWrite_Learning_Plan| ZeroWrite Task 2.3]]
State tracked in [[ZeroWrite_Status| ZeroWrite Status]]

Date: 12.02.26
Branch: Lab.2_ePaper
Display connected? NO

## Goal
* Show that the Lonely Binary analyzer captures on all 8 channels with `sigrok-cli`
* Capture a signal I wrote and understand (PB0 blink)

## Sources
* Lonely Binary kit page (product facts, second-hand; not a datasheet)
* UM1974 p.25 (LD1 on PB0) and p.40 (CN10 pin 31 = D33 = PB0; pins 5, 17, 27 = GND)
* My own code: `GPIOB->BSRR` with `HAL_Delay(1000)` in `main.c`

## Prediction
* One channel goes Low when grounded; others stay High
* PB0 should toggle with 1000 ms per phase, so a 2000 ms cycle

## Observation
* macOS System Information: unnamed USB device, 480 Mb/s, vendor `0x0925`, product `0x3881`
* `sigrok-cli --scan` lists `fx2lafw - Saleae Logic with 8 channels D0 to D7`
* Nothing connected: all 8 channels read 1 (inputs float High)
* One channel at a time grounded with an alligator clip: only that `D` row read 0, for CH0 to CH7 (all 8 pass)
* Once D1 and D2 both read 0: the clip jaws touched two pins
* Jumper with a socket cannot grip the base board's GND pad; the pad needs an alligator clip
* PB0 capture (`samplerate=20k`, `--samples 40000`, `-O ascii`): D0 had about 20,021 Low and 19,977 High samples, one rising and one falling edge, D1 to D7 stayed High. About 1 s per phase

## Surprise
* PulseView from sigrok.org crashes at launch (Intel build wants Intel Python 3.12); `sigrok-cli` works
* "GND" was ambiguous: Nucleo GND is not the analyzer GND until the two are wired together
* The Nucleo's Zio header is female; my jumpers are female-female, so I need the male-to-female ones
* The 1.001 s Low phase suggests `HAL_Delay(1000)` waits one extra tick (from memory; verify in the HAL source)

## Answer
* The analyzer captures on all 8 channels with `sigrok-cli`
* PB0 toggles with 1 s per phase, matching the code (2 s cycle)

## Open question
* PulseView does not launch (see Surprise); use `sigrok-cli` until fixed
* Is the pull-up on the analyzer inputs documented? Only observed here
* Confirm the `HAL_Delay` extra tick in the HAL source
