#include "conf.h"
#include <stdio.h>
#include <stm32f446xx.h>

#define PPR 1  //  Para el botón = 1 pulso por revolución simulada
// 	Pulso = 1 revolución simulada
//  PPR = pulsos por revolucion


int main(void) {
    confRCC();
    confGPIO();
    initLCD();
    confTIM2();
    confTIM3();
    
	// Automaticamente escribe en la izquierda. NO necesario: LCD_SetCursor(0, 0); 
    LCDImprimir("RPM:");

    while (1) {
        if (TIM3->SR & TIM_SR_UIF) { // Checa si la Update Interrupt Flag (TIM_SR_UIF) in the Status Register (SR) of Timer 3 (TIM3) is set
					//This condition is true when the timer has finished a period, rolled over, or reached its auto-reload value, and it is used to trigger an action, such as a delay or the execution of an interrupt service routine. 
          // Si el Timer 3 acaba su periodo 1 segundo, entonces empieza el calculo de rpm.  
						TIM3->SR &= ~TIM_SR_UIF; // Limpia bandera

            uint32_t pulsos = TIM2->CNT; // Variable pulsos = contador en TIM2
            TIM2->CNT = 0; 							 // Limpiar ese contador para la siguiente iteracion

            uint32_t rpm = pulsos * 60/ PPR; //  RPM formula 

						LCDCursor(0, 5); // Se salta 5 espacios para escribir adelante de RPM:
            LCDImprimir("     ");
            LCDCursor(0, 5);
            LCD_ShowNumber(rpm);
        }
    }
}
