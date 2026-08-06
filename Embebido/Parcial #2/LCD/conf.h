#ifndef CONF_H
#define CONF_H

#include <stm32f446xx.h>
#include <stdint.h>

// CLOCKS, GPIO & TIMERS
void confRCC(void);
void confGPIO(void);
void confTIM2(void);
void confTIM3(void);

// LCD 4-BIT FUNCTIONS
void initLCD(void);
void LCDCursor(uint8_t row, uint8_t col);
void LCDImprimir(char *message);
void LCD_ShowNumber(uint32_t number);

// LCD AUX
void LCDCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_Send4Bits(uint8_t data);
void EnablePulse(void);

// DELAY 
void delay_ms(uint32_t ms);

#endif
