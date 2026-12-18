#include "pillos_hal.h"

/* Port: MSP430G2553 (16-bit MSP430, 16 MHz) - TI LaunchPad MSP-EXP430G2 */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN 2 /* RED_LED on LaunchPad (P1.0) in Energia pin mapping */
#endif

#if defined(ARDUINO) || defined(ENERGIA)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, on ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { /* __bis_SR_register(LPM0_bits + GIE); */ }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
/* Bare-metal MSP430G2553: DCO/ACLK + Timer_A 1ms tick */
static volatile uint32_t ms_ticks;
void hal_init(void) { /* WDTCTL, DCO 16MHz, TACCR0 for 1ms, __enable_interrupt() */ }
uint32_t hal_millis(void) { return ms_ticks; }
void hal_delay_ms(uint32_t ms) { uint32_t s = ms_ticks; while ((ms_ticks - s) < ms) {} }
void hal_led_init(void) { /* P1DIR |= BIT0; */ }
void hal_led_write(uint8_t on) { (void)on; /* P1OUT set/clear BIT0 */ }
void hal_led_toggle(void) { /* P1OUT ^= BIT0; */ }
void hal_idle(void) { __asm volatile("nop"); }
void hal_irq_disable(void) { __asm volatile("dint"); __asm volatile("nop"); }
void hal_irq_enable(void) { __asm volatile("eint"); __asm volatile("nop"); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif
