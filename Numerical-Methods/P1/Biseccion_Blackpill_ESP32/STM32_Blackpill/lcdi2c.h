#ifndef LCDI2C_H
#define LCDI2C_H
#include "I2C.h"

// Pines del PCF8574 (expansor I2C)
#define LCD_BACKLIGHT 	0x08
#define ENABLE_BIT	  	0x04
#define READ_WRITE_BIT 	0x02
#define REGISTER_SELECT 0x01

// Comandos de inicialización LCD
#define INTERFACE_8B 			0x30
#define INTERFACE_4B 			0x20
#define FUN_SET_4B 				0x28
#define DISLAY_OFF 				0x08
#define CLEAR_DISPLAY 		0x01
#define RET_HOME 					0x02
#define ENTRY_MODE 				0x06
#define COMBINADO_FUNSET 	0x0C

// Funciones públicas
extern void Lcd_Init(void);
extern void Lcd_Clear(void);
extern void Lcd_Return_Home(void);
extern void Lcd_Send_Char(char c);
extern void Lcd_Send_String(const char *str);
extern void Lcd_SetCursor(uint8_t row, uint8_t col);
extern void delay_ms(uint32_t ms);

#endif // LCDI2C_H
