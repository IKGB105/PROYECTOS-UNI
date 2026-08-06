#include"conf.h"
#include<FreeRTOS.h>
#include<task.h>
/*prototipado de funciones*/

/*Función principal*/

//Funcion del Free RTOS
void vTaskLed(void *);
void vTaskButton(void *);
	

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	
	xTaskCreate(vTaskLed, "LED Task", 100, NULL, 1, NULL);
	xTaskCreate(vTaskButton, "Button Task", 100, NULL, 2, NULL);
	vTaskStartScheduler();
	
	while(1); // Jamas Llega al While del main
}

void vTaskLed(void *pvParameteres){
	while(1){
		GPIOA->ODR ^=(1<<5);
		vTaskDelay(500/portTICK_PERIOD_MS);
		// Esto es un delay de .5 segundos o 500 ms
	}
}

void vTaskButton(void *pvParameteres){ 
	for(;;){
		if(!((GPIOC->IDR) & (1 << 13)))
			GPIOA->ODR ^=(1<<5);
		vTaskDelay(100/portTICK_PERIOD_MS);
	}
}