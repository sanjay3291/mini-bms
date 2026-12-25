#ifndef I2C_H
#define I2C_H
#include <stdint.h>
#include <stdbool.h>
/* I2C1 on the Arduino header: SCL = D15 (PB8), SDA = D14 (PB9), 100 kHz.
 * addr is always the 7-bit address, for example 0x40. */
void i2c_init(void);
bool i2c_probe(uint8_t addr);                                  /* true if something answers */
bool i2c_read_reg16(uint8_t addr, uint8_t reg, uint16_t *value);  /* big-endian 16-bit register */
#endif
