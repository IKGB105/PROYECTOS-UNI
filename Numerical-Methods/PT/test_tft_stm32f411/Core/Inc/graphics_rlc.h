/**
 * @file graphics_rlc.h
 * @brief Renderizado de gráficas RLC en pantalla TFT
 */

#ifndef GRAPHICS_RLC_H
#define GRAPHICS_RLC_H

#include <stdint.h>
#include "st7735.h"
#include "newton_interpolation.h"

// ============================================================================
// CONFIGURACIÓN HUD
// ============================================================================

#define SCREEN_WIDTH   ST7735_WIDTH    // 160
#define SCREEN_HEIGHT  ST7735_HEIGHT   // 128

#define GRAPH_WIDTH   80    // Ancho de la gráfica en píxeles
#define GRAPH_HEIGHT  60    // Alto de la gráfica en píxeles
#define GRAPH_X       (SCREEN_WIDTH - GRAPH_WIDTH - 5)   // Esquina superior derecha
#define GRAPH_Y       5

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

/**
 * Inicializa sistema de gráficas RLC
 * @param interp: interpolador de Newton inicializado
 */
void Graphics_RLC_Init(NewtonInterpolator *interp);

/**
 * Renderiza la gráfica RLC en el HUD
 * @param time_eval: punto evaluado (para marcar)
 * @param value_eval: valor en ese punto
 */
void Graphics_RLC_Render(float time_eval, float value_eval);

/**
 * Cambiar número de puntos de muestreo Newton
 * @param num_points: número de puntos (1-25)
 */
void Graphics_RLC_SetSamplingPoints(size_t num_points);

/**
 * Dibuja una línea en la pantalla
 */
void Graphics_DrawLine(int x0, int y0, int x1, int y1, uint16_t color);

/**
 * Dibuja un punto
 */
void Graphics_DrawPoint(int x, int y, uint16_t color);

#endif // GRAPHICS_RLC_H
