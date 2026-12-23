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

void Graphics_RLC_Init(NewtonInterpolator *interp);
void Graphics_RLC_Render(float time_eval, float value_eval);
void Graphics_RLC_SetSamplingPoints(size_t num_points);
void Graphics_DrawLine(int x0, int y0, int x1, int y1, uint16_t color);
void Graphics_DrawPoint(int x, int y, uint16_t color);

#endif // GRAPHICS_RLC_H
