#include "conf.h"
#include <stdio.h>
#include <stm32f446xx.h>


#define LCD_RS 0
#define LCD_EN 1
#define LCD_D4 6
#define LCD_D5 7
#define LCD_D6 8
#define LCD_D7 9
#define LCD_PORT GPIOB

// (16MHz) 
void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 1800; i++); // 
}


void confRCC(void) {
    RCC->AHB1ENR |= (1 << 0); // GPIOA
    RCC->AHB1ENR |= (1 << 1); // GPIOB
   // Activar TIM2 y TIM3 en el bus APB1
		RCC->APB1ENR |= (1 << 0) | (1 << 1);  // TIM2EN = bit 0, TIM3EN = bit 1
}

void confGPIO(void) {
    // PA0 como entrada alternativa TIM2_CH1 (AF1)
    GPIOA->MODER  |= (2 << 0);  // AF mode 10 = Alternate Function mode
    GPIOA->AFR[0] |= (1 << 0);             // AF1 = TIM2_CH1
    // Activar Pull-Up en PA0 (botón hacia GND)
    GPIOA->PUPDR |=  (1 << 0); // 01 = Pull-Up
   
		// PB0–PB7 como salidas para LCD
		// No me deja si no limpio primero
    GPIOB->MODER &= ~(0xFFFFFF);
    GPIOB->MODER |=  (0x555555); // 01 para cada pin
}

void confTIM2(void) {

    TIM2->PSC = 0;       // Sin prescaler
    TIM2->ARR = 0xFFFF;  // Máximo conteo

    // Configurar canal 1 como entrada TI1
    TIM2->CCMR1 |=  (1 << 0); // CC1S = 01 ? entrada TI1

    // Detectar flanco de bajada (botón a GND)
    TIM2->CCER |= (1 << 1);   // Polaridad: flanco descendente
    TIM2->CCER |= (1 << 0);   // Habilitar captura

    // Modo de reloj externo 1, trigger = TI1FP1
    TIM2->SMCR |=  (7 << 0)    // SMS = 111 (External clock mode 1)
                 | (5 << 4);    // TS = 101 (TI1FP1)

    TIM2->CR1 |=  (1 << 0); // Encender TIM2
}

void confTIM3(void) {
    
    TIM3->PSC = 15999;  // 1 kHz
    TIM3->ARR = 999;    // 1 second
    TIM3->CNT = 0;
    TIM3->CR1 |= (1 << 0);
}


void EnablePulse(void) {
		GPIOB->ODR  |=	(1 << 1);	//		 (1 << LCD_EN);
    delay_ms(20);
    GPIOB->ODR  &=  ~(1 << 1);
}



void LCD_Send4Bits(uint8_t data) {
    // Clear D4–D7
    LCD_PORT->ODR &= ~((1 << 6) | (1 << 7) | (1 << 8) | (1 << 9));
     
    // Write new bits
    LCD_PORT->ODR |= ((data & 1) << 6);      
    LCD_PORT->ODR |= ((data & 2) << 6);      
    LCD_PORT->ODR |= ((data & 4) << 6);      // Bit 2 -> D6
    LCD_PORT->ODR |= ((data & 8) << 6);      // Bit 3 -> D7
    
    EnablePulse();
}

void LCD_SendCommand(uint8_t cmd) {
    GPIOB->ODR	&= ~(1 << 0); // RS = 0
    LCD_Send4Bits(cmd >> 4);
    LCD_Send4Bits(cmd & 0x0F);
    delay_ms(2);
}

void LCD_SendData(uint8_t data) {
    LCD_PORT->ODR |= (1 << LCD_RS); // RS = 1
    LCD_Send4Bits(data >> 4);
    LCD_Send4Bits(data & 0x0F);
}

void initLCD(void) {
    delay_ms(40);
    LCD_SendCommand(0x02); // 4-bit mode
    LCD_SendCommand(0x28); // 2 lines, 5x8
    LCD_SendCommand(0x0C); // Display ON
    LCD_SendCommand(0x06); // Entry mode
    LCD_SendCommand(0x01); // Clear
    delay_ms(2);
}

void LCD_Clear(void) {
    LCD_SendCommand(0x01);
    delay_ms(2);
}

void LCDCursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? 0x80 + col : 0xC0 + col;
    LCD_SendCommand(addr);
}

void LCDImprimir(char *message) {
    while (*message) LCD_SendData(*message++);
}

void LCD_ShowNumber(uint32_t num) {
    char buffer[12];
    sprintf(buffer, "%u", num);
    LCDImprimir(buffer);
}


