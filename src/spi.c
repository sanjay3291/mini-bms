#include "stm32f411xe.h"
#include "spi.h"

/* Lesson 8. The register setup is given and explained. Your parts are marked TODO. */

/* ---- Setup, given ---- */

/* CS is an ordinary output that we control ourselves. */
void spi_cs_low(void)  { GPIOB->BSRR = GPIO_BSRR_BR6; }
void spi_cs_high(void) { GPIOB->BSRR = GPIO_BSRR_BS6; }

void spi_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    (void)RCC->APB2ENR;

    spi_cs_high();                                    /* level first, then make it an output: no low blip */

    /* PB3, PB4, PB5 belong to SPI1 (AF5). After reset, PB3 and PB4 are debug pins,
     * so the old settings are cleared first. */
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL3 | GPIO_AFRL_AFSEL4 | GPIO_AFRL_AFSEL5);
    GPIOB->AFR[0] |= (5UL << GPIO_AFRL_AFSEL3_Pos) | (5UL << GPIO_AFRL_AFSEL4_Pos)
                   | (5UL << GPIO_AFRL_AFSEL5_Pos);
    GPIOB->MODER &= ~(GPIO_MODER_MODER3 | GPIO_MODER_MODER4 | GPIO_MODER_MODER5 | GPIO_MODER_MODER6);
    GPIOB->MODER |= GPIO_MODER_MODER3_1 | GPIO_MODER_MODER4_1 | GPIO_MODER_MODER5_1   /* AF */
                  | GPIO_MODER_MODER6_0;                                              /* output */

    /* CPOL and CPHA stay 0 (mode 0), DFF 0 (8 bits), LSBFIRST 0 (highest bit first). */
    SPI1->CR1 = SPI_CR1_MSTR                          /* we make the clock */
              | SPI_CR1_SSM | SPI_CR1_SSI             /* CS is handled by software; without these
                                                         the hardware drops out of master mode */
              | SPI_CR1_BR_2 | SPI_CR1_BR_0;          /* 101: 100 MHz / 64 = 1.56 MHz */
    SPI1->CR1 |= SPI_CR1_SPE;                         /* switch on last */
}

/* ---- Yours ---- */

/* Flags in SPI1->SR: TXE = room for a byte to send, RXNE = a byte has arrived,
 * BSY = bits are still moving. Data goes in and out through SPI1->DR. */

uint8_t spi_transfer(uint8_t out)
{
    /* TODO (Task 8.1): swap one byte with the other side */
    (void)out;
    return 0U;
}

void spi_transfer_buf(const uint8_t *tx, uint8_t *rx, size_t len)
{
    /* TODO (Task 8.1): and make sure the last bit has left before returning */
    (void)tx;
    (void)rx;
    (void)len;
}
