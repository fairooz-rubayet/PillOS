#include "pillos_hal.h"

/* Port: ATtiny85 (AVR, 8/16 MHz) - Digispark / bare ATtiny85 */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN 1 /* Digispark model A onboard LED (PB1) */
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { /* no USB serial on plain Digispark */ }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, on ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#else
#include <avr/io.h>
#include <avr/interrupt.h>
static volatile uint32_t ms_ticks;
ISR(TIM0_COMPA_vect) { ms_ticks++; }
void hal_init(void) { /* PLL/Timer0 1ms tick */ }
uint32_t hal_millis(void) { uint32_t m; cli(); m = ms_ticks; sei(); return m; }
void hal_delay_ms(uint32_t ms) { uint32_t s = hal_millis(); while ((hal_millis() - s) < ms) {} }
void hal_led_init(void) { DDRB |= (1 << DDB1); }
void hal_led_write(uint8_t on) { if (on) PORTB |= (1 << PB1); else PORTB &= ~(1 << PB1); }
void hal_led_toggle(void) { PINB |= (1 << PB1); }
void hal_idle(void) { __asm volatile("sleep"); }
void hal_irq_disable(void) { cli(); }
void hal_irq_enable(void) { sei(); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif
