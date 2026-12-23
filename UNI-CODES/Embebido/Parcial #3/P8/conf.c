#include "conf.h"
//TIM3 no sera conectado a nada.

// PC3	-> ADC - generador de señal
// PA4 -> DAC salida

void confRCC(void){
	RCC->AHB1ENR |= (7 << 0); // GPIOA,  GPIOB, GPIOC
	// Activamos el ADC y TIM3
	RCC->APB2ENR |= (1<<8);
	// Actiamos el DAC y el reloj del TIM3
	RCC->APB1ENR |=  (1 << 29) | (1 << 1);
}

void confGPIO(){
	//Configura el bit 3 como entrada analogica. PC3
	GPIOC->MODER |= (3 << 6); // ADC PC3

	//Configura el pin PA4 como salida analogica DAC1
	GPIOA->MODER |= (3 << 8);  // PA4 en modo analógico (11)
}

void confTIM3(void) { // 	Center aligned
	// Configurar TIM3 � Configure TIM3) to generate update IRQ at desired sampling rate. ISR
	//only sets sample_flag = true.

	//    Frecuencia de reloj del timer: 16 MHz ----- Frecuencia deseada de PWM: 200 kHz
	//    ARR = f_clk / f_PWM = 16 MHz / 48 kHz = 333  -- Nos recomienda de 200kHz para la frecuencia del PWM

	TIM3->PSC = 0;               // Sin prescaler
	TIM3->ARR = (333 - 1);       // Periodo 200 kH
	/*ARPE and CEN ON - Habilitamos auto-reload preload y encendemos el timer
	  Y habilitamos el center align counter */
	TIM3->CR1 |= (0x81<<0); 	// ARPE = 1 | CEN = 1 | CMS = 10 (center aligned mode 1)
	TIM3->DIER |= TIM_DIER_UIE;
}

void confNVIC(void) {
	NVIC_EnableIRQ(TIM3_IRQn);
	NVIC_SetPriority(TIM3_IRQn,1);
}

void confDAC(void) 	{
	// Hablitamos el canal 1 del DAC  y desabilitamos el buffer
	DAC->CR |= (1 << 0);
	// Habilitamos el disparo por medio de software
	DAC->CR |= (1<<18)|(7 << 19);
}

void confADC(void) {
	//Empezamos el ADC1 con la conversion el canal 13 que esta el el PC13
	ADC1-> SQR3 |= (13 << 0);
	//Estamos configurando el samplep
	ADC1->SMPR1 |= (2 << 9);
	ADC1->CR1   |= ( 1 << 8);
	ADC1->CR2   |= ( 3 << 0);
}

void confALL(void){
	confRCC();
	confGPIO();
	confTIM3();
	confNVIC();
	confADC();
	confDAC();
}
