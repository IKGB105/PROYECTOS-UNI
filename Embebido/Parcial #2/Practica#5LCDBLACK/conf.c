#include "conf.h"

// --------- Function ---------
	 
void confRCC(void){
	RCC->AHB1ENR |= (1 << 0) ; // Habilitar reloj GPIOA
}

void confGPIO(){
		//GPIOA A0 - A5 as outputs
		GPIOA->MODER |= (0x0555<<0);
		GPIOA->OSPEEDR |= (0xFFFF<<0);
	}

void initLCD() {
	GPIOA->ODR &= ~(0x3F << 0); 
	delay_ms();
	
	lcdComando(0x33);	
	lcdComando(0x32);
	lcdComando(0x28);
	lcdComando(0x0F);
	lcdComando(0x06);	
	lcdComando(0x01);
	lcdComando(0x80);
}

void lcdComando(uint8_t data){

	GPIOA->ODR &= ~(0x3F << 0); 
	
	GPIOA->ODR = (data >> 4); 
	prenderEN(); 
		
	GPIOA->ODR = (data &0xF); 
	prenderEN();
	
	delay_ms();
}

void lcdImprimir(char* texto) {
	GPIOA->ODR |= (1 << 5); 

	while(*texto){
		GPIOA->ODR &= ~(0xF); 
		GPIOA->ODR |= (*texto >> 4); 
		prenderEN();
		
		delay_ms();
		
		GPIOA->ODR &= ~(0xF ); 
		GPIOA->ODR |= (*texto &0xF); 
		prenderEN();
		delay_ms();

		texto ++;
	}
}

void lcdScrollLeft (int times){
	for (int i = 0; i < times; i++){	
		lcdComando(0x18);
	}
}

void lcdScrollRight(int times){
	for (int i = 0; i < times; i++){	
		lcdComando(0x1C);  
	}

}

void lcdClear (){
	lcdComando(0x01);
}

void lcdCursorON (){
	lcdComando(0x02);
}

void lcdCursorOFF (){
	lcdComando(0x00);
}

void lcdBlinkON(){
	lcdComando(0x01);
}

void lcdBlinkOFF(){
	lcdComando(0x00);
}

void prenderEN(void){
	GPIOA->ODR  |=	(1 << 4); // ENABLE = 1
	delay_ms(); // Delay de 5 ms
	GPIOA->ODR  &=  ~(1 << 4); // ENABLE = 0
}

void delay_ms(){
	uint32_t delay = 10; 
	for(uint32_t i =0; i < delay; ++i){
		for(uint32_t j = 0; j < 1150; ++j);
	}
}