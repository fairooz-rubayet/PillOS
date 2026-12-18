#include "pillos_hal.h"

/* Port: ESP8266 (Xtensa L106, 80/160 MHz) - NodeMCU / Wemos D1 mini */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN 2 /* onboard LED on most ESP8266 boards (active low) */
#endif
#ifndef PILL_LED_ACTIVE_LOW
#define PILL_LED_ACTIVE_LOW 1
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
uint32_t hal_millis(void) { return millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); hal_led_write(0); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, (on ^ PILL_LED_ACTIVE_LOW) ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { delay(1); yield(); }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
void hal_init(void) { }
uint32_t hal_millis(void) { return 0; }
void hal_delay_ms(uint32_t ms) { (void)ms; }
void hal_led_init(void) { }
void hal_led_write(uint8_t on) { (void)on; }
void hal_led_toggle(void) { }
void hal_idle(void) { }
void hal_irq_disable(void) { }
void hal_irq_enable(void) { }
void hal_console_putc(char c) { (void)c; }
void hal_console_write(const char *s) { (void)s; }
#endif
