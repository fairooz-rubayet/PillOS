#include "pillos_hal.h"

/*
 * Port template: copy this folder to ports/<your-mcu>/ and fill in.
 *
 * Steps:
 * 1. Copy ports/template -> ports/<your-mcu>
 * 2. Rename this file to hal_<your-mcu>.c
 * 3. Implement the HAL functions below
 * 4. Add a [env:<your-mcu>] section in platformio.ini
 * 5. Add a row to boards/boards.h and README.md
 */

#ifndef PILL_LED_PIN
#define PILL_LED_PIN 0 /* TODO: your board LED pin */
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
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
/* Bare-metal: wire up your MCU's clock, 1ms tick, and GPIO. */
static volatile uint32_t ms_ticks;
void hal_init(void) { /* clocks + systick 1ms */ }
uint32_t hal_millis(void) { return ms_ticks; }
void hal_delay_ms(uint32_t ms) { uint32_t s = ms_ticks; while ((ms_ticks - s) < ms) {} }
void hal_led_init(void) { /* gpio output */ }
void hal_led_write(uint8_t on) { (void)on; }
void hal_led_toggle(void) { }
void hal_idle(void) { /* wfi */ }
void hal_irq_disable(void) { }
void hal_irq_enable(void) { }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif

