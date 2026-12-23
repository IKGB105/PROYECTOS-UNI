#ifndef COMUSART_H
#define COMUSART_H

#include <stm32f446xx.h>
//typedef unsigned char uint8_t;

extern void USART_Sendchar(uint8_t);
extern uint8_t USART_Receivechar(void);
extern void USART_SendString(char*);
extern void USART_Count();
extern void USART_New_Line(char*);
#endif