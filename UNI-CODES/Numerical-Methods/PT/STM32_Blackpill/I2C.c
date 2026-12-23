#include "I2C.h"

void I2C_Write(uint8_t add, uint8_t data){
	// Generar condición START
	I2C1->CR1 |= (1<<8);
	while(!(I2C1->SR1 & (1<<0))); // Esperar SB (Start Bit)
	
	// Enviar dirección del esclavo
	I2C1->DR = add;
	while(!(I2C1->SR1 & I2C_SR1_ADDR)); // Esperar ADDR
	(void)I2C1->SR2; // Limpiar bandera ADDR
	
	// Esperar a que el buffer de transmisión esté vacío
	while(!(I2C1->SR1 & I2C_SR1_TXE));
	I2C1->DR = data;
	
	// Esperar a que se transfiera el byte
	while(!(I2C1->SR1 & I2C_SR1_BTF));
	
	// Generar condición STOP
	I2C1->CR1 |= I2C_CR1_STOP;
}
