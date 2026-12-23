#ifndef CONF_H
#define CONF_H

#include <stm32f446xx.h>
// Prototipado de funciones
extern void confRCC (void);
extern void confGPIO(void);
extern void confADC(void);
extern void confDAC(void);
extern void confTIM3(void);
extern void confNVIC(void);
extern void confALL(void);


#endif
