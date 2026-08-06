#include<FreeRTOS.h>
#include<task.h>
#include"conf.h"
/*prototipado de funciones*/

/*Variable global*/
int contador = 0;

//Funcion del Free RTOS
void vTaskLed(void *);
void vTaskLCD(void *);

int main(void){
	 /*Llamada de la funciones de inicializacion*/
	confRCC();
	confGPIO();
	initLCD();
	confEXTI();
	confSYSCFG();
	confNVIC();
	
	/*Creacion de los task*/
	xTaskCreate(vTaskLed, "LED Task", 100, NULL, 1, NULL);
	xTaskCreate(vTaskLCD, "LCD Task", 100, NULL, 2, NULL);
	vTaskStartScheduler();
	
	while(1); // Jamas Llega al While del main
}

// Tarea del led que prende cada 1 segundo
void vTaskLed(void *pvParameters){
	(void) pvParameters;
	while(1){
		GPIOA->ODR ^=(1<<5);
		vTaskDelay(1000/portTICK_PERIOD_MS); //Delay de 1 segundo
	}
}

//La tarea de la LCD
void vTaskLCD(void *pvParameters){
	(void) pvParameters;
	while(1){
		vTaskDelay(1000/portTICK_PERIOD_MS);
		LCDImprimir("Pulsaciones:");
		LCDCursor(0, 5); // Se salta 5 espacios para escribir adelante de RPM:
    LCDImprimir("     ");
    LCDCursor(0, 5);
    LCD_ShowNumber(contador);
		contador = 0;
		// Esto es un delay de .5 segundos o 500 ms
	}
}

//Exti de boton de la placa interno
void EXTI15_10_IRQHandler (void) {
	// El PR me dice que si hubo una interrupcion
	if(EXTI->PR & (1 <<13)){
		//GPIOA->ODR ^= (1 << 5);
		
		//Encender contador
		contador += 1;
		
		EXTI->PR = EXTI_PR_PR13;
	}
}

