#ifndef PILLOS_HAL_H
#define PILLOS_HAL_H

#include <stdint.h>
#include <stddef.h>

/*
 * Hardware Abstraction Layer that every MCU port must implement.
 * Keep this tiny so new microcontrollers are easy to add.
 */

/* Called once before scheduler starts. Set up clocks, systick, and GPIO. */
void hal_init(void);

/* Millisecond tick source. Must be monotonic. */
uint32_t hal_millis(void);

/* Busy/blocking delay (ms). Used only during early init; scheduler uses ticks. */
void hal_delay_ms(uint32_t ms);

/* Configure the on-board LED pin as output. */
void hal_led_init(void);

/* Set LED state: 1 = on, 0 = off. */
void hal_led_write(uint8_t on);

/* Toggle LED. */
void hal_led_toggle(void);

/* Optional: enter low-power idle until next interrupt/tick. */
void hal_idle(void);

/* Optional: disable/restore interrupts for critical sections. */
void hal_irq_disable(void);
void hal_irq_enable(void);

/* Optional: console output for debug (printf-style backends may use it). */
void hal_console_putc(char c);
void hal_console_write(const char *s);

#endif /* PILLOS_HAL_H */
