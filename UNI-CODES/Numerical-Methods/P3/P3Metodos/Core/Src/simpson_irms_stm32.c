/* simpson_irms_stm32.c - Simpson Irms implementation */
#include "simpson_irms_stm32.h"
#include <stdlib.h>

float simpson_corriente(float t, const parametros_corriente_t *params) {
    return params->Ipico * sinf(params->w * t + params->phi);
}

float simpson_corriente_cuadrada(float t, const parametros_corriente_t *params) {
    float i = simpson_corriente(t, params);
    return i * i;
}

float simpson_get_periodo(const parametros_corriente_t *params) {
    return 2.0f * M_PI / params->w;
}

uint8_t simpson_validar_parametros(parametros_corriente_t *params, uint32_t *n) {
    uint8_t ajustes = 0;
    if (params->Ipico <= 0.0f) { params->Ipico = 1.0f; ajustes++; }
    if (params->w <= 0.0f) { params->w = 2.0f * M_PI * 50.0f; ajustes++; }
    if (*n > 64) { *n = 64; ajustes++; }
    if (*n < 2) { *n = 2; ajustes++; }
    if (*n % 2 != 0) { (*n)++; ajustes++; }
    return ajustes;
}

float simpson_1_3(float (*f)(float, const parametros_corriente_t *), float a, float b, uint32_t n, const parametros_corriente_t *params) {
    if (n % 2 != 0) n++;
    if (n > 64) n = 64;
    if (n < 2) n = 2;
    float h = (b - a) / n;
    float h_3 = h / 3.0f;
    float suma = f(a, params) + f(b, params);
    for (uint32_t i = 1; i < n; i += 2) {
        float x = a + i * h;
        suma += 4.0f * f(x, params);
    }
    for (uint32_t i = 2; i < n; i += 2) {
        float x = a + i * h;
        suma += 2.0f * f(x, params);
    }
    return h_3 * suma;
}

resultado_simpson_t simpson_calcular_Irms(const parametros_corriente_t *params, uint32_t n) {
    resultado_simpson_t resultado = {0};
    parametros_corriente_t params_val = *params;
    uint32_t n_valid = n;
    simpson_validar_parametros(&params_val, &n_valid);
    float T = simpson_get_periodo(&params_val);
    float integral = simpson_1_3(simpson_corriente_cuadrada, 0.0f, T, n_valid, &params_val);
    resultado.Irms = sqrtf(integral / T);
    resultado.Irms_teorico = params_val.Ipico / sqrtf(2.0f);
    resultado.error_relativo = fabsf(resultado.Irms_teorico - resultado.Irms) / resultado.Irms_teorico * 100.0f;
    resultado.iteraciones = n_valid;
    return resultado;
}
