/*
 * PillOS - minimal STM32F103 register map
 *
 * Just enough of the Cortex-M3 core and STM32F1 peripherals for PillOS.
 * This keeps the project free of any CMSIS / STM32Cube dependency, so a
 * plain arm-none-eabi-gcc is all you need to build it.
 */
#ifndef PILLOS_STM32F103_REGS_H
#define PILLOS_STM32F103_REGS_H

#include <stdint.h>

/* --- Core peripheral addresses ------------------------------------------ */
#define SCB_BASE    0xE000ED00u
#define NVIC_BASE   0xE000E100u
#define SYSTICK_BASE 0xE000E010u

#define RCC_BASE    0x40021000u
#define FLASHREG_BASE 0x40022000u
#define GPIOA_BASE  0x40010800u
#define GPIOB_BASE  0x40010C00u
#define GPIOC_BASE  0x40011000u
#define USART1_BASE 0x40013800u

/* --- Cortex-M3 SCB ------------------------------------------------------ */
typedef struct {
    volatile uint32_t CPUID;
    volatile uint32_t ICSR;
    volatile uint32_t VTOR;
    volatile uint32_t AIRCR;
    volatile uint32_t SCR;
    volatile uint32_t CCR;
    volatile uint32_t SHPR1;   /* 0x18: MemManage/BusFault/UsageFault prio */
    volatile uint32_t SHPR2;   /* 0x1C: byte3=SVCall prio (byte2 reserved) */
    volatile uint32_t SHPR3;   /* 0x20: byte2=PendSV, byte3=SysTick prio */
} SCB_Type;
#define SCB ((SCB_Type *)SCB_BASE)

#define SCB_ICSR_PENDSVSET      (1u << 28)
#define SCB_AIRCR_VECTKEY       (0x05FAu << 16)
#define SCB_AIRCR_SYSRESETREQ   (1u << 2)

/* --- SysTick ------------------------------------------------------------ */
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;
#define SYSTICK ((SysTick_Type *)SYSTICK_BASE)

#define SYSTICK_CTRL_ENABLE     (1u << 0)
#define SYSTICK_CTRL_TICKINT    (1u << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1u << 2)
#define SYSTICK_CTRL_COUNTFLAG  (1u << 16)

/* --- NVIC (only the parts we touch) ------------------------------------- */
#define NVIC_ISER(irq)      (*(volatile uint32_t *)(NVIC_BASE + 0x00u + ((uint32_t)(irq) / 32u) * 4u))
#define NVIC_IPR(irq)       (*(volatile uint8_t  *)(NVIC_BASE + 0x300u + (uint32_t)(irq)))

/* --- RCC ---------------------------------------------------------------- */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_Type;
#define RCC ((RCC_Type *)RCC_BASE)

#define RCC_CR_HSEON    (1u << 16)
#define RCC_CR_HSERDY   (1u << 17)
#define RCC_CR_PLLON    (1u << 24)
#define RCC_CR_PLLRDY   (1u << 25)

#define RCC_CFGR_SW_MASK    (3u << 0)
#define RCC_CFGR_SW_PLL     (2u << 0)
#define RCC_CFGR_PLLSRC     (1u << 16)          /* 1 = HSE selected as PLL source */
#define RCC_CFGR_PLLMUL_MASK (0xFu << 18)
#define RCC_CFGR_PLLMUL_9X  (7u << 18)          /* field value 7 => x9 multiplier  */
#define RCC_CFGR_PPRE1_DIV2 (4u << 10)          /* APB1 max is 36 MHz on F103    */

#define RCC_APB2ENR_IOPAEN  (1u << 2)
#define RCC_APB2ENR_IOPBEN  (1u << 3)
#define RCC_APB2ENR_IOPCEN  (1u << 4)
#define RCC_APB2ENR_USART1EN (1u << 14)

/* --- FLASH access control ----------------------------------------------- */
#define FLASHREG_ACR (*(volatile uint32_t *)FLASHREG_BASE)
#define FLASH_ACR_PRFTBE    (1u << 4)
#define FLASH_ACR_LATENCY_2 (2u << 0)           /* 2 wait states required at 72 MHz */

/* --- GPIO --------------------------------------------------------------- */
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_Type;
#define GPIOA ((GPIO_Type *)GPIOA_BASE)
#define GPIOB ((GPIO_Type *)GPIOB_BASE)
#define GPIOC ((GPIO_Type *)GPIOC_BASE)

/* Pin mode/config nibble helpers.
 * MODE: 00=input, 01=10MHz, 10=2MHz, 11=50MHz output.
 * CNF (output): 00=push-pull, 01=open-drain.   CNF (input): 10=pull-up/down. */
#define GPIO_CNF_PP_2MHZ    0x2u
#define GPIO_CNF_OD_2MHZ    0x6u
#define GPIO_CNF_PU_INPUT   0x8u

static inline void gpio_config_pin(GPIO_Type *port, uint32_t pin, uint32_t nibble)
{
    if (pin < 8u) {
        uint32_t shift = pin * 4u;
        port->CRL = (port->CRL & ~(0xFu << shift)) | (nibble << shift);
    } else {
        uint32_t shift = (pin - 8u) * 4u;
        port->CRH = (port->CRH & ~(0xFu << shift)) | (nibble << shift);
    }
}

static inline void gpio_write_pin(GPIO_Type *port, uint32_t pin, int high)
{
    if (high) {
        port->BSRR = (1u << pin);
    } else {
        port->BSRR = (1u << (pin + 16u));
    }
}

/* --- USART -------------------------------------------------------------- */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_Type;
#define USART1 ((USART_Type *)USART1_BASE)

#define USART_SR_TXE   (1u << 7)
#define USART_SR_RXNE  (1u << 5)
#define USART_CR1_RE   (1u << 2)
#define USART_CR1_TE   (1u << 3)
#define USART_CR1_RXNEIE (1u << 5)
#define USART_CR1_UE   (1u << 13)

#define IRQ_USART1 37

#endif /* PILLOS_STM32F103_REGS_H */
