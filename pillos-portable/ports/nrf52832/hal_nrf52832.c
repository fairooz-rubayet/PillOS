#include "pillos_hal.h"

/* Port: nRF52832 (Cortex-M4F, 64 MHz) - nRF52 DK / Adafruit Feather nRF52 / micro:bit-ish BLE */

#if defined(ARDUINO)
#include <Arduino.h>
#ifndef PILL_LED_PIN
  #ifdef LED_BUILTIN
    #define PILL_LED_PIN LED_BUILTIN
  #else
    #define PILL_LED_PIN 17 /* common on nRF52 DK */
  #endif
#endif
void hal_init(void) { /* bare-metal: init clocks + systick */ }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, on ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { delay(1); }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
static volatile uint32_t ms_ticks;
void SysTick_Handler(void) { ms_ticks++; }
void hal_init(void) { /* HFCLK 64MHz, SysTick 1ms */ }
uint32_t hal_millis(void) { return ms_ticks; }
void hal_delay_ms(uint32_t ms) { uint32_t s = ms_ticks; while ((ms_ticks - s) < ms) { __asm volatile("wfi"); } }
void hal_led_init(void) { }
void hal_led_write(uint8_t on) { (void)on; }
void hal_led_toggle(void) { }
void hal_idle(void) { __asm volatile("wfi"); }
void hal_irq_disable(void) { __asm volatile("cpsid i"); }
void hal_irq_enable(void) { __asm volatile("cpsie i"); }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif

