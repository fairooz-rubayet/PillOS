#include "pillos_hal.h"

/* Port: ESP32-C3 (RISC-V, 160 MHz) - e.g. ESP32-C3-DevKitM, SuperMini */
#ifndef PILL_LED_PIN
#define PILL_LED_PIN 8 /* common on C3 SuperMini (active low on some boards) */
#endif
#ifndef PILL_LED_ACTIVE_LOW
#define PILL_LED_ACTIVE_LOW 0
#endif

#if defined(ARDUINO)
#include <Arduino.h>
void hal_init(void) { Serial.begin(115200); }
uint32_t hal_millis(void) { return (uint32_t)millis(); }
void hal_delay_ms(uint32_t ms) { delay(ms); }
void hal_led_init(void) { pinMode(PILL_LED_PIN, OUTPUT); hal_led_write(0); }
void hal_led_write(uint8_t on) { digitalWrite(PILL_LED_PIN, (on ^ PILL_LED_ACTIVE_LOW) ? HIGH : LOW); }
void hal_led_toggle(void) { digitalWrite(PILL_LED_PIN, !digitalRead(PILL_LED_PIN)); }
void hal_idle(void) { delay(1); /* yield to RTOS/WiFi tasks on ESP */ }
void hal_irq_disable(void) { noInterrupts(); }
void hal_irq_enable(void) { interrupts(); }
void hal_console_putc(char c) { Serial.write((uint8_t)c); }
void hal_console_write(const char *s) { Serial.print(s); }
#else
/* ESP-IDF bare-metal: use esp_timer_get_time() / vTaskDelay in IDF context. */
void hal_init(void) { /* bare-metal: init clocks + systick */ }
uint32_t hal_millis(void) { return 0; /* esp_timer_get_time()/1000 */ }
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


