#ifndef COMUSART_H
#define COMUSART_H

#include <stm32f446xx.h>

#define CMD_START 0xA1
#define CMD_FINISH 0xB1

// ===== USART2 Functions (PuTTY/USB) =====
extern void USART2_Sendchar(uint8_t);
extern uint8_t USART2_Receivechar(void);
extern void USART2_SendString(char*);
extern void USART2_New_Line(char*);
extern uint8_t USART2_Available(void);

// ===== USART1 Functions (NodeMCU) =====
extern void USART1_Sendchar(uint8_t);
extern uint8_t USART1_Receivechar(void);
extern void USART1_SendString(char*);
extern void USART1_New_Line(char*);
extern uint8_t USART1_Available(void);

// ===== Legacy Functions (USART2) =====
extern void USART_Sendchar(uint8_t);
extern uint8_t USART_Receivechar(void);
extern void USART_SendString(char*);
extern void USART_Count();
extern void USART_New_Line(char*);

// ===== SPI Functions =====
extern uint8_t SPI_Send_Data(uint8_t);
extern void SPI_Command(void);

#endif