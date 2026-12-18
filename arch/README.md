# Architecture layer

- `arm_cortex_m/` — Cortex-M port interface reference (PendSV/SysTick-based context switch lives in each Cortex-M port's `port.c`).
- `avr/` — AVR reference (Timer0 tick + naked ISR context switch), sourced from ATmega328P port.

Authoritative, buildable implementations live in `ports/*/firmware/port.c` and `ports/*/firmware/port.h`.
