#include<FreeRTOS.h>
#include<task.h>
#include"conf.h"
/*prototipado de funciones*/

/*Función principal*/

//Funcion del Free RTOS
void vTaskLed(void *);
void vTaskLed2(void *);

int main(void){
	setClkPLL();
	confRCC(); /*Llamada de la funcion*/
	confGPIO();
	
	xTaskCreate(vTaskLed, "LED Task", 100, NULL, 1, NULL);
	xTaskCreate(vTaskLed2, "Led2 Task", 100, NULL, 2, NULL);
	vTaskStartScheduler();
	
	while(1); // Jamas Llega al While del main
}

void vTaskLed(void *pvParameters){
	while(1){
		GPIOA->ODR ^=(1<<5);
		vTaskDelay(700/portTICK_PERIOD_MS);
		// Esto es un delay de .5 segundos o 500 ms
	}
}


void vTaskLed2(void *pvParameters){
	while(1){
		GPIOA->ODR ^=(1<<6);
		vTaskDelay(300/portTICK_PERIOD_MS);
		// Esto es un delay de .5 segundos o 500 ms
	}
}
