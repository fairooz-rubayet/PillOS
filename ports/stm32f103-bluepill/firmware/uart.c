/*
 * PillOS USART1 driver - see uart.h
 * Pins: PA9 (TX, alternate-function push-pull), PA10 (RX, pull-up input).
 */
#include "uart.h"
#include "board.h"
#include "config.h"
#include "ringbuf.h"
#include "stm32f103_regs.h"

static ringbuf_t rx_ring;
static uint8_t rx_storage[CONFIG_UART_RX_BUF_SIZE];

static void nvic_enable_irq(uint32_t irq, uint32_t prio)
{
    NVIC_IPR(irq) = (uint8_t)(prio << 4);
    NVIC_ISER(irq) |= (1u << (irq % 32u));
}

void uart_init(uint32_t baud)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;

    /* PA9: AF push-pull 50 MHz (0xB). PA10: pull-up input (0x8). */
    gpio_config_pin(GPIOA, 9, 0xBu);
    gpio_config_pin(GPIOA, 10, GPIO_CNF_PU_INPUT);

    ringbuf_init(&rx_ring, rx_storage, CONFIG_UART_RX_BUF_SIZE);

    /* BRR from APB2 clock (= SystemCoreClock here, PPRE2 = /1). */
    uint32_t pclk2 = SystemCoreClock;
    USART1->BRR = (pclk2 + baud / 2u) / baud;

    USART1->CR2 = 0;
    USART1->CR3 = 0;
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

    nvic_enable_irq(IRQ_USART1, 5);
}

/* Interrupt handler name must match the vector table (startup.c). */
void USART1_IRQHandler(void)
{
    if ((USART1->SR & USART_SR_RXNE) != 0u) {
        uint8_t byte = (uint8_t)(USART1->DR & 0xFFu);
        (void)ringbuf_push(&rx_ring, byte); /* drop on overrun, by design */
    }
}

void uart_putc(char c)
{
    while ((USART1->SR & USART_SR_TXE) == 0u) {
        /* spin until TX data register empty */
    }
    USART1->DR = (uint32_t)(uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s++);
    }
}

int uart_getc_nowait(void)
{
    return ringbuf_pop(&rx_ring);
}

int uart_getc_blocking(void)
{
    int c;
    while ((c = uart_getc_nowait()) < 0) {
        /* spin */
    }
    return c;
}

uint32_t uart_rx_pending(void)
{
    return ringbuf_count(&rx_ring);
}

/* newlib write(): UART console. Expands \n to \r\n for terminals. */
int _write(int fd, const char *buf, int len)
{
    (void)fd;
    for (int i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            uart_putc('\r');
        }
        uart_putc(buf[i]);
    }
    return len;
}
