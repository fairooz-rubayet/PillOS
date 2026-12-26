/*
 * Host-test stub for firmware/stm32f103_regs.h: only the SCB fields that
 * kernel.c touches, at their real offsets (SHPR3 at SCB+0x20).
 * The instance lives in host_main.c.
 */
#ifndef PILLOS_STM32F103_REGS_H
#define PILLOS_STM32F103_REGS_H

#include <stdint.h>

typedef struct {
    volatile uint32_t _cpuId_icSr_vtor_aircr_scr_ccr[6]; /* 0x00..0x17 */
    volatile uint32_t SHPR1;                             /* 0x18 */
    volatile uint32_t SHPR2;                             /* 0x1C */
    volatile uint32_t SHPR3;                             /* 0x20 */
} SCB_Type;

extern SCB_Type host_scb;
#define SCB (&host_scb)

#endif /* PILLOS_STM32F103_REGS_H */
