/**
 * @file newton_interpolation.h
 * @brief Interpolación de Newton para función de transferencia RLC
 */

#ifndef NEWTON_INTERPOLATION_H
#define NEWTON_INTERPOLATION_H

#include <stdint.h>
#include <stddef.h>

// ============================================================================
// TIPOS
// ============================================================================

typedef struct {
    float *t_values;          // Tiempos de los puntos seleccionados (subsampled)
    float *y_values;          // Valores de los puntos seleccionados
    float *divided_diff;      // Diferencias divididas
    size_t num_points;        // Número de puntos después del subsampling
    size_t original_num;      // Número total de puntos disponibles
    float *all_t_values;      // Todos los tiempos (para subsampling)
    float *all_y_values;      // Todos los valores (para subsampling)
} NewtonInterpolator;

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

/**
 * Inicializar interpolador de Newton con subsampling automático
 * @param interp: estructura interpolador
 * @param all_t_vals: array de TODOS los tiempos (100 puntos)
 * @param all_y_vals: array de TODOS los valores (100 puntos)
 * @param total_num: número total de puntos disponibles
 * @param sample_num: número de puntos a usar después del subsampling (ej: 19)
 */
void Newton_Init_Subsampled(NewtonInterpolator *interp, float *all_t_vals, float *all_y_vals, 
                            size_t total_num, size_t sample_num);

/**
 * Evaluar el polinomio de Newton en un punto
 * @param interp: interpolador
 * @param t: punto a evaluar
 * @return: valor interpolado
 */
float Newton_Evaluate(const NewtonInterpolator *interp, float t);

/**
 * Obtener la función de transferencia como string
 * @return: puntero a string con la función
 */
const char* Newton_GetTransferFunction(void);

#endif // NEWTON_INTERPOLATION_H
