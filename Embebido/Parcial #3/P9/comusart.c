#include <stm32f446xx.h>
#include "comusart.h"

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
