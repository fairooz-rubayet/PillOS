#include "pillos_hal.h"

/* Port: ATmega32U4 (AVR, 16 MHz) - Arduino Leonardo / Pro Micro */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN 13 /* Leonardo LED (PC7); Pro Micro uses TX/RX LEDs differently */
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, on ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
#include <avr/io.h>
#include <avr/interrupt.h>
static volatile uint32_t ms_ticks;
ISR(TIMER0_COMPA_vect) { ms_ticks++; }
void hal_init(void) { /* Timer0 1ms tick, sei() */ }
uint32_t hal_millis(void) { uint32_t m; cli(); m = ms_ticks; sei(); return m; }
void hal_delay_ms(uint32_t ms) { uint32_t s = hal_millis(); while ((hal_millis() - s) < ms) {} }
void hal_led_init(void) { DDRC |= (1 << DDC7); }
void hal_led_write(uint8_t on) { if (on) PORTC |= (1 << PC7); else PORTC &= ~(1 << PC7); }
void hal_led_toggle(void) { PINC |= (1 << PC7); }
void hal_idle(void) { __asm volatile("sleep"); }
void hal_irq_disable(void) { cli(); }
void hal_irq_enable(void) { sei(); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif
