#include <stm32f446xx.h>
#include "comusart.h"

#define CMD_START 0xA1
#define CMD_FINISH 0xB1

// ========== USART2 Functions (PuTTY/USB) ==========

void USART2_Sendchar(uint8_t ch){
    while(!(USART2->SR & USART_SR_TXE));
    USART2->DR = ch;
    while(!(USART2->SR & USART_SR_TC));
}

uint8_t USART2_Receivechar(void){
    while(!(USART2->SR & USART_SR_RXNE));
    return (uint8_t)USART2->DR;
}

void USART2_SendString(char* str){
    while(*str){
        USART2_Sendchar(*str++);
    }
}

void USART2_New_Line(char* str){
    USART2_SendString(str);
    USART2_SendString("\n");
    USART2_Sendchar(13);
}

uint8_t USART2_Available(void){
    return (USART2->SR & USART_SR_RXNE) ? 1 : 0;
}

// ========== USART1 Functions (NodeMCU) ==========

void USART1_Sendchar(uint8_t ch){
    while(!(USART1->SR & USART_SR_TXE));
    USART1->DR = ch;
    while(!(USART1->SR & USART_SR_TC));
}

uint8_t USART1_Receivechar(void){
    while(!(USART1->SR & USART_SR_RXNE));
    return (uint8_t)USART1->DR;
}

void USART1_SendString(char* str){
    while(*str){
        USART1_Sendchar(*str++);
    }
}

void USART1_New_Line(char* str){
    USART1_SendString(str);
    USART1_SendString("\n");
    USART1_Sendchar(13);
}

uint8_t USART1_Available(void){
    return (USART1->SR & USART_SR_RXNE) ? 1 : 0;
}

// ========== Legacy Functions (Mantienen compatibilidad con USART2) ==========

void USART_Sendchar(uint8_t ch){
    USART2_Sendchar(ch);
}

uint8_t USART_Receivechar(void){
    return USART2_Receivechar();
}

void USART_SendString(char* str){
    USART2_SendString(str);
}

void USART_New_Line(char* str){
    USART2_New_Line(str);
}

void USART_Count(){
    USART2_New_Line("Iniciando Cuenta:");
    for(int i = 0; i < 10; i++){
        USART2_Sendchar(i + 48);
        USART2_New_Line("");
    }
    USART2_New_Line("Cuenta Terminada:");
}

// ========== SPI Functions ==========

uint8_t SPI_Send_Data(uint8_t dataTX){
    while(!(SPI1->SR & SPI_SR_TXE));
    SPI1->DR = dataTX;
    SPI1->DR = dataTX;
    while(!(SPI1->SR & SPI_SR_RXNE));
    uint8_t dataRX=SPI1->DR;
    while((SPI1->SR & SPI_SR_BSY));
    return dataRX;
}

void SPI_Command(){
    if(SPI1->SR & SPI_SR_RXNE){
        uint8_t comando = SPI1->DR;
        
        if(comando == CMD_START) {
            GPIOC->BSRR |= (1<<(13+16));
            USART_Count();
            while(!(SPI1 ->SR & SPI_SR_RXNE));
            SPI1->DR = CMD_FINISH;
        }
        else if(comando == CMD_FINISH) {
            GPIOC->BSRR = (1<<13);
        }
    }
}