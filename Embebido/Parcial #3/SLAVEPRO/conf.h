
#ifndef CONF_H
#define CONF_H

#include <stm32f446xx.h>


#define CMD_START 0xA1 //  slave (start counter).
#define CMD_FINISH 0xB1 // master (counter done).

	extern void confRCC(void);
	extern void confGPIO(void);
	extern void confSPI(void);
	extern void confUSART(void);
	extern void confALL(void); // Todas las configuraciones 
	

#endif

