#include "pillos_hal.h"

/* Port: STM32F103C8T6 "Blue Pill" (Cortex-M3, 72 MHz) */
#define PILL_LED_PIN  PC13
#define PILL_LED_ACTIVE_LOW 1

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); /* Arduino core inits clocks/SysTick */ }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); hal_led_write(0); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, (on ^ PILL_LED_ACTIVE_LOW) ? HIGH : LOW); }
void hal_led_toggle(void) { digitalToggle(PILL_LED_PIN); }
void hal_idle(void) { __WFI(); }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
/* Bare-metal stub: fill in with CMSIS/LL startup for your toolchain. */
static volatile uint32_t ms_ticks;
void SysTick_Handler(void) { ms_ticks++; }
void hal_init(void) { /* configure RCC to 72MHz, SysTick 1ms */ }
uint32_t hal_millis(void) { return ms_ticks; }
void hal_delay_ms(uint32_t ms) { uint32_t s = ms_ticks; while ((ms_ticks - s) < ms) {} }
void hal_led_init(void) { /* enable GPIOC clock, set PC13 output */ }
void hal_led_write(uint8_t on) { (void)on; /* write BSRR/BRR */ }
void hal_led_toggle(void) { /* toggle ODR */ }
void hal_idle(void) { __asm volatile("wfi"); }
void hal_irq_disable(void) { __asm volatile("cpsid i"); }
void hal_irq_enable(void) { __asm volatile("cpsie i"); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif

