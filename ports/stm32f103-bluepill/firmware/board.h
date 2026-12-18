/*
 * PillOS board support - STM32 Blue Pill (STM32F103C8T6)
 *   - HSE crystal (8 MHz) -> PLL -> 72 MHz core clock
 *   - PC13 onboard LED (active low)
 *   - newlib syscall stubs (_sbrk, _write is in uart.c, prototypes...)
 */
#ifndef PILLOS_BOARD_H
#define PILLOS_BOARD_H

#include <stdint.h>

/* Core clock in Hz after board_init(): 72000000, or 8000000 if the
 * external crystal is missing and we fall back to HSI. */
extern uint32_t SystemCoreClock;

/* Configure clocks (72 MHz), flash wait states, and the PC13 LED pin.
 * Safe to call once at boot before anything else. */
void board_init(void);

/* PC13 LED helpers. The Blue Pill LED is wired active-low. */
void board_led_on(void);
void board_led_off(void);
void board_led_toggle(void);
void board_led_write(int on);

/* Reboot the chip via SCB AIRCR SYSRESETREQ. */
void board_reset(void);

#endif /* PILLOS_BOARD_H */
