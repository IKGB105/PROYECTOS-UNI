#include "conf.h"
#include <stm32f446xx.h>
// USART2: PA2(TX), PA3(RX) - PuTTY/USB
// USART1: PA9(TX), PA10(RX) - NodeMCU
// PA4 : NSS
// PA5 : SCLK
// PA6 : MISO
// PA7 : MOSI

void confRCC(void){
	RCC->AHB1ENR |= (1<<0) | (1<<2); // GPIOA y GPIOC
	
	// Encendemos CLK del SPI
	RCC->APB2ENR |= (1 << 12);
	
	// Relojes USART2 (PuTTY)
	RCC->APB1ENR |= (1 << 17); // USART2
	
	// Relojes USART1 (NodeMCU)
	RCC->APB2ENR |= (1 << 4);  // USART1
}

void confGPIO(void){
	// Configuramos el bit 4 al 7 del PA como AF para SPI
	GPIOA->MODER |= (2<<(2*4))|(2<<(2*5)) | (2<<(2*6)) | (2<<(2*7));
	
	// Activamos la función alterna del SPI1, es la número 5
	GPIOA->AFR[0] |= (5 <<(4*4))| (5<<(4*5)) | (5<<(4*6)) | (5<<(4*7));
	
	// LED en PC13
	GPIOC->MODER |= (1<<(2*13));
	GPIOC->OSPEEDR |= (3<<(2*13));
	GPIOC->ODR |= (1<<13);
	
	// ===== USART2 (PuTTY) - PA2(TX), PA3(RX) =====
	GPIOA->MODER |= (2 << (2*2)|2 <<(2*3)); // ALTERNATE FUNCTION
	GPIOA->AFR[0] |= (7<<(4*2)|7<<(4*3));   // AF7 del USART2
	
	// ===== USART1 (NodeMCU) - PA9(TX), PA10(RX) =====
	GPIOA->MODER |= (2 << (2*9)|2 <<(2*10)); // ALTERNATE FUNCTION
	GPIOA->AFR[1] |= (7<<(4*1)|7<<(4*2));    // AF7 del USART1 (AFR[1] porque PA9-PA10)
}

void confSPI(void){
	// Obligamos al esclavo prendido
	SPI1->CR1 |= (1 << 9);   
	SPI1->CR1 |= (3 << 3);
	SPI1->CR1 |= (1 << 6);
}

void confUSART(void){
	// ===== USART2 (PuTTY) =====
	USART2->CR1 |= (1<<15)  // 8 OVERSAMPLING
				|(1<<3)     // ENABLE TX
				|(1<<2)     // ENABLE RX
				|(1<<13);   // ENABLE USART
	USART2->BRR = 0xD06;    // 9600 baudios
	
	// ===== USART1 (NodeMCU) =====
	USART1->CR1 |= (1<<15)  // 8 OVERSAMPLING
				|(1<<3)     // ENABLE TX
				|(1<<2)     // ENABLE RX
				|(1<<13);   // ENABLE USART
	USART1->BRR = 0xD06;    // 9600 baudios
}

void confALL(){
	confRCC();
	confGPIO();
	confUSART();
	confSPI();
}