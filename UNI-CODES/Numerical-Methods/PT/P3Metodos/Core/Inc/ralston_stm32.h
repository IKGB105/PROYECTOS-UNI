/* ralston_stm32.h - Ralston RK2 for STM32 */
#ifndef RALSTON_STM32_H
#define RALSTON_STM32_H

#include <stdint.h>
#include <math.h>

typedef float (*ralston_ode_func_stm32_t)(float t, float y, void *params);

typedef struct { float y_nuevo; float error; } ralston_paso_stm32_t;

typedef struct { float t_final; float y_final; uint32_t pasos; float error_max; } resultado_integracion_t;

typedef struct { float R; float L; float V; float w; float t_offset; } parametros_circuito_t;

ralston_paso_stm32_t ralston_stm32_paso(ralston_ode_func_stm32_t f, float t, float y, float h, void *params);
resultado_integracion_t ralston_stm32_resolver(ralston_ode_func_stm32_t f, float t0, float y0, float t_final, float h, void *params, float *buffer_y, uint32_t max_buffer);
float ralston_stm32_ode_rl(float t, float i, void *params);
float ralston_stm32_ode_rc(float t, float v, void *params);
float ralston_stm32_ode_pendulo(float t, float theta, void *params);
uint8_t ralston_stm32_validar(float h, float t_final);

#endif // RALSTON_STM32_H
