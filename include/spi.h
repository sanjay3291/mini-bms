#ifndef SPI_H
#define SPI_H
#include <stdint.h>
#include <stddef.h>
/* SPI1 on the Arduino header: SCK = D3 (PB3), MISO = D5 (PB4), MOSI = D4 (PB5), CS = D10 (PB6) */
void spi_init(void);                                             /* mode 0, 8 bit, MSB first */
void spi_cs_low(void);
void spi_cs_high(void);
uint8_t spi_transfer(uint8_t out);                               /* sends one byte, returns the byte received */
void spi_transfer_buf(const uint8_t *tx, uint8_t *rx, size_t len);
#endif
