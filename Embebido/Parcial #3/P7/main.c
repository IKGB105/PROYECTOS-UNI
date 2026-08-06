#include"conf.h"
#include <stm32f446xx.h>

/prototipado de funciones/
uint16_t convADC(void);
/Variable global/

int duty = 0;

int main(void){
	 /Llamada de la funciones de inicializacion/
	confRCC();
	confGPIO();
	confTIM1();
	confTIM3();
	confADC();
	ADC1->CR2 |= ADC_CR2_SWSTART;  // Inicia la primera conversión del ADC

while (1) {
    TIM1->CCR1 = convADC();  // Asigna el valor convertido al registro CCR1 del TIM1
    // CCR1 controla el ciclo de trabajo del PWM en el canal 1 del TIM1
		}
}
uint16_t convADC(void) {
    while(!(ADC1->SR & ADC_SR_EOC));  // Espera bloqueante a que termine la conversión del ADC

		// ADC_SR_EOC = End Of Conversion - Bandera que indica que la conversión terminó
    // El while se queda esperando hasta que esta bandera se active

    while(!(TIM1->SR & TIM_SR_UIF));  // Espera bloqueante a que el TIM1 genere un update
    // TIM_SR_UIF = Update Interrupt Flag - Bandera de actualización del timer
    // Esto sincroniza la lectura con el periodo del TIM1

    long valor = ADC1->DR * TIM3->CNT * 160;

		// ADC1->DR = Data Register - Contiene el resultado de la conversión ADC (0-4095)
    // TIM3->CNT = Counter Value - Valor actual del contador TIM3
    // * 80 = Factor de escalamiento para ajustar el rango del resultado
    // Esta operación combina el valor del ADC con la posición del contador TIM3

    return valor;  // Retorna el valor calculado para el ciclo de trabajo del PWM
}

//ADC1->CR2 |= ADC_CR2_SWSTART;
//	while (1) {
//			TIM1 ->CCR1 = convADC();
//	}
//}

//	uint16_t convADC(void){
//	while(!(ADC1->SR & ADC_SR_EOC)); // Checa el ADC
//	while(!(TIM1->SR & TIM_SR_UIF));// Checa el contador el contador 3.  NOT
//	// polling a la bandera
//	// Cuando acabe el TIM1, ya puede
//	long valor = ADC1->DR * TIM3->CNT * 80;
//	//valor del duty
//	return valor;
//
//}
