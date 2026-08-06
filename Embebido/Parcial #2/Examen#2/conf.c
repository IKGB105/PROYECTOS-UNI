#include"conf.h"
#include <stdio.h>
#include <stm32f446xx.h>

#define LCD_RS 0
#define LCD_EN 1
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7
#define LCD_PORT GPIOB


void confRCC(void){
	/*Encendemos el clk en PA*/
	RCC->AHB1ENR |= (5 << 0);
	RCC->AHB1ENR |= (1 << 1); // GPIOB
	RCC-> APB2ENR |= (1 << 14);	
}

void confGPIO(void){
	// Comfiguramos PA5, PA6, como salida PP
  GPIOA->MODER |= (5  << 10); /* (15 << 0) */
	GPIOA->PUPDR |= (0xF << 10);
	GPIOA->OSPEEDR |= (0x03<<10);
	GPIOB->MODER &= ~(0xFFFF);
  GPIOB->MODER |=  (0x5555); // 01 para cada pin
	
	// Comfiguramos PC13, como entrada flotante 
	// Ya viene por default
}
	
 void confSYSCFG(void) {
	//Activamos la linea EXTI13 del PC13 
	SYSCFG -> EXTICR[3] |= (2 << 4);
	//	
	
}

void confEXTI(void) {
	//Activamos la linea de la EXTI13
	EXTI -> FTSR |= (1 << 13);
	EXTI -> IMR |= (1 << 13);
}


 void confNVIC(void) {
	NVIC_EnableIRQ(EXTI15_10_IRQn); 
	NVIC_SetPriority(EXTI15_10_IRQn , 1); 	 
 }
 
 // (16MHz) 
void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 1600; i++); // 
}


void EnablePulse(void) {
		GPIOB->ODR  |=	(1 << 1);	//		 (1 << LCD_EN);
    delay_ms(20);
    GPIOB->ODR  &=  ~(1 << 1);
}



void LCD_Send4Bits(uint8_t data) {
    // Clear D4?D7
    LCD_PORT->ODR &= ~((1 << 4) | (1 << 5) | (1 << 6) | (1 << 7));
    
    // Write new bits
    LCD_PORT->ODR |= ((data & 1) << 4);      
    LCD_PORT->ODR |= ((data & 2) << 4);      
    LCD_PORT->ODR |= ((data & 4) << 4);      // Bit 2 -> D6
    LCD_PORT->ODR |= ((data & 8) << 4);      // Bit 3 -> D7
    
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

