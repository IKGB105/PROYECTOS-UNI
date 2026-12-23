#include <stm32f4xx.h>
#include "conf.h"

void confRCC(void){
	RCC->AHB1ENR |= (1<<0);
	
	// Encendemos CLK del SPI
	RCC->APB2ENR |= (1<<12);
	
}

void confGPIO(void){
	//Configuramos el bit 4 al 6 del PA como AF
	GPIOA->MODER |= (2<<(2*5) | 2<<(2*6) | 2<<(2*7)) ;
	
	//Activamos la función alterna del SPI1, es la número 5
	GPIOA->AFR[0] |= (5<<(4*5)) | (5<<(4*6)) | (5<<(4*7));

	
	//Esa habilitación es por hardware, lo que indica que es manual
	GPIOA->MODER |= (1<<(2*4));
	
	//High Speed
	GPIOA->OSPEEDR |= (3<<(2*4));

}


void confSPI(void){
	//En la primer máscara seleccionamos 1MHz de velovcidad del SCLK nomás porque sí
	//En la segunda máscara configuramos este micro como modo maestro
	//En la tercer máscara activamos el modo de software por esclavo (esclavo recibe habilitación por software)
	//En la cuarta máscara hacemos que el SSI haga caso cuando se habilite el SSM y sirve para forzar una habilitación en el maestro
	//Además estamos configurando el modo 0->CPHA = 0, CPOL = 0. Mandamos el MSB en una trama de 8 bits
	SPI1->CR1 |= (3 << 3) | (1 << 2) | (1 << 9) | (1 << 8);
	
	SPI1->CR1 |= (1 << 6);
	
	
	
	



}