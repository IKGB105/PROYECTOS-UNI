#ifndef I2C_H
#define I2C_H
#include <stm32f4xx.h>

#define ADRS_LCD_IC (0x27 << 1) // Dirección del PCF8574: 0x27 -> 0x4E
// Si no funciona, prueba: (0x3F << 1) -> 0x7E

/*Escritura en el I2C*/
extern void I2C_Write(uint8_t address, uint8_t data);

#endif // I2C_H
