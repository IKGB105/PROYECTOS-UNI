#include <stm32f411xe.h>
#include "comusart.h"

// ========== FUNCIONES USART2 ==========

void USART2_Sendchar(uint8_t ch) {
    // Esperar a que el registro de transmisión esté vacío
    while(!(USART1->SR & USART_SR_TXE));
    USART1->DR = ch;
    // Esperar a que se complete la transmisión
    while(!(USART1->SR & USART_SR_TC));
}

uint8_t USART2_Receivechar(void) {
    // Esperar a que haya datos disponibles
    while(!(USART1->SR & USART_SR_RXNE));
    return (uint8_t)USART1->DR;
}

void USART2_SendString(char* str) {
    while(*str) {
        USART2_Sendchar(*str++);
    }
}

void USART2_New_Line(char* str) {
    USART2_SendString(str);
    USART2_Sendchar('\r');  // Carriage return
    USART2_Sendchar('\n');  // Line feed
}

uint8_t USART2_Available(void) {
    return (USART1->SR & USART_SR_RXNE) ? 1 : 0;
}
