#include "pillos.h"

/*
 * PillOS: tiny cooperative scheduler for microcontrollers.
 *
 * Design goals:
 * - portable C (no dynamic allocation)
 * - one small HAL header to implement per MCU
 * - deterministic, easy to audit on "pill" boards and beyond
 */

static pillos_os_t g_os;

static void pillos_idle_task(void *arg) {
    (void)arg;
    hal_idle();
}

void pillos_init(void) {
    for (int i = 0; i < PILLOS_MAX_TASKS; i++) {
        g_os.tasks[i].name = NULL;
        g_os.tasks[i].fn = NULL;
        g_os.tasks[i].arg = NULL;
        g_os.tasks[i].period_ms = 0;
        g_os.tasks[i].last_run_ms = 0;
        g_os.tasks[i].wake_ms = 0;
        g_os.tasks[i].state = PILLOS_TASK_UNUSED;
    }
    g_os.task_count = 0;
    g_os.ticks = 0;
    g_os.running = 0;

    hal_init();
    hal_led_init();

    /* built-in idle task (lowest priority by being last-created convention) */
    pillos_task_create("idle", pillos_idle_task, NULL, 0);
}

int pillos_task_create(const char *name, pillos_task_fn fn, void *arg, uint32_t period_ms) {
    if (!fn) return -1;
    for (int i = 0; i < PILLOS_MAX_TASKS; i++) {
        if (g_os.tasks[i].state == PILLOS_TASK_UNUSED) {
            g_os.tasks[i].name = name;
            g_os.tasks[i].fn = fn;
            g_os.tasks[i].arg = arg;
            g_os.tasks[i].period_ms = period_ms;
            g_os.tasks[i].last_run_ms = 0;
            g_os.tasks[i].wake_ms = 0;
            g_os.tasks[i].state = PILLOS_TASK_READY;
            if (i >= g_os.task_count) g_os.task_count = (uint8_t)(i + 1);
            return i;
        }
    }
    return -1;
}

void pillos_task_suspend(int id) {
    if (id < 0 || id >= PILLOS_MAX_TASKS) return;
    if (g_os.tasks[id].state != PILLOS_TASK_UNUSED) {
        g_os.tasks[id].state = PILLOS_TASK_SUSPENDED;
    }
}

void pillos_task_resume(int id) {
    if (id < 0 || id >= PILLOS_MAX_TASKS) return;
    if (g_os.tasks[id].state == PILLOS_TASK_SUSPENDED) {
        g_os.tasks[id].state = PILLOS_TASK_READY;
    }
}

void pillos_sleep_ms(uint32_t ms) {
    /* Cooperative sleep: mark no-op here; tasks should use period_ms or wake_ms.
     * For a simple cooperative model, we provide a helper for main-loop style use. */
    uint32_t start = hal_millis();
    while ((uint32_t)(hal_millis() - start) < ms) {
        hal_idle();
    }
}

pillos_os_t *pillos_get(void) {
    return &g_os;
}

void pillos_run(void) {
    g_os.running = 1;
    while (g_os.running) {
        uint32_t now = hal_millis();
        for (int i = 0; i < g_os.task_count; i++) {
            pillos_task_t *t = &g_os.tasks[i];
            if (t->state == PILLOS_TASK_SLEEPING) {
                if ((int32_t)(now - t->wake_ms) >= 0) {
                    t->state = PILLOS_TASK_READY;
                }
            }
            if (t->state != PILLOS_TASK_READY) continue;

            if (t->period_ms == 0) {
                t->fn(t->arg);
                t->last_run_ms = now;
            } else {
                if ((uint32_t)(now - t->last_run_ms) >= t->period_ms) {
                    t->last_run_ms = now;
                    t->fn(t->arg);
                }
            }
        }
    }
}
