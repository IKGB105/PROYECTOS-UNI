/*Pasos para crear un archivo CORRECTAMENTE*/

/*Crear una carpeta adentro 
Generamos dos tareas que sean manejdadas por un semaforo una tarea parpadeara
5 veces para despues cederla accion a la tarea 2 y este parpadea 10 y asi ciclamos
*/
//Implement a traffic-light coordination using FreeRTOS semaphores and a queue: red
//for 5 s → green 3 s → yellow 2 s (yellow blinking at 250 ms). A button toggles an
//emergency mode via a queue: when emergency is enabled, all three LEDs blink
//indefinitely until the button is pressed again.


// ------- Main Library -------
#include <stm32f446xx.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include <semphr.h>

//Parametros 
#define initialms 100U
#define finalms 2000U

//Administradores //
QueueHandle_t xPeriodQueue = NULL;
SemaphoreHandle_t semaphoreA = NULL;
SemaphoreHandle_t semaphoreB = NULL;
SemaphoreHandle_t semaphoreC = NULL; // Tercer LED

//Prototipado de funciones
void confRCC(void);
void confGPIO(void); // Falta configurar el otro LED

// --------- Function ---------
void vTaskA(void *);  // Mantenga encendido 5 segundos
void vTaskB(void *); // Mantenga encendido por 3 segundos 
void vTaskC (void *); // Parpadeo por 250ms  segundos y despues se la dan acccion a la
void vTaskControl(void *); // Tarea de control del sistema  PRIORIDAD 2
void vTaskButton(void *); // Tarea de control de boton con mayor prioridad 1

// ---------- Class ----------
// -------- Variables --------
// ----------- Main -----------

int main(void){
	confRCC(); /*Llamada de la funcion*/
	confGPIO();

    /*Create Tasks*/
    xPeriodQueue= xQueueCreate( 1, sizeof( uint32_t ) );
	
		semaphoreA =	xSemaphoreCreateBinary();
		semaphoreB =	xSemaphoreCreateBinary();
    semaphoreC =	xSemaphoreCreateBinary();
	
		xSemaphoreGive(semaphoreA);	
        
    xTaskCreate(vTaskA, "LED Red Task", 100, NULL, 3, NULL); //tskIDLE_PRIORITY +1
		xTaskCreate(vTaskB, "LED Green Task", 100, NULL, 4, NULL);
		xTaskCreate(vTaskC, "LED Yellow Task", 100, NULL, 5, NULL);
	
	  xTaskCreate(vTaskButton, "BUTTON Task", 100, NULL, 6, NULL); //Deberia ser ma
 
    /*Created*/
    vTaskStartScheduler();
    while(1);
}

/* Implementacion */	 
//Manda el estado del boton a control 
void vTaskButton(void *pvParameters){
		(void) pvParameters;
		uint8_t lastState =1; //Comprueba el ultimo estado del boton
		uint32_t period = 1;
    for(;;){
    uint8_t actualState; //Comprueba el ultimo estado del boton
		if (!(GPIOC->IDR & (1 << 13)))
			actualState = 1;
		else
			actualState = 0;
		
        // Si se presiona el boton, que entre la funcion de control
        if (actualState != lastState) {
            xQueueSend(xPeriodQueue, &period, pdMS_TO_TICKS(10));
            //Manda el valor a control
        }

		//Debounce
		if (lastState == 1 && actualState == 0) {
			vTaskDelay(pdMS_TO_TICKS(20));
			period ^= 1; 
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

void vTaskA(void *pvParameters){
(void)pvParameters;
	 uint32_t receivedQueue;
	uint32_t contador = 1;
	GPIOA ->ODR  = (1 << 5) ;
	while(1){
				TickType_t waitTicks = (pdMS_TO_TICKS(100));
   if(xQueueReceive(xPeriodQueue, &receivedQueue, waitTicks) == pdPASS){ /*Es el & pa que envie el inicio del struct */
			if(receivedQueue) contador ^= 1;
	 }
			if (contador == 1){
					xSemaphoreTake(semaphoreA, portMAX_DELAY);  //por 3 segundos 
					GPIOA ->ODR  = (1 << 5) ;
					vTaskDelay(pdMS_TO_TICKS(3000));
					GPIOA ->ODR  = (0 << 5) ;
					xSemaphoreGive(semaphoreB);
			}
			else {
						GPIOA ->ODR  = (7 << 5) ;
						vTaskDelay(pdMS_TO_TICKS(250));
						GPIOA ->ODR  = (0 << 5) ;}
			}
		}


void vTaskB(void *pvParameters){
(void)pvParameters;
	 uint32_t receivedQueue;
	uint32_t contador = 1;
	GPIOA ->ODR  = (1 << 6) ;
	while(1){
				TickType_t waitTicks = (pdMS_TO_TICKS(100));
   if(xQueueReceive(xPeriodQueue, &receivedQueue, waitTicks) == pdPASS){ /*Es el & pa que envie el inicio del struct */
			if(receivedQueue) contador ^= 1;
	 }
			if (contador == 1){
					xSemaphoreTake(semaphoreB, portMAX_DELAY);  //por 3 segundos 
					GPIOA ->ODR  = (1 << 6) ;
					vTaskDelay(pdMS_TO_TICKS(3000));
					GPIOA ->ODR  = (0 << 6) ;
					xSemaphoreGive(semaphoreC);
			}
			else {
						GPIOA ->ODR  = (7 << 5) ;
						vTaskDelay(pdMS_TO_TICKS(250));
						GPIOA ->ODR  = (0 << 5) ;}
			}
			}

void vTaskC(void *pvParameters){
(void)pvParameters;
	 uint32_t receivedQueue;
	uint32_t contador = 1;
	GPIOA ->ODR  = (1 << 6) ;
	while(1){
				TickType_t waitTicks = (pdMS_TO_TICKS(100));
   if(xQueueReceive(xPeriodQueue, &receivedQueue, waitTicks) == pdPASS){ /*Es el & pa que envie el inicio del struct */
			if(receivedQueue) contador ^= 1;
	 }
			if (contador == 1){
					xSemaphoreTake(semaphoreC, portMAX_DELAY);
					for(uint8_t i = 0; i < 5; i ++) { //por 2 segundos 
						GPIOA ->ODR  ^= (1 << 7) ;
						vTaskDelay(pdMS_TO_TICKS(250));}
				xSemaphoreGive(semaphoreA);
			}
			else {
					GPIOA ->ODR  = (7 << 5) ;
						vTaskDelay(pdMS_TO_TICKS(250));
						GPIOA ->ODR  = (0 << 5) ;}
			}
	}

/*Funciones*/
void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (7 << 0);
}

void confGPIO(void){
	// Comfiguramos PA5, PA6, PA7 como salida PP
    GPIOA->MODER |= (0x15 << 10); /* (15 << 0) */
    //GPIOA->MODER |= (0x15 << 10); /* (15 << 0) */
    //LED ROJO PA5 1 <10 //LED VERDE PA6 1< 12  //LED AMARIL PA7 1< 14
    GPIOA->OSPEEDR |= (0xF << 10); //ALTA VELOCIDAD
}