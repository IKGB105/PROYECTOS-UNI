#ifndef COMUSART_H
#define COMUSART_H

#include <stm32f446xx.h>
//typedef unsigned char uint8_t;
#define CMD_START 0xA1 //  slave (start counter).
#define CMD_FINISH 0xB1 // master (counter done).

extern void USART_Sendchar(uint8_t);
extern uint8_t USART_Receivechar(void);
extern void USART_SendString(char*);
extern void USART_Count();
extern void USART_New_Line(char*);
// SPI 
extern uint8_t SPI_Send_Data(uint8_t);
extern void SPI_Command(void);
#endif