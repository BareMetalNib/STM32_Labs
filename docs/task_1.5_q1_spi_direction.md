---
title: Lab note
Task: 1.5 Q1
Name: SPI1 direction
---

# Task 1.5, Q1: SPI1 direction

Part of [[ZeroWrite_Learning_Plan]] Task 1.5. State tracked in [[ZeroWrite_Status]]. Earlier note: [[bringup_notes]]. Pin table: [[pin_table]].

Date: 12.01.26
Branch: Lab.2_ePaper
Display connected? NO

## Goal
Confirm the SPI1 settings for Transmit Only Master

## Sources
* [[F767ZI/RM0410.pdf#page=1347|RM0410 p.1347-1348, SPI_CR1 (BIDIMODE, RXONLY)]]
* [[F767ZI/RM0410.pdf#page=1304|RM0410 pp.1304-1305, 35.5.2 Simplex communications (transmit-only)]]

## Prediction
CubeMX set the settings, so it probably knows better than me.

## Observation
BIDIMODE & RXONLY = 0 after SPI1_Init in main.c
Sources indicate this is correct for Transmit Only Master

## Surprise
Transmit-Only isn't a separate hardware mode
* Full Duplux with receive side ignored.

## Answer (one line)
Confirmed Transmit Only Master uses SPI_DIRECTION_2LINES
RXONLY = 0 is transmit only
* CubeMX labels it 2LINES

## Open question
How to handle the stray data coming in on SPI1. [[F767ZI/RM0410.pdf#page=1305|p.1305]] says ignore.
