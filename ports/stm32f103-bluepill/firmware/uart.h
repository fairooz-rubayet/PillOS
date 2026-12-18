/*
 * PillOS USART1 driver (PA9 = TX, PA10 = RX)
 *
 *   - TX: polling putc (simple, plenty fast for a 115200 console)
 *   - RX: interrupt + ring buffer, drained by uart_getc_nowait()
 *   - printf() retarget: _write() sends to UART, expanding \n -> \r\n
 *     so normal C strings look right on a serial terminal.
 */
#ifndef PILLOS_UART_H
#define PILLOS_UART_H

#include <stdint.h>

void uart_init(uint32_t baud);

/* Raw transmit (no \n expansion). Blocks until the data register is free. */
void uart_putc(char c);
void uart_puts(const char *s);

/* Non-blocking receive: returns byte 0..255, or -1 if nothing arrived. */
int uart_getc_nowait(void);

/* Blocking receive (polls). Mostly for early boot / fault paths. */
int uart_getc_blocking(void);

/* Bytes currently sitting in the RX ring buffer. */
uint32_t uart_rx_pending(void);

#endif /* PILLOS_UART_H */
