#include "conf.h"

void confRCC(void){
	// GPIOA y el DMA2
	RCC->AHB1ENR |= (1<<0) | (1 << 22);

	//ADC 1
	RCC->APB2ENR |= (1 << 8);
}

void confGPIO(void){
	GPIOA->MODER |= (3 << 0); // A0 como analogico

	GPIOB-Moder |= (2 << ((*2));
	GPIOB->AFR[1] |= (1 << 0);
}

void confADC(void){
	// ADC1-> SQR3 |= (0 >> 0); IN0 del PA0

	ADC1-> SMPR1 |= (2 << 9);

	ADC1->CR2 |= (1 << 8) | (1 << 9); //Activamos el DMA2 y peticiones continuas

	ADC1->CR1 |= (1 << 8);
	ADC1->CR2 |= (3 << 0);
}

void confDMA(void){
	//Fuente -> Registro del ADC
	DMA2_Stream0->PAR = (uint32_t)&ADC1->DR;

	//Destino->buffer en RAM
	DMA2_Stream0->MOAR = (uint32_t)adc_buffer;

	//Cuantos datos vas a pasar
	DMA2_Stream0->NDTR = ADC_BUFFER_SIZE;

	//Incrementamos memoria y activamos modo circiular
	DMA2_Stream0->CR |= (1 << 8) | (1 << 10);

	//Usando el tamaño de datos de la lec del ADC
	DMA2_Stream0->CR |= (1 << 11) | (1 << 13);

	//Activamos el canal 0 del DMA
	DMA2_Stream0->CR &= ~(0 << 0);

	//Activar el DMA
	DMA2_Stream0->CR |= (1 << 0);
}

void confALL(){
	confRCC();
	confGPIO();
	confADC();
	confDMA();
}
