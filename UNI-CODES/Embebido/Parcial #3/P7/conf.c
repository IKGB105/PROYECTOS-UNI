#include <stm32f446xx.h>
//TIM1 es el unico que puede ser PWM
// PA8  -> TIM1_CH1
// PB13 -> TIM1_CH1N

//Modulacion del pwm en tiempo real

// Va a ser un TIMER de center aligned, que va a registrar los picos.
//El audios va cambiando, y se va modulando en
//conteo del timer con el sampleo

//Dos timers
// Uno que cuente y otro que saque el PWM modulado respecto a la se?al registrada.

void confRCC(void){
	RCC->AHB1ENR |= (7 << 0); // GPIOA,  GPIOB, GPIOC

	//Activar el CLK del ADC1 y TIM1 y TIM3
	//ME FALTA EL CLK DEL OTRO TIM
	RCC->APB1ENR |= (1<<1);
	RCC->APB2ENR |= (1 << 8) | (1 << 0) ; // ADC1, TIM1, TIM3

}

void confGPIO(){
	//Configurar el bit 3 como entrada analogica. PC3
	GPIOC->MODER |= (3 << 6); // (3 << (3*2));
	GPIOA->MODER |= (2 << 14);
	GPIOA->AFR[0] |= (1 << 14); // ? PA7

//-------- PINES DEL PWM
   GPIOA->MODER |= (2 << (8 * 2));      // PA8 en modo alterno
   GPIOA->AFR[1] |= (1 << ((8 - 8) * 4)); // AF1 (TIM1)

   GPIOB->MODER |= (2 << (13 * 2));     // PB13 alterno
   GPIOB->AFR[1] |= (1 << ((13 - 8) * 4)); // AF1 (TIM1)

	}

void confTIM1(void) {
	// Configurar TIM1 como generador de PWM complementario  con tiempo muerto (deadtime) para emular un half-bridge clase D
	// Activar CLK, PSC y ARR

	//    Frecuencia de reloj del timer: 16 MHz ----- Frecuencia deseada de PWM: 200 kHz
	//    ARR = f_clk / f_PWM = 16 MHz / 100 kHz = 80  -- Nos recomienda de 200kHz para la frecuencia del PWM

	TIM1->PSC = 0;               // Sin prescaler
	TIM1->ARR = (160 - 1);       // Periodo  100 kHz aprox

	//  Modo PWM1 en el canal 1  //    OC1M = 110 (bits 6:4), OC1PE = 1 para permitir preload
	TIM1->CCMR1 |=  (6 << 4);    // Modo PWM1
	TIM1->CCMR1 |=  (1 << 3);    // OC1PE = 1 (Enable preload)

	// (Duty Cycle) inicial del  80% de 80 = 64
	TIM1->CCR1 = (64 - 1);

	//  Salidas del canal 1 y su complementario (CH1 y CH1N)
	//    CC1E = 1 (CH1 habilitado)  //    CC1NE = 1 (CH1N habilitado)   Polaridad alta (CC1P = 0, CC1NP = 0)
	TIM1->CCER |= (1 << 0) | (1 << 2);

	//  Configuramos el tiempo muerto (deadtime)
	TIM1->BDTR |= (16 << 0);     // Deadtime ? 1 ?s

	//Salida principal (Main Output Enable)
	TIM1->BDTR |= (1 << 15);     // MOE = 1

	// Habilitamos auto-reload preload y encendemos el timer
	TIM1->CR1 |= (1 << 7);       // ARPE = 1
	TIM1->CR1 |= (1 << 0);       // CEN = 1 (Inicia el conteo)
}

void confTIM3(void) { // 	Center aligned
	// Configurar TIM3 ? Configure TIM3) to generate update IRQ at desired sampling rate. ISR
   //only sets sample_flag = true.

	//    Frecuencia de reloj del timer: 16 MHz ----- Frecuencia deseada de PWM: 200 kHz
	//    ARR = f_clk / f_PWM = 16 MHz / 200 kHz = 80  -- Nos recomienda de 200kHz para la frecuencia del PWM

	TIM3->PSC = 0;               // Sin prescaler
	TIM3->ARR = (160 - 1);       // Periodo 200 kH
	/*ARPE and CEN ON - Habilitamos auto-reload preload y encendemos el timer
	  Y habilitamos el center align counter */
	TIM3->CR1 |= (0x81<<0) | (1 << 5); 	// ARPE = 1 | CEN = 1 | CMS = 10 (center aligned mode 1)

}



void confADC(void) {
	//Empezamos el ADC1 con la conversion el canal 13 que esta el el PC13
	ADC1-> SQR3 |= (13 << 0);
	//Estamos configurando el samplep
	ADC1->SMPR1 |= (2 << 9);
	ADC1->CR1   |= ( 1 << 8);
	ADC1->CR2   |= ( 3 << 0);

}
