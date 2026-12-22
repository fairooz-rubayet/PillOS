/*
 * PillOS kernel scheduler-policy host tests (stm32f103-bluepill port).
 *
 * firmware/kernel.c is compiled on the host against stub port/config/reg
 * headers (stubs/) with -DPILLOS_HOST_TEST, which replaces the Cortex-M
 * `wfi` asm with a no-op. This exercises the portable policy only:
 * task creation bounds, stack-pool accounting, round-robin picks,
 * time-slice expiry, and delay/wake tick arithmetic. It does NOT test
 * the PendSV context switch, SysTick programming, or any hardware.
 *
 * Build & run:  python3 tests/kernel_host/run_host_kernel_test.py
 * (or `make test` in this port directory)
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "kernel.h"
#include "port.h"
#include "config.h"
#include "stm32f103_regs.h"

/* ---- stub definitions ------------------------------------------------- */
SCB_Type host_scb;
uint32_t SystemCoreClock = 72000000u;

static int pend_count;
static uint32_t systick_hz;
static uint32_t systick_core_hz;

uint32_t port_irq_lock(void) { return 0; }
void port_irq_unlock(uint32_t primask) { (void)primask; }
void port_pend_switch(void) { pend_count++; }
void port_systick_init(uint32_t tick_hz, uint32_t core_hz)
{
    systick_hz = tick_hz;
    systick_core_hz = core_hz;
}

/* ---- tiny test harness ------------------------------------------------ */
static int checks;
static int failures;

#define CHECK(cond, msg) do {                                          \
    checks++;                                                          \
    if (!(cond)) {                                                     \
        failures++;                                                    \
        printf("FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg));       \
    }                                                                  \
} while (0)

static void dummy_fn(void *arg) { (void)arg; }

/* Index of the TCB pick_next would return, via the public current index. */
static int pick_index(void)
{
    (void)kernel_pick_next();
    return kernel_current_task_index();
}

/* Call pick_next up to CONFIG_MAX_TASKS times; report if `want` appears. */
static int picks_include(int want)
{
    for (int i = 0; i < CONFIG_MAX_TASKS; i++) {
        if (pick_index() == want) {
            return 1;
        }
    }
    return 0;
}

static void test_create_bounds(void)
{
    kernel_init();
    CHECK(kernel_task_count() == 1, "idle task created by kernel_init");

    CHECK(kernel_create_task("nullfn", NULL, NULL, 64) == -1,
          "NULL entry point rejected");
    CHECK(kernel_create_task("tiny", dummy_fn, NULL, 31) == -1,
          "stack below 32-word minimum rejected");
    /* Regression: 0xFFFFFFFF used to wrap the +1 rounding to 0 words and
     * build an initial stack below the pool base. */
    CHECK(kernel_create_task("huge", dummy_fn, NULL, 0xFFFFFFFFu) == -1,
          "0xFFFFFFFF-word stack rejected (rounding wrap)");
    CHECK(kernel_create_task("toobig", dummy_fn, NULL,
                             CONFIG_STACK_POOL_WORDS + 1u) == -1,
          "stack larger than whole pool rejected");
    CHECK(kernel_task_count() == 1, "rejected creates do not consume slots");

    CHECK(kernel_create_task("ok", dummy_fn, NULL, 64) == 0,
          "valid create succeeds");
    CHECK(kernel_task_count() == 2, "task count increments");
}

static void test_pool_exhaustion(void)
{
    kernel_init(); /* idle consumes CONFIG_IDLE_STACK_WORDS */
    uint32_t rest = CONFIG_STACK_POOL_WORDS - CONFIG_IDLE_STACK_WORDS;
    CHECK(kernel_create_task("fill", dummy_fn, NULL, rest) == 0,
          "create consuming the remaining pool succeeds");
    CHECK(kernel_stack_pool_used_bytes() == CONFIG_STACK_POOL_WORDS * 4u,
          "pool accounting reports full pool");
    CHECK(kernel_create_task("overflow", dummy_fn, NULL, 32) == -1,
          "create beyond pool size rejected");
}

static void test_table_exhaustion(void)
{
    kernel_init();
    for (int i = 1; i < CONFIG_MAX_TASKS; i++) {
        CHECK(kernel_create_task("t", dummy_fn, NULL, 32) == 0,
              "create within table bounds succeeds");
    }
    CHECK(kernel_create_task("extra", dummy_fn, NULL, 32) == -1,
          "create beyond CONFIG_MAX_TASKS rejected");
}

static void test_task_info(void)
{
    kernel_init();
    CHECK(kernel_create_task("info", dummy_fn, NULL, 64) == 0, "create ok");

    task_info_t info;
    memset(&info, 0, sizeof(info));
    CHECK(kernel_get_task_info(1, &info) == 0, "get_task_info slot 1 ok");
    CHECK(info.stack_words == 64, "stack_words reported");
    /* Fresh stack: 8 callee-saved + 8 hardware-frame words used. */
    CHECK(info.stack_used_words == 16, "initial frame uses 16 words");
    CHECK(kernel_get_task_info(-1, &info) == -1, "negative index rejected");
    CHECK(kernel_get_task_info(CONFIG_MAX_TASKS, &info) == -1,
          "index == MAX_TASKS rejected");
    CHECK(kernel_get_task_info(1, NULL) == -1, "NULL out rejected");
    CHECK(kernel_get_task_info(3, &info) == -1, "unused slot rejected");
}

static void test_round_robin(void)
{
    kernel_init();
    CHECK(kernel_create_task("A", dummy_fn, NULL, 64) == 0, "create A");
    CHECK(kernel_create_task("B", dummy_fn, NULL, 64) == 0, "create B");

    CHECK(pick_index() == 1, "first pick is A (slot 1)");
    CHECK(pick_index() == 2, "second pick is B (slot 2)");
    CHECK(pick_index() == 0, "third pick wraps to idle (slot 0)");
    CHECK(pick_index() == 1, "rotation continues to A");
}

static void test_timeslice_expiry(void)
{
    kernel_init();
    CHECK(kernel_create_task("A", dummy_fn, NULL, 64) == 0, "create A");
    CHECK(pick_index() == 1, "A running");

    int before = pend_count;
    for (int i = 0; i < CONFIG_TIME_SLICE_MS - 1; i++) {
        kernel_on_tick();
    }
    CHECK(pend_count == before, "no switch before quantum expires");
    kernel_on_tick(); /* reaches zero */
    CHECK(pend_count > before, "switch pended at quantum expiry");
    CHECK(kernel_tick_ms() == (uint32_t)CONFIG_TIME_SLICE_MS,
          "tick counter advanced by on_tick calls");
}

static void test_delay_and_wake(void)
{
    kernel_init();
    CHECK(kernel_create_task("A", dummy_fn, NULL, 64) == 0, "create A");
    CHECK(pick_index() == 1, "A running");

    kernel_delay_ms(5);
    for (int i = 0; i < 4; i++) {
        kernel_on_tick();
    }
    CHECK(!picks_include(1), "A not picked before wake tick");
    kernel_on_tick(); /* 5th tick == wake time */
    CHECK(picks_include(1), "A picked after wake tick");
}

static void test_huge_delay_clamped(void)
{
    /* Regression: delays > 2^31-1 ms used to wrap wake_tick behind the
     * current tick, so the signed compare in kernel_on_tick woke the
     * task on the very next tick (the exit trampoline's 0xFFFFFFFF
     * park hit exactly this). Delays now clamp to 2^31-1 ms. */
    kernel_init();
    CHECK(kernel_create_task("A", dummy_fn, NULL, 64) == 0, "create A");
    CHECK(pick_index() == 1, "A running");

    kernel_delay_ms(0xFFFFFFFFu);
    for (int i = 0; i < 3; i++) {
        kernel_on_tick();
    }
    CHECK(!picks_include(1), "huge delay does not wake immediately");
}

/* NOTE: kernel_start() (SHPR3 PendSV/SysTick priority programming,
 * SysTick setup, first-switch pend) is intentionally not called on the
 * host: with the no-op WFI it would spin forever. That path is covered
 * by cross-compilation only; see ARCHITECTURE_REVIEW for the SHPR
 * register audit. Dummy references keep the stub counters observable. */

int main(void)
{
    test_create_bounds();
    test_pool_exhaustion();
    test_table_exhaustion();
    test_task_info();
    test_round_robin();
    test_timeslice_expiry();
    test_delay_and_wake();
    test_huge_delay_clamped();
    (void)systick_hz;
    (void)systick_core_hz;

    printf("%d checks, %d failures\n", checks, failures);
    if (failures == 0) {
        printf("ALL KERNEL HOST TESTS PASSED\n");
        return 0;
    }
    printf("KERNEL HOST TESTS FAILED\n");
    return 1;
}
