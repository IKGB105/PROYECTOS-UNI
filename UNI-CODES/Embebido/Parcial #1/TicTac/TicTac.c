#include<stm32f446xx.h>

/*prototipado de funciones*/
void confRCC(void);
void confGPIO(void);
void delay_ms(uint32_t);

/*Función principal*/

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	uint8_t counter = 0;
	uint8_t lecPA0;
	/*uint8_t vec [7] = {0, 1, 2, 3, 2, 1, 0};*/
	while(1){
		for(uint8_t i = 0; i < 4; ++i){
			GPIOA->ODR ^= (1 << counter);
			delay_ms(250);
		}
		
		/*if(GPIOA->IDR & (1 << 0)*/
		/*if(lecPA0 & (1 << 0));
		lecPA0 = (uint8_t)GPIOA->IDR;*/
	}	
}

/*Funciones*/
void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (1 << 0);
}

void confGPIO(void){
	/*CONFIGURAMOS PA5 COMO SALIDA PP (PUSH PULL) Y HS(HIGH SPEED) */
  GPIOA->MODER |= (0x55 << 0); /* (15 << 0) */
	/*GPIOA->MODER |= GPIO_MODER_MODE0 | GPIO_MODER_MODE1 | GPIO_MODER_MODE2 | GPIO_MODER_MODE3;*/ 
	GPIOA->OSPEEDR |=(3 <<10);
}

void delay_ms(uint32_t delay){
	for(uint32_t i =0; i < delay; ++i){
		for(uint32_t j = 0; j < 11500; ++j);
	}
}

