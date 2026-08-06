#include <stm32f446xx.h>
#include "comusart.h"

#define CMD_START 0xA1 //  slave (start counter).
#define CMD_FINISH 0xB1 // master (counter done).

void USART_Sendchar(uint8_t ch){
    /* Wait until buffer is empty */
    while(!(USART2->SR & USART_SR_TXE));
    USART2->DR = ch; /* Esperamos a que se haya hecho una transmision completa*/
    while(!(USART2->SR & USART_SR_TC));
}
uint8_t USART_Receivechar(void){
   /* Wait until data is available */
    while(!(USART2->SR & USART_SR_RXNE));
    return (uint8_t)USART2->DR;

}
void USART_SendString(char* str){
    while(*str){
        USART_Sendchar(*str++);
    }
}

void USART_Count(){
		USART_New_Line("Iniciando Cuenta:");
		for(int i = 0; i < 10; i++){
			USART_Sendchar(i + 48); //Mandar numero desde 0 - 9
			USART_New_Line("");
		}
	USART_New_Line("Cuenta Terminada:");
}

void USART_New_Line(char* str){
	USART_SendString(str);
	USART_SendString("\n");
	USART_Sendchar(13);
}	
	
// FUNCIONES DE SPI 

// ENVIA COMANDO 	
uint8_t SPI_Send_Data(uint8_t dataTX){
	while(!(SPI1->SR & SPI_SR_TXE));
	SPI1->DR = dataTX;
	SPI1->DR = dataTX;
	while(!(SPI1->SR & SPI_SR_RXNE));
	uint8_t dataRX=SPI1->DR;
	while((SPI1->SR & SPI_SR_BSY));
	return dataRX;
}

	
// ESCLAVO - Solo responde a comandos del master
void SPI_Command(){
    if(SPI1->SR & SPI_SR_RXNE){
        uint8_t comando = SPI1->DR;  // Recibe comando del master
        
        if(comando == CMD_START) {
            GPIOC->BSRR |= (1<<(13+16));  // LED ON
            USART_Count();
            while(!(SPI1 ->SR & SPI_SR_RXNE));
            // El master va a enviar otro byte para leer nuestra respuesta
            // Preparamos el dato ANTES de que el master lea
            SPI1->DR = CMD_FINISH;  // Escribimos nuestra respuesta
            
        }
        else if(comando == CMD_FINISH) {
            GPIOC->BSRR = (1<<13);  // LED OFF
        }
    }
}

	


