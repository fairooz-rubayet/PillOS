#ifndef PILLOS_CONFIG_H
#define PILLOS_CONFIG_H

/* PillOS configuration - override per board/build flags */

#ifndef PILLOS_MAX_TASKS
#define PILLOS_MAX_TASKS 8
#endif

#ifndef PILLOS_TICK_HZ
#define PILLOS_TICK_HZ 1000u /* 1 ms tick */
#endif

#ifndef PILLOS_STACK_SENTINEL
#define PILLOS_STACK_SENTINEL 0 /* set 1 to enable simple stack canaries (platform-specific) */
#endif

#ifndef PILLOS_NAME
#define PILLOS_NAME "PillOS"
#endif

#ifndef PILLOS_VERSION
#define PILLOS_VERSION "0.1.0"
#endif

#endif /* PILLOS_CONFIG_H */
