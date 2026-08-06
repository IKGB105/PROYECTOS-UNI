#include "conf.h"
#include "comusart.h"
#include <stm32f446xx.h>

int main(void){	
	confALL();
	while(1){
		USART_Count();
	}
}
	 