---
title: Lab Note
Task: 1.5 Q2
Name: PB5 and GPIOB->MODER
---

# Task 1.5 Q2: PB5 and GPIOB->MODER

Part of [[ZeroWrite_Learning_Plan| ZeroWrite Task 1.5 Q2]]
State tracked in [[ZeroWrite_Status| ZeroWrite Status]]

Date: 12.01.26
Branch: Lab.2_ePaper
Display connected? NO

## Goal
* Check `Base.ioc` has `SPI1_MOSI` on `PB5`
* Read GPIOB-MODER and compare with expected value

## Sources
* [[ZeroWrite_Reference#Results verified on hardware]]
* [[RM0410.pdf#page=231|RM0410 p.231 6.4.1 - GPIO Mode Register]]

## Prediction
* `Base.IOC` has the correct pin
* GPIOB->MODER will be the same as the Reference
	* MODER5 must be 0b10
	* 2U << (5 * 2)

## Observation
* `Base.IOC:156` has `PB5.Signal = SPI1_MOSI`
* 0x18004A81 confirmed in STM32 Registers
	* PA7 still on ETH
	* PB5 for MODER reads 0b10

## Surprise
* None

## Answer
 SPI1_MOSI is  PB5 in the `Base.IOC` and the `GPIOB->MODER` matches the expected value

## Open question
Which Alternate Function does PB5 use? AFRL
