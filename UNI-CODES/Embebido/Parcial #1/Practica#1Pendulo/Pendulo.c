#include<stm32f446xx.h>

/*prototipado de funciones*/
void confRCC(void);
void confGPIO(void);
void delay_ms(uint32_t);
/*Función principal*/

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	uint8_t counter = 25;
	//uint16_t limitemax = 250000;
	/*uint8_t vec [7] = {0, 1, 2, 3, 2, 1, 0};*/
	uint16_t valores[18] = {0x1C, 0x38, 0x70, 0xE0, 0xC0, 0x80, 0xC0, 0xE0, 0x70, 0x38, 0x1C, 0x0E, 0x07, 0x03, 0x01, 0x03, 0x07 , 0x0E};
	while(1){
		for(uint8_t i = 0; i < 18; ++i){
			if(GPIOA->IDR & (1 << 8)){
				counter --;
			}
			
			if(GPIOA->IDR & (1 << 9)){
					counter ++;
			}
			
			GPIOA->ODR = valores[i];
			delay_ms(counter);
		}
	}	
}

/*Funciones*/
void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (1 << 0);
}

void confGPIO(void){
  GPIOA->MODER |= (0x5555  << 0); /* (15 << 0) */
	GPIOA->PUPDR |= (0xA0000 <<0);
	GPIOA->OSPEEDR|= (0xFFFFF <<0);
}

void delay_ms(uint32_t delay){
	for(uint32_t i =0; i < delay; ++i){
		for(uint32_t j = 0; j < 11500; ++j);
	}
}

