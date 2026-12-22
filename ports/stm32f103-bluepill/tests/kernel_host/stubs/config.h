/*
 * Host-test config: mirrors firmware/config.h kernel values at a smaller
 * scale so pool-exhaustion paths are reachable in a few allocations.
 * Real firmware values: CONFIG_MAX_TASKS 8, CONFIG_STACK_POOL_WORDS 3072,
 * CONFIG_IDLE_STACK_WORDS 96. Test code must read limits from here, not
 * hard-code firmware sizes.
 */
#ifndef PILLOS_CONFIG_H
#define PILLOS_CONFIG_H

#define CONFIG_TICK_HZ          1000
#define CONFIG_TIME_SLICE_MS    10
#define CONFIG_MAX_TASKS        4
#define CONFIG_STACK_POOL_WORDS 512
#define CONFIG_IDLE_STACK_WORDS 64

#endif /* PILLOS_CONFIG_H */
