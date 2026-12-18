#ifndef PILLOS_H
#define PILLOS_H

#include <stdint.h>
#include <stddef.h>
#include "pillos_config.h"
#include "pillos_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*pillos_task_fn)(void *arg);

typedef enum {
    PILLOS_TASK_UNUSED = 0,
    PILLOS_TASK_READY,
    PILLOS_TASK_SLEEPING,
    PILLOS_TASK_SUSPENDED
} pillos_task_state_t;

typedef struct {
    const char *name;
    pillos_task_fn fn;
    void *arg;
    uint32_t period_ms;     /* 0 = cooperative (run whenever ready) */
    uint32_t last_run_ms;
    uint32_t wake_ms;
    pillos_task_state_t state;
} pillos_task_t;

typedef struct {
    pillos_task_t tasks[PILLOS_MAX_TASKS];
    uint8_t task_count;
    volatile uint32_t ticks;
    uint8_t running;
} pillos_os_t;

/* Initialize OS and HAL. */
void pillos_init(void);

/* Create a task. period_ms=0 means run every loop; otherwise periodic. Returns task id or -1. */
int pillos_task_create(const char *name, pillos_task_fn fn, void *arg, uint32_t period_ms);

/* Suspend/resume a task by id. */
void pillos_task_suspend(int id);
void pillos_task_resume(int id);

/* Sleep current-context friendly delay (cooperative). */
void pillos_sleep_ms(uint32_t ms);

/* Run the scheduler loop (never returns). */
void pillos_run(void);

/* Get OS singleton (for diagnostics). */
pillos_os_t *pillos_get(void);

/* Milliseconds since boot. */
static inline uint32_t pillos_millis(void) { return hal_millis(); }

#ifdef __cplusplus
}
#endif

#endif /* PILLOS_H */
