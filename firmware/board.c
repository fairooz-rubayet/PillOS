/*
 * PillOS board support + newlib glue
 *
 * Clock tree: HSE 8 MHz (Blue Pill crystal) x9 PLL = 72 MHz SYSCLK,
 * APB2 (USART1, GPIO) = 72 MHz, APB1 = 36 MHz (F103 APB1 limit).
 * Flash gets 2 wait states + prefetch, as required at 72 MHz.
 * If the crystal never starts we fall back to the internal 8 MHz HSI
 * so the board still boots and talks over UART (slower, still useful).
 */
#include "board.h"
#include "stm32f103_regs.h"

#include <stddef.h>
#include <sys/stat.h>
#include <errno.h>

uint32_t SystemCoreClock = 8000000u;

#define HSE_TIMEOUT_LOOPS 100000u

void board_led_write(int on)
{
    /* Blue Pill PC13 LED is active-low: on = drive pin low. */
    gpio_write_pin(GPIOC, 13, on ? 0 : 1);
}

void board_led_on(void)  { board_led_write(1); }
void board_led_off(void) { board_led_write(0); }
void board_led_toggle(void)
{
    GPIOC->ODR ^= (1u << 13);
}

void board_reset(void)
{
    SCB->AIRCR = SCB_AIRCR_VECTKEY | SCB_AIRCR_SYSRESETREQ;
    for (;;) { /* never reached in practice */ }
}

void board_init(void)
{
    /* GPIO clocks first so the LED is usable immediately. */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN;

    /* PC13: push-pull output, 2 MHz. */
    gpio_config_pin(GPIOC, 13, GPIO_CNF_PP_2MHZ);
    board_led_off();

    /* --- Try HSE crystal ------------------------------------------- */
    RCC->CR |= RCC_CR_HSEON;
    uint32_t wait = HSE_TIMEOUT_LOOPS;
    while ((RCC->CR & RCC_CR_HSERDY) == 0u && wait > 0u) {
        wait--;
    }

    if ((RCC->CR & RCC_CR_HSERDY) == 0u) {
        /* No crystal (bare chip / clone quirk): stay on HSI 8 MHz.
         * Everything downstream reads SystemCoreClock, so UART baud
         * etc. still come out right. */
        SystemCoreClock = 8000000u;
        return;
    }

    /* --- 72 MHz via PLL -------------------------------------------- */
    FLASHREG_ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    /* PLL source = HSE, multiplier x9; APB1 /2 (36 MHz), APB2 /1. */
    RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLMUL_MASK | RCC_CFGR_PPRE1_DIV2);
    RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMUL_9X | RCC_CFGR_PPRE1_DIV2;

    RCC->CR |= RCC_CR_PLLON;
    wait = HSE_TIMEOUT_LOOPS;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0u && wait > 0u) {
        wait--;
    }
    if ((RCC->CR & RCC_CR_PLLRDY) == 0u) {
        SystemCoreClock = 8000000u; /* PLL refused: HSI fallback */
        return;
    }

    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_MASK) | RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & (3u << 2)) != (2u << 2)) {
        /* wait until SWS (CFGR bits 3:2) reports PLL as system clock */
    }
    SystemCoreClock = 72000000u;
}

/* ------------------------------------------------------------------ */
/* Minimal newlib syscall stubs so printf() works over UART.          */
/* _write lives in uart.c (it converts \n to \r\n). Everything else   */
/* reports "not supported" (-1) which stdio handles gracefully.       */
/* ------------------------------------------------------------------ */

/* Linker symbols as arrays: the symbol address is the array address. */
extern char _ebss[];
extern char _estack[];

static char *heap_ptr;

void *_sbrk(int incr)
{
    if (heap_ptr == NULL) {
        heap_ptr = _ebss;
    }
    char *prev = heap_ptr;
    /* Keep at least 1 KiB of RAM free below the initial stack top.
     * Integer arithmetic avoids bogus -Warray-bounds on linker symbols. */
    uintptr_t limit = (uintptr_t)_estack - 1024u;
    if ((uintptr_t)(heap_ptr + incr) > limit) {
        return (void *)-1;
    }
    heap_ptr += incr;
    return prev;
}

int _close(int fd)               { (void)fd; return -1; }
int _fstat(int fd, struct stat *st)
{
    (void)fd;
    if (st == NULL) { errno = EINVAL; return -1; }
    st->st_mode = S_IFCHR;
    return 0;
}
int _isatty(int fd)              { (void)fd; return 1; }
int _lseek(int fd, int off, int whence)
{
    (void)fd; (void)off; (void)whence; return 0;
}
int _read(int fd, char *buf, int len)
{
    (void)fd; (void)buf; (void)len; errno = EIO; return -1;
}
int _kill(int pid, int sig)      { (void)pid; (void)sig; errno = EINVAL; return -1; }
int _getpid(void)                { return 1; }
void _exit(int status)           { (void)status; for (;;) { __asm volatile("wfi"); } }
