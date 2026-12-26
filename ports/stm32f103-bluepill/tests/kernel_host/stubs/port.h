/*
 * Host-test stub for firmware/port.h: same declarations, no CPU access.
 * Used only by tests/kernel_host (see run_host_kernel_test.py).
 */
#ifndef PILLOS_PORT_H
#define PILLOS_PORT_H

#include <stdint.h>
#include "kernel.h"

extern tcb_t *volatile g_kernel_current;
extern volatile uint32_t g_first_switch;

tcb_t *kernel_pick_next(void);
void kernel_on_tick(void);

void port_systick_init(uint32_t tick_hz, uint32_t core_hz);
void port_pend_switch(void);
uint32_t port_irq_lock(void);
void port_irq_unlock(uint32_t primask);

#endif /* PILLOS_PORT_H */
