/**
 * @file newton_interpolation.c
 * @brief Implementación de interpolación de Newton
 */

#include "newton_interpolation.h"
#include <stdlib.h>
#include <math.h>

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================

static NewtonInterpolator global_interp = {0};

// ============================================================================
// FUNCIONES PRIVADAS
// ============================================================================

/**
 * Calcular diferencias divididas para Newton
 */
static void CalculateDividedDifferences(NewtonInterpolator *interp) {
    size_t n = interp->num_points;
    
    // Primera columna: valores originales
    for (size_t i = 0; i < n; i++) {
        interp->divided_diff[i * n + 0] = interp->y_values[i];
    }
    
    // Columnas siguientes: diferencias divididas
    for (size_t j = 1; j < n; j++) {
        for (size_t i = 0; i < n - j; i++) {
            interp->divided_diff[i * n + j] = 
                (interp->divided_diff[(i + 1) * n + (j - 1)] - interp->divided_diff[i * n + (j - 1)]) /
                (interp->t_values[i + j] - interp->t_values[i]);
        }
    }
}

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

void Newton_Init(NewtonInterpolator *interp, float *t_vals, float *y_vals, size_t num) {
    interp->t_values = t_vals;
    interp->y_values = y_vals;
    interp->num_points = num;
    interp->original_num = num;
    interp->all_t_values = t_vals;
    interp->all_y_values = y_vals;
    
    // Asignar memoria para diferencias divididas
    interp->divided_diff = (float *)malloc(num * num * sizeof(float));
    
    // Calcular diferencias divididas
    CalculateDividedDifferences(interp);
}

/**
 * Inicializar interpolador de Newton CON SUBSAMPLING
 * Selecciona puntos distribuidos uniformemente del conjunto total
 */
void Newton_Init_Subsampled(NewtonInterpolator *interp, float *all_t_vals, float *all_y_vals, 
                            size_t total_num, size_t sample_num) {
    interp->all_t_values = all_t_vals;
    interp->all_y_values = all_y_vals;
    interp->original_num = total_num;
    
    // Calcular step para subsampling uniforme
    size_t step = (total_num > sample_num) ? (total_num / sample_num) : 1;
    
    // Seleccionar puntos distribuidos
    interp->num_points = 0;
    interp->t_values = (float *)malloc(total_num * sizeof(float));
    interp->y_values = (float *)malloc(total_num * sizeof(float));
    
    for (size_t i = 0; i < total_num; i += step) {
        interp->t_values[interp->num_points] = all_t_vals[i];
        interp->y_values[interp->num_points] = all_y_vals[i];
        interp->num_points++;
    }
    
    // Asegurar que incluir el último punto
    if (interp->t_values[interp->num_points - 1] != all_t_vals[total_num - 1]) {
        interp->t_values[interp->num_points] = all_t_vals[total_num - 1];
        interp->y_values[interp->num_points] = all_y_vals[total_num - 1];
        interp->num_points++;
    }
    
    // Asignar memoria para diferencias divididas
    interp->divided_diff = (float *)malloc(interp->num_points * interp->num_points * sizeof(float));
    
    // Calcular diferencias divididas
    CalculateDividedDifferences(interp);
}

float Newton_Evaluate(const NewtonInterpolator *interp, float t) {
    if (!interp || !interp->t_values || !interp->y_values || interp->num_points == 0) {
        return 0.0f;
    }
    
    // Validar que t está dentro del rango de puntos seleccionados
    if (t < interp->t_values[0] || t > interp->t_values[interp->num_points - 1]) {
        return 0.0f;
    }
    
    size_t n = interp->num_points;
    // Los coeficientes de Newton están en la DIAGONAL
    // divided_diff[i*n + i] = f[x0,x1,...,xi]
    float result = interp->divided_diff[0 * n + 0];  // f[x0]
    float prod = 1.0f;
    
    for (size_t i = 1; i < n; i++) {
        prod *= (t - interp->t_values[i - 1]);
        // Acceder a la diagonal: [i,i]
        result += interp->divided_diff[i * n + i] * prod;
    }
    
    return result;
}

const char* Newton_GetTransferFunction(void) {
    return "H(s) = V0*wn^2 / (s^2 + 2*zeta*wn*s + wn^2)";
}
