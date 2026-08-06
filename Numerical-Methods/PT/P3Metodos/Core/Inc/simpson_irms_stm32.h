/* simpson_irms_stm32.h - Simpson Irms for STM32 */
#ifndef SIMPSON_IRMS_STM32_H
#define SIMPSON_IRMS_STM32_H

#include <stdint.h>
#include <math.h>

typedef struct {
    float Ipico;
    float w;
    float phi;
} parametros_corriente_t;

typedef struct {
    float Irms;
    float Irms_teorico;
    float error_relativo;
    uint32_t iteraciones;
} resultado_simpson_t;

float simpson_corriente(float t, const parametros_corriente_t *params);
float simpson_corriente_cuadrada(float t, const parametros_corriente_t *params);
float simpson_1_3(float (*f)(float, const parametros_corriente_t *), float a, float b, uint32_t n, const parametros_corriente_t *params);
resultado_simpson_t simpson_calcular_Irms(const parametros_corriente_t *params, uint32_t n);
uint8_t simpson_validar_parametros(parametros_corriente_t *params, uint32_t *n);
float simpson_get_periodo(const parametros_corriente_t *params);

#endif // SIMPSON_IRMS_STM32_H
