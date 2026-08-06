#include<stm32f446xx.h>

/*prototipado de funciones*/
void confRCC(void);
void confGPIO(void);

/*Función principal*/

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	while(1){
		GPIOA->ODR ^= ( 1 << 5);
		/*GPIOA->ODR ^= GPIO_ODR_OD5;*/
		for(unsigned int i = 0; i < 500000; i++);
	}	
	 
	/* for(;;) ; Ciclo infinito*/
	/* ^= ( ESTO ES UN EOR)*/
	/* |= ( ESTO ES UN OR)*/
	
}

/*Funciones*/
void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (1 << 0);
}

void confGPIO(void){
	/*CONFIGURAMOS PA5 COMO SALIDA PP (PUSH PULL) Y HS(HIGH SPEED) */
  GPIOA->MODER |= (1 <<10);
	GPIOA->OSPEEDR |=(3 <<10);
}