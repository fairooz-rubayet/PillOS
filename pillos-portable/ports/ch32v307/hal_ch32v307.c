#include "pillos_hal.h"

/* Port: CH32V307VCT6 (RISC-V QingKe V4F, 144 MHz) - WCH CH32V307 eval board */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN PA15 /* common on CH32V307VCT6 eval board; adjust per board */
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, on ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { __WFI(); }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
static volatile uint32_t ms_ticks;
void SysTick_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void SysTick_Handler(void) { ms_ticks++; /* clear SysTick SR */ }
void hal_init(void) { /* SystemCoreClockUpdate(); SysTick 1ms */ }
uint32_t hal_millis(void) { return ms_ticks; }
void hal_delay_ms(uint32_t ms) { uint32_t s = ms_ticks; while ((ms_ticks - s) < ms) {} }
void hal_led_init(void) { /* GPIOA clock, PA15 output */ }
void hal_led_write(uint8_t on) { (void)on; }
void hal_led_toggle(void) { }
void hal_idle(void) { __asm volatile("wfi"); }
void hal_irq_disable(void) { __asm volatile("csrci mstatus, 8"); }
void hal_irq_enable(void) { __asm volatile("csrsi mstatus, 8"); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif
