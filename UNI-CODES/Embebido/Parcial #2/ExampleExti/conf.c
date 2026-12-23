#include <stm32f446xx.h>
#include "conf.h"
//implementacion de funciones

void confRCC(void){
	RCC->AHB1ENR |= (5 << 0);	
	RCC-> APB2ENR |= (1 << 14);	
}
void confGPIO(void){
	//Configuramos el bit PA5 como salida PP
	GPIOA->MODER 	 |= (0x01 << 10);
	
	//Configuramos los pines de salida como máxima velocidad. 
	GPIOA->OSPEEDR |= (0x03<<10);
	
	// Configurado el PC13 como entrada y con un Pull up externo
	
}
	
 void confSYSCFG(void) {
	//Activamos la linea EXTI13 del PC13 
	SYSCFG -> EXTICR[3] |= (2 << 4);
	//	
	
}

void confEXTI(void) {
	//Activamos la linea de la EXTI13
	EXTI -> FTSR |= (1 << 13);
	EXTI -> IMR |= (1 << 13);
}



 void confNVIC(void) {
 

		NVIC_EnableIRQ(EXTI15_10_IRQn); 
	NVIC_SetPriority(EXTI15_10_IRQn , 1); 	 
 }