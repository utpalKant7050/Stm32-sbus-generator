# Wiring Guide

## 1. RA-02 to Blue Pill (both transmitter and receiver)

| RA-02 | Blue Pill |
|------|------|
| VCC  | 3.3V |
| GND  | GND |
| SCK  | PA5 |
| MISO | PA6 |
| MOSI | PA7 |
| NSS  | PA4 |
| DIO0 | PB0 |
| RESET | PB1 |

## 2. Joystick to Transmitter Blue Pill

| Joystick | Blue Pill |
|---------|----------|
| VRx     | PA0 |
| VRy     | PA1 |
| VCC     | 3.3V |
| GND     | GND |

## 3. Receiver Blue Pill to Flight Controller

SBUS output pin from receiver Blue Pill:
- PA9 = USART1 TX

### Inverter using BC547

Looking at BC547 flat side facing you:


C  B  E

Connection

Blue Pill PA9 ---- 1k ---- Base (B) of BC547
Emitter (E) ------ GND
Collector (C) ---- Flight Controller RCIN
Collector (C) ---- 10k ---- 3.3V
Blue Pill GND ---- Flight Controller GND

Notes

Do not connect PA8 for SBUS output; use PA9

Use 3.3V pull-up on collector side

Common ground is mandatory