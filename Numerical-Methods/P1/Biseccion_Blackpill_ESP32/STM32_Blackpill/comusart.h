#ifndef COMUSART_H
#define COMUSART_H

#include <stm32f411xe.h>

// ===== FUNCIONES USART2 (UART Principal) =====
extern void USART2_Sendchar(uint8_t ch);
extern uint8_t USART2_Receivechar(void);
extern void USART2_SendString(char* str);
extern void USART2_New_Line(char* str);
extern uint8_t USART2_Available(void);

#endif
