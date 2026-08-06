//Instalar paquetes de de FreeRTOS //
//Archivo de FreeRTOS que se llama Test TASK //
/* Librerias */

#include <stm32f446xx.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h> // codigo de no freeertos//

typedef enum {
	CMD_BLINK = 0,
	CMD_ON = 1,
	CMD_OFF = 2

}ledCMD_t;

QueueHandle_t xLedQueue;
/*typedef struct {

}s1; 	*/


void confRCC (void)
void confGPIO(void)

//Funciones del freeRTOS

void vTaskLed(void *)
void vTaskButton(void *)

//Funcion principal //
int main (void) {
	confRCC();
	confGPIO();

	xLedQueue = xQueueCreate(1, sizeof(ledCMD_t);

	xTaskCreate(vTaskLed, "LED Task", 100, NULL, 1, NULL);
  vTaskCreate(vTaskButton, "Button Tasl", 100, NULL, 1, NULL);

	while(1);
	}

	void
