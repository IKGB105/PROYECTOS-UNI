#ifndef CONF_H  
#define CONF_H

#include "stm32f4xx.h"
#include <string.h>

// Prototipos de funciones
extern void confRCC (void);  // Ejemplo de prototipo de funci?n
extern void confGPIO(void); 

extern void initLCD(void); 
extern void prenderEN(void);

extern void lcdClear(void);
extern void lcdCursorON(void);
extern void lcdCursorOFF(void);
extern void lcdBlinkON(void);
extern void lcdBlinkOFF(void);
extern void lcdScrollLeft (int);
extern void lcdScrollRight(int);

extern void lcdComando(uint8_t);
extern void lcdImprimir(char*);
 


extern void delay_ms();
#endif