/* ralston_stm32.c - Ralston RK2 implementation */
#include "ralston_stm32.h"
#include <stdlib.h>

#define RALSTON_COEF_K2_T 0.75f
#define RALSTON_COEF_K2_Y 0.75f
#define RALSTON_PESO_K1 0.33333f
#define RALSTON_PESO_K2 0.66667f

ralston_paso_stm32_t ralston_stm32_paso(ralston_ode_func_stm32_t f, float t, float y, float h, void *params) {
    ralston_paso_stm32_t resultado = {0};
    float k1 = f(t, y, params);
    float t_k2 = t + RALSTON_COEF_K2_T * h;
    float y_k2 = y + RALSTON_COEF_K2_Y * h * k1;
    float k2 = f(t_k2, y_k2, params);
    resultado.y_nuevo = y + h * (RALSTON_PESO_K1 * k1 + RALSTON_PESO_K2 * k2);
    resultado.error = fabsf(h * h * (k2 - k1) / 12.0f);
    return resultado;
}

resultado_integracion_t ralston_stm32_resolver(ralston_ode_func_stm32_t f, float t0, float y0, float t_final, float h, void *params, float *buffer_y, uint32_t max_buffer) {
    resultado_integracion_t resultado = { .t_final = t0, .y_final = y0, .pasos = 0, .error_max = 0.0f };
    if (!f || h == 0.0f) return resultado;
    float t = t0; float y = y0; uint32_t buffer_idx = 0; if (buffer_y && max_buffer>0) buffer_y[buffer_idx++]=y0;
    float h_signo = (t_final >= t0) ? fabsf(h) : -fabsf(h);
    uint32_t max_pasos = 10000;
    while (resultado.pasos < max_pasos) {
        if (h_signo > 0) { if (t >= t_final - 1e-8f) break; } else { if (t <= t_final + 1e-8f) break; }
        float h_adj = h_signo;
        if (h_signo > 0) { if (t + h_adj > t_final) h_adj = t_final - t; } else { if (t + h_adj < t_final) h_adj = t_final - t; }
        ralston_paso_stm32_t paso = ralston_stm32_paso(f, t, y, h_adj, params);
        t += h_adj; y = paso.y_nuevo; resultado.pasos++;
        if (paso.error > resultado.error_max) resultado.error_max = paso.error;
        if (buffer_y && buffer_idx < max_buffer) buffer_y[buffer_idx++]=y;
    }
    resultado.t_final = t; resultado.y_final = y; return resultado;
}

float ralston_stm32_ode_rl(float t, float i, void *params) { (void)t; if (!params) return 0.0f; parametros_circuito_t *p = (parametros_circuito_t*)params; float v_fuente = p->V * sinf(p->w * (t + p->t_offset)); float di_dt = (v_fuente - p->R * i) / p->L; return di_dt; }

float ralston_stm32_ode_rc(float t, float v, void *params) { (void)t; if (!params) return 0.0f; parametros_circuito_t *p = (parametros_circuito_t*)params; float v_fuente = p->V * sinf(p->w * (t + p->t_offset)); float tau = p->R * p->L; float dv_dt = (v_fuente - v) / tau; return dv_dt; }

float ralston_stm32_ode_pendulo(float t, float theta, void *params) { (void)t; (void)params; float g=9.81f; float L=1.0f; float aceleracion = -(g/L)*sinf(theta); return aceleracion; }

uint8_t ralston_stm32_validar(float h, float t_final) { if (h==0.0f) return 1; if (t_final==0.0f) return 1; if (fabsf(h) > fabsf(t_final)) return 1; return 0; }
