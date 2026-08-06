#include <stm32f446xx.h>
#include "conf.h"

int main(void ){
	confRCC();
	confGPIO();
	confEXTI();
	confSYSCFG();
	confNVIC();
	while(1){
	}

}

void EXTI15_10_IRQHandler (void) {
	// El PR me dice que si hubo una interrupcion
	if(EXTI->PR & (1 <<13)){
		GPIOA->ODR ^= (1 << 5);
		EXTI->PR = EXTI_PR_PR13;
	}
}




