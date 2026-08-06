/**
 * @file simpson_vrms.h
 * @brief Cálculo de V_RMS con Simpson 1/3 para STM32F411
 */

#ifndef SIMPSON_VRMS_H
#define SIMPSON_VRMS_H

#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define VRMS_OMEGA_FIXED 1.8708f
#define VRMS_PHI_FIXED   0.0f
#define VRMS_DEFAULT_SEGMENTS 64U

typedef struct {
    float amplitude;
    float omega;
    float phi;
} vrms_parametros_t;

typedef struct {
    float vrms;
    float integral_v2;
    float periodo;
    uint32_t intervalos;
} vrms_resultado_t;

float voltaje_rms_funcion(float t, const vrms_parametros_t *params);
float voltaje_rms_cuadrado(float t, const vrms_parametros_t *params);
float simpson_vrms(float (*f)(float, const vrms_parametros_t *), float a, float b, uint32_t n, const vrms_parametros_t *params);
vrms_resultado_t calcular_vrms(float amplitude, float t0, float tf, uint32_t n_intervalos);

#endif // SIMPSON_VRMS_H
