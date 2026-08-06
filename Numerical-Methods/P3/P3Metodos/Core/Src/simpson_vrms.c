/**
 * @file simpson_vrms.c
 * @brief Implementación de cálculo V_RMS con Simpson 1/3
 */

#include "simpson_vrms.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

float voltaje_rms_funcion(float t, const vrms_parametros_t *params) {
    if (!params) {
        return 0.0f;
    }

    return params->amplitude * sinf(params->omega * t + params->phi);
}

float voltaje_rms_cuadrado(float t, const vrms_parametros_t *params) {
    float v = voltaje_rms_funcion(t, params);
    return v * v;
}

float simpson_vrms(float (*f)(float, const vrms_parametros_t *), float a, float b, uint32_t n, const vrms_parametros_t *params) {
    if (n < 2) n = 2;
    if (n % 2 != 0) n++;
    float h = (b - a) / (float)n;
    float suma_impar = 0.0f;
    float suma_par = 0.0f;
    for (uint32_t i = 1; i < n; i += 2) {
        float x = a + i * h;
        suma_impar += f(x, params);
    }
    for (uint32_t i = 2; i < n; i += 2) {
        float x = a + i * h;
        suma_par += f(x, params);
    }
    float integral = (h / 3.0f) * (f(a, params) + 4.0f * suma_impar + 2.0f * suma_par + f(b, params));
    return integral;
}

vrms_resultado_t calcular_vrms(float amplitude, float t0, float tf, uint32_t n_intervalos) {
    vrms_resultado_t resultado = {0};
    vrms_parametros_t params = {
        .amplitude = amplitude,
        .omega = VRMS_OMEGA_FIXED,
        .phi = VRMS_PHI_FIXED,
    };
    float integral_v2 = simpson_vrms(voltaje_rms_cuadrado, t0, tf, n_intervalos, &params);
    float periodo = tf - t0;
    if (periodo > 0.0f) resultado.vrms = sqrtf((1.0f / periodo) * integral_v2);
    resultado.integral_v2 = integral_v2;
    resultado.periodo = periodo;
    resultado.intervalos = n_intervalos;
    return resultado;
}
