// ------- Main Library -------
#include <stm32f446xx.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
// --------- Function ---------
//=-------- Parametros ---------
#define initialms 100U
#define finalms 1000U

void confRCC(void);
void confGPIO(void);

// --------- Function ---------

/*typedef enum {
    CMD_BLINK = 0,
    CMD_ON = 1,
    CMD_OFF = 2 
    } ledCMD_t;*/
		
QueueHandle_t xPeriodQueue = NULL;

void vTaskLed(void *);
void vTaskButton(void *);

// ---------- Class ----------
// -------- Variables --------
// ----------- Main -----------

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();

    /*
xTaskCreate( TaskFunction_t pxTaskCode, const char * const pcName, 
const configSTACK_DEPTH_TYPE uxStackDepth, void * const pvParameters,
UBaseType_t uxPriority, TaskHandle_t * const pxCreatedTask ) PRIVILEGED_FUNCTION;
*/
    /*Create Tasks*/
    xPeriodQueue= xQueueCreate( 1, sizeof( uint32_t ) );

    xTaskCreate(vTaskLed, "LED Task", 100, NULL, 1, NULL);
    xTaskCreate(vTaskButton, "BUTTON Task", 100, NULL, 2, NULL);
    /*Created*/
    vTaskStartScheduler();
    while(1);
}

/* Implementacion */	 

void vTaskLed(void *pvParameters){
    (void) pvParameters;
    uint32_t initdel = initialms;
    uint32_t receivedQueue;
  while(1){
		GPIOA->ODR ^= ( 1 << 5);
		// BaseType_t
		TickType_t waitTicks = (pdMS_TO_TICKS(initdel));
    /*Va revisar lo que hay en la cola de xperiodqueue cada inicialms*/
		//if(xQueueReceive(xPeriodQueue, &receivedQueue, pdMS_TO_TICKS(initialms)) == pdPASS){ /*Es el & pa que envie el inicio del struct */
    if(xQueueReceive(xPeriodQueue, &receivedQueue, waitTicks) == pdPASS){ /*Es el & pa que envie el inicio del struct */
			if(receivedQueue < 1)
				initdel = initialms;
			if(receivedQueue >= finalms)
				initdel = finalms;
			initdel = receivedQueue;
			}
		}
	}
	
void vTaskButton(void *pvParameters){
		(void) pvParameters;
		uint8_t lastState =1; //Comprueba el ultimo estado del boton
		uint32_t period = initialms;
    for(;;){
    uint8_t actualState; //Comprueba el ultimo estado del boton
		if (!(GPIOC->IDR & (1 << 13)))/*1/2 segundo*/
			actualState = 1;
		else
			actualState = 0;
		
		/*Debounce*/
		if (lastState == 1 && actualState == 0) {
			vTaskDelay(pdMS_TO_TICKS(20));
			period += initialms; 
			//xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10));
			if (xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10))!= pdPASS){
				uint32_t temp; //limpiar la Queue
				if(xQueueReceive(xPeriodQueue, &temp, 0) == pdPASS)
					(void) xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10));
			}
			}
		lastState = actualState;
		vTaskDelay(pdMS_TO_TICKS(50));
		}
}

/*Funciones*/
void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (5 << 0);
}

void confGPIO(void){
	// Comfiguramos PA5, PA6, como salida PP
  GPIOA->MODER |= (1  << 10); /* (15 << 0) */
	GPIOA->OSPEEDR |= (1 << 10);
	
	// Comfiguramos PC13, como entrada flotante 
	// Ya viene por default
}