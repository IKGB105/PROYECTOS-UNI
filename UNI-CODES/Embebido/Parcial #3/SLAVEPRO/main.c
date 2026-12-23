#include "conf.h"
#include <stm32f446xx.h>
#include "comusart.h"


int main(void) {
	confALL();	// Todas las configuraciones de SPI y USART2 
	while(1){
      USART_Count();
	}
}	


