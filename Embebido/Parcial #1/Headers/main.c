#include"conf.h"
/*prototipado de funciones*/


void delay_ms(uint32_t);
/*Función principal*/

int main(void){
	//etClkHSE();
	//setClkPLL();
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	while(1){	
		GPIOA->ODR ^=(1<<5);
	//	delay_ms(1);
	}
}

void delay_ms(uint32_t delay){
	for(uint32_t i =0; i < delay; ++i){
		for(uint32_t j = 0; j < 11500; ++j);
	}
}

