#ifndef CONF_H
#define CONF_H
#include <stm32f446xx.h>
extern void config(void);
extern void confRCC(void);
extern void confGPIO(void);
extern void confADC(void);
extern void confDMA(void);
extern void confALL();

#define ADC_BUFFER_SIZE 16;
volatile uint16_t adc_buffer[ADC_BUFFER_SIZE];


#endif
