#include <stm32f446xx.h>
#include "conf.h"

uint8_t SPI_SD(uint8_t);
void delay_ms(volatile uint32_t);

int main(void){
	while(1){
	//Con un cero seleccionamos a nuesto esclavo
	GPIOA->BSRR |= (1<<(4+16));
	//Le mandamos el comando para encender
	SPI_SD(LED_ON);
	//Con un uno deseleccionamos a nuestro esclavo
	GPIOA->BSRR |= (1<<4);
	delay_ms(8000);
		
	//Con un cero seleccionamos a nuesto esclavo
	GPIOA->BSRR |= (1<<(4+16));
	//Le mandamos el comando para encender
	SPI_SD(LED_OFF);
	//Con un uno deseleccionamos a nuestro esclavo
	GPIOA->BSRR |= (1<<4);
	delay_ms(8000);
		
	}
	
}

uint8_t SPI_SD(uint8_t dataTX){
	while(!(SPI1->SR & SPI_SR_TXE));
	SPI1->DR = dataTX;
	while(!(SPI1->SR & SPI_SR_RXNE));
	uint8_t dataRX = SPI1->DR;
	while(SPI1->SR & SPI_SR_BSY);
	
	return dataRX;
	
}

void delay_ms(volatile uint32_t ms){
	while(ms--){
		for(volatile uint32_t i = 0; i < 8000; i++){
			__NOP();
		}
	}
}