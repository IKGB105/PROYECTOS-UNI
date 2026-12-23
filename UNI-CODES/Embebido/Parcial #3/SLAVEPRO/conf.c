
#include "conf.h"
#include <stm32f446xx.h>
// PA2 : TX 
// PA3 : RX
// PA4 : NSS
// PA5 : SCLK
// PA6 : MISO
// PA7 : MOSI

void confRCC(void){
	RCC->AHB1ENR |= (1<<0) | (1<<2); // GPIOA y GPIOC
	
	// Encendemos CLK del SPI
	RCC->APB2ENR |= (1 << 12);
	
	// Relojes USART2
	RCC->APB1ENR |=(1 << 17); //ENCENDEMOS USART2
	//	RCC->AHB1ENR |= (1<<0); // GPIOA
    
}

void confGPIO(void){
	//Configuramos el bit 4 al 7 del PA como AF
	GPIOA->MODER |= (2<<(2*4))|(2<<(2*5)) | (2<<(2*6)) | (2<<(2*7));
	
	//Activamos la funci?n alterna del SPI1, es la n?mero 5
	GPIOA->AFR[0] |= (5 <<(4*4))| (5<<(4*5)) | (5<<(4*6)) | (5<<(4*7));
	
	GPIOC->MODER |= (1<<(2*13));
	
	GPIOC->OSPEEDR |= (3<<(2*13));
	
	GPIOC->ODR |= (1<<13);
	
	// Configuramos bit 2 y 3 del GPIOA para USART2
	GPIOA->MODER |= (2 << (2*2)|2 <<(2*3));//ALTERNATE FUNCTION DEL PA2 y PA3
	// Activamos funciones alternas del USART2
	GPIOA->AFR[0]|=(7<<(4*2)|7<<(4*3));//PARTE BAJA DEL AFR Y PONEMOS EL AF7 DEL USART
	}


void confSPI(void){
	//Obligamos al esclavo prendido
	SPI1->CR1 |= (1 << 9);   
	SPI1->CR1 |= (3 << 3);
	SPI1->CR1 |= (1 << 6);
}

void confUSART(void){//esta configurado a traa de 8 bits con 1 bit de parada sin paridad
	USART2->CR1|=(1<<15)//8 OVERSAMPLING
				|(1<<3) //ENABLE TX
				|(1<<2) //ENABLE RX
				|(1<<13)//ENABLE USART
				;
	USART2->BRR=0xD06;//configuramos velocidad el baudrate de 9600baudios
}

void confALL(){
	confRCC();
	confGPIO();
	confUSART();
	confSPI();
}
