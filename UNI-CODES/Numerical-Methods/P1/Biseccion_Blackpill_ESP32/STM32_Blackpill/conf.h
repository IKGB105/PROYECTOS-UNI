#ifndef CONF_H
#define CONF_H

#include <stm32f411xe.h>
#include <stdint.h>

// ===== CONFIGURACIONES DEL SISTEMA =====
void confRCC(void);
void confGPIO(void);
void confUSART(void);
void confI2C(void);
void confALL(void);

#endif
