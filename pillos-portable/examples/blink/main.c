#include "pillos.h"
#include "boards.h"

/* PillOS blink example (reference copy). See src/main.c for the default build target. */

static void task_blink(void *arg) { (void)arg; hal_led_toggle(); }

static void task_heartbeat(void *arg) {
    (void)arg;
    hal_console_write("[" PILLOS_NAME "] tick on " PILLOS_MCU_NAME "\r\n");
}

static void pillos_app_start(void) {
    pillos_init();
    pillos_task_create("blink", task_blink, NULL, 500);
    pillos_task_create("heartbeat", task_heartbeat, NULL, 1000);
}

#if defined(ARDUINO)
void setup(void) { pillos_app_start(); }
void loop(void) { pillos_run(); }
#else
int main(void) { pillos_app_start(); pillos_run(); return 0; }
#endif
