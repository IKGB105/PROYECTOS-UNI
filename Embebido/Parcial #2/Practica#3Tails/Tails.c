// ------- Main Library -------
#include <stm32f446xx.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
// --------- Function ---------
//=-------- Parametros ---------
#define initialms 500000U
#define finalms 1000000U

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
void vTaskLed2(void *);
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
    xPeriodQueue= xQueueCreate( 2, sizeof( uint32_t ) );

    xTaskCreate(vTaskLed, "LED Task", 100, NULL, 2, NULL);
		xTaskCreate(vTaskLed2, "LED Task", 100, NULL, 2, NULL);
    xTaskCreate(vTaskButton, "BUTTON Task", 100, NULL, 1, NULL);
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
		TickType_t waitTicks = (pdMS_TO_TICKS(initdel));
   if(xQueueReceive(xPeriodQueue, &receivedQueue, waitTicks) == pdPASS){ /*Es el & pa que envie el inicio del struct */
			if(receivedQueue)
					GPIOA->ODR = ( 1 << 5);
			else GPIOA->ODR = ( 0 << 5);
			}
		}
	}
	
	void vTaskLed2(void *pvParameters) {
    (void) pvParameters;
    uint32_t receivedQueue;
    TickType_t blinkDelay = pdMS_TO_TICKS(500);

    for (;;) {
        // Cambiar velocidad cuando llega un nuevo estado
        if (xQueueReceive(xPeriodQueue, &receivedQueue, blinkDelay) == pdPASS) {
            if (receivedQueue) {
                blinkDelay = pdMS_TO_TICKS(100);
            } else {
                blinkDelay = pdMS_TO_TICKS(1000);
            }
        }

        GPIOB->ODR ^= (1 << 0); // Toggle LED2
        vTaskDelay(blinkDelay);
    }
}
	
	
	
	
void vTaskButton(void *pvParameters){
		(void) pvParameters;
		uint8_t lastState =1; //Comprueba el ultimo estado del boton
		uint32_t period = 1;
    for(;;){
    uint8_t actualState; //Comprueba el ultimo estado del boton
		if (!(GPIOC->IDR & (1 << 13)))/*1/2 segundo*/
			actualState = 1;
		else
			actualState = 0;
		
		/*Debounce*/
		if (lastState == 1 && actualState == 0) {
			vTaskDelay(pdMS_TO_TICKS(20));
			period ^= 1; 
			if (xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10))!= pdPASS){
				uint32_t temp; //limpiar la Queue
				if(xQueueReceive(xPeriodQueue, &temp, 0) == pdPASS)
					(void) xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10));
			}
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
	RCC->AHB1ENR |= (7 << 0);

}

void confGPIO(void){
	// Comfiguramos PA5, PA6, como salida PP
  GPIOA->MODER |= (1  << 10); /* (15 << 0) */
	GPIOB->MODER |= (1  << 0); /* (15 << 0) */
	
	GPIOA->OSPEEDR |= (1 << 10);
	GPIOB->OSPEEDR |= (1 << 0);
	
	// Comfiguramos PC13, como entrada flotante 
	// Ya viene por default
}