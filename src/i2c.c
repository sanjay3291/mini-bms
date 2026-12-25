#include "stm32f411xe.h"
#include "i2c.h"
#include "systick.h"
#include "critical.h"

/* Lesson 9. The register setup and the hardware's quirks are given and explained.
 * You write the conversation, and every wait in it needs a time limit. */

/* ---- Setup, given ---- */

void i2c_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC->APB1ENR;

    /* PB8 = SCL, PB9 = SDA: open drain, so we can only pull low or let go. */
    GPIOB->OTYPER |= GPIO_OTYPER_OT8 | GPIO_OTYPER_OT9;
    GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD8 | GPIO_PUPDR_PUPD9);
    GPIOB->PUPDR |= GPIO_PUPDR_PUPD8_0 | GPIO_PUPDR_PUPD9_0;   /* weak pull-ups, only a backup */
    GPIOB->AFR[1] &= ~(GPIO_AFRH_AFSEL8 | GPIO_AFRH_AFSEL9);
    GPIOB->AFR[1] |= (4UL << GPIO_AFRH_AFSEL8_Pos) | (4UL << GPIO_AFRH_AFSEL9_Pos);   /* AF4 */
    GPIOB->MODER &= ~(GPIO_MODER_MODER8 | GPIO_MODER_MODER9);
    GPIOB->MODER |= GPIO_MODER_MODER8_1 | GPIO_MODER_MODER9_1;

    I2C1->CR1 = I2C_CR1_SWRST;                        /* reset the peripheral: a clean start */
    I2C1->CR1 = 0U;
    I2C1->CR2 = 50U;                                  /* tell it the bus clock: 50 MHz */
    I2C1->CCR = 250U;                                 /* half an SCL period: 250 x 20 ns = 5 us */
    I2C1->TRISE = 51U;                                /* longest rise time: 1000 ns / 20 ns + 1 */
    I2C1->CR1 = I2C_CR1_PE;                           /* switch on last */
}

/* The moves of the conversation. After each one, wait for the flag named beside it
 * in I2C1->SR1. If the chip doesn't answer, AF is set there instead. */
static inline void bus_start(void)          { I2C1->CR1 |= I2C_CR1_START; }           /* wait: SB */
static inline void bus_send(uint8_t byte)   { I2C1->DR = byte; }  /* wait: ADDR after an address, BTF after data */
static inline void bus_stop(void)           { I2C1->CR1 |= I2C_CR1_STOP; }
static inline void bus_clear_no_answer(void){ I2C1->SR1 = ~I2C_SR1_AF; }
static inline bool bus_is_busy(void)        { return (I2C1->SR2 & I2C_SR2_BUSY) != 0U; }

/* After ADDR, the hardware holds SCL low until SR1 and then SR2 have been read. */
static inline void bus_release_after_address(void)
{
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}

/* Reading exactly two bytes. The second byte is already on its way while we handle the
 * first, so its NACK must be prepared early. The order is fixed by the reference manual:
 *   read2_prepare()  before the repeated START
 *   read2_begin()    after ADDR, instead of bus_release_after_address(); then wait: BTF
 *   read2_finish()   after BTF: sends STOP and returns both bytes, first one on top
 *   read2_cleanup()  always at the end, also when something failed */
static inline void read2_prepare(void) { I2C1->CR1 |= I2C_CR1_ACK | I2C_CR1_POS; }

static inline void read2_begin(void)
{
    uint32_t key = critical_enter();                  /* nothing may come between these two */
    bus_release_after_address();
    I2C1->CR1 &= ~I2C_CR1_ACK;
    critical_exit(key);
}

static inline uint16_t read2_finish(void)
{
    uint32_t key = critical_enter();
    bus_stop();
    uint32_t first = I2C1->DR;
    critical_exit(key);
    uint32_t second = I2C1->DR;
    return (uint16_t)((first << 8) | second);
}

static inline void read2_cleanup(void) { I2C1->CR1 &= ~(I2C_CR1_ACK | I2C_CR1_POS); }

/* ---- Yours ---- */

/* TODO (Task 9.1): a helper that waits for one SR1 flag. It returns false if AF appears
 * or if 5 ms have passed. Everything below uses it. */

bool i2c_probe(uint8_t addr)
{
    /* TODO (Task 9.1) */
    (void)addr;
    return false;
}

bool i2c_read_reg16(uint8_t addr, uint8_t reg, uint16_t *value)
{
    /* TODO (Task 9.4) */
    (void)addr;
    (void)reg;
    (void)value;
    return false;
}
