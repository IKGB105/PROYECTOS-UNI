#ifndef CONF_H
#define CONF_H
#include <stm32f446xx.h>
extern void config(void);
extern void confRCC(void);
extern void confGPIO(void);
extern void confUSART(void);
extern void confALL();
#endif
