/*
 * PillOS bit-banged I2C - see i2c_bitbang.h
 * Open-drain pins: drive low to pull down, "release" (high in the ODR
 * sense) to let the pull-ups bring the line up. Classic technique.
 */
#include "i2c_bitbang.h"
#include "stm32f103_regs.h"

/* Change your wiring here if your OLED is not on PB6/PB7. */
#define I2C_PORT  GPIOB
#define SCL_PIN   6u
#define SDA_PIN   7u

static void scl_low(void)  { I2C_PORT->BRR  = (1u << SCL_PIN); }
static void scl_high(void) { I2C_PORT->BSRR = (1u << SCL_PIN); }
static void sda_low(void)  { I2C_PORT->BRR  = (1u << SDA_PIN); }
static void sda_high(void) { I2C_PORT->BSRR = (1u << SDA_PIN); }

static void i2c_delay(void)
{
    /* ~1-2 us at 72 MHz. Crude loop is fine for a display bus;
     * it only ever gates SCL edges, data stays stable. */
    volatile uint32_t n = 36u;
    while (n > 0u) {
        n--;
    }
}

void i2c_init(void)
{
    /* Open-drain, 2 MHz output mode for both pins. */
    gpio_config_pin(I2C_PORT, SCL_PIN, GPIO_CNF_OD_2MHZ);
    gpio_config_pin(I2C_PORT, SDA_PIN, GPIO_CNF_OD_2MHZ);
    scl_high();
    sda_high();
    i2c_delay();
}

void i2c_start(void)
{
    sda_high();
    scl_high();
    i2c_delay();
    sda_low();
    i2c_delay();
    scl_low();
}

void i2c_stop(void)
{
    sda_low();
    scl_high();
    i2c_delay();
    sda_high();
    i2c_delay();
}

/* Clock out one byte MSB-first, then read the ACK bit.
 * Returns 1 if ACKed (SDA low), 0 if NACKed. */
int i2c_write_byte(uint8_t byte)
{
    for (int i = 7; i >= 0; i--) {
        if ((byte & (uint8_t)(1u << (uint32_t)i)) != 0u) {
            sda_high();
        } else {
            sda_low();
        }
        i2c_delay();
        scl_high();
        i2c_delay();
        scl_low();
    }
    /* ACK slot: release SDA, look at what the slave drives. */
    sda_high();
    i2c_delay();
    scl_high();
    i2c_delay();
    int ack = ((I2C_PORT->IDR & (1u << SDA_PIN)) == 0u) ? 1 : 0;
    scl_low();
    return ack;
}

int i2c_write(const uint8_t *data, uint32_t len)
{
    i2c_start();
    int ok = 1;
    for (uint32_t i = 0; i < len; i++) {
        if (!i2c_write_byte(data[i])) {
            ok = 0;
            break;
        }
    }
    i2c_stop();
    return ok;
}
