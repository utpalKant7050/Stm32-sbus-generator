# BluePill LoRa SBUS RC

A simple long-range RC link using:

- STM32 Blue Pill
- RA-02 LoRa module (SX1278)
- Analog joystick transmitter
- SBUS receiver output for flight controller input

## Overview

This project sends joystick analog inputs over LoRa from one Blue Pill to another Blue Pill.  
The receiver converts the received values into an SBUS stream and feeds it to a flight controller such as Cube Orange through an inverter stage.

## System Architecture

```text
Joystick -> BluePill TX -> RA-02 ~~~ LoRa Link ~~~ RA-02 -> BluePill RX -> SBUS inverter -> Flight Controller RCIN