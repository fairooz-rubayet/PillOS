#include "pillos.h"
#include "boards.h"

/*
 * PillOS blink example
 * - blinks the on-board LED as a periodic task
 * - prints a heartbeat on the console (where supported)
 *
 * Build with PlatformIO: see platformio.ini for supported boards.
 */

static void task_blink(void *arg) {
    (void)arg;
    hal_led_toggle();
}

static void task_heartbeat(void *arg) {
    (void)arg;
    hal_console_write("[" PILLOS_NAME "] tick on " PILLOS_MCU_NAME "\r\n");
}

static void pillos_app_start(void) {
    pillos_init();
    pillos_task_create("blink", task_blink, NULL, 500);         /* toggle every 500ms */
    pillos_task_create("heartbeat", task_heartbeat, NULL, 1000); /* once per second */
}

#if defined(ARDUINO)
/* Arduino framework entry points (ESP32/AVR/RP2040/STM32 Arduino cores etc.) */
void setup(void) {
    pillos_app_start();
}

void loop(void) {
    /* Drive the scheduler; pillos_run() never returns. */
    pillos_run();
}
#else
int main(void) {
    pillos_app_start();
    pillos_run(); /* never returns */
    return 0;
}
#endif
