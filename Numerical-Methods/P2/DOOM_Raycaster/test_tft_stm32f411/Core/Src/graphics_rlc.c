/**
 * @file graphics_rlc.c
 * @brief Renderizado de gráficas RLC
 */

#include "graphics_rlc.h"
#include <math.h>

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================

static NewtonInterpolator *g_interp = NULL;
static float g_time_min = 0.00005f;   // 0.05 ms
static float g_time_max = 0.010f;    // 10 ms
static float g_volt_min = 0.0f;
static float g_volt_max = 5.5f;      // 5.5V
static size_t g_sampling_points = 20;  // Número de puntos de muestreo Newton (configurable, máx 25)

// ============================================================================
// FUNCIONES PRIVADAS
// ============================================================================

/**
 * Convertir coordenadas gráfica a píxeles pantalla
 */
static void MapToScreen(float time, float voltage, int *px, int *py) {
    // PANTALLA COMPLETA (160x128)
    int box_x = 0;
    int box_y = 0;
    int box_w = 160;
    int box_h = 128;
    
    // Mapear tiempo y voltaje al rango de la gráfica
    float norm_time = (time - g_time_min) / (g_time_max - g_time_min);
    float norm_volt = (voltage - g_volt_min) / (g_volt_max - g_volt_min);
    
    // Clamp a [0, 1]
    if (norm_time < 0) norm_time = 0;
    if (norm_time > 1) norm_time = 1;
    if (norm_volt < 0) norm_volt = 0;
    if (norm_volt > 1) norm_volt = 1;
    
    // Convertir a píxeles (Y invertido: 0V abajo, 5.5V arriba)
    *px = box_x + 2 + (int)(norm_time * (box_w - 4));
    *py = box_y + (box_h - 2) - (int)(norm_volt * (box_h - 4));
    
    // Bounds checking
    if (*px < box_x + 2) *px = box_x + 2;
    if (*px > box_x + box_w - 2) *px = box_x + box_w - 2;
    if (*py < box_y + 2) *py = box_y + 2;
    if (*py > box_y + box_h - 2) *py = box_y + box_h - 2;
}

/**
 * Dibujar un pequeño número (1 dígito) usando puntos
 */
static void DrawSmallDigit(int x, int y, int digit, uint16_t color) {
    switch (digit) {
        case 0: // Rectángulo 0
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 1: // Línea vertical 1
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+3, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 2: // 2
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 3: // 3
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 4: // 4
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            break;
        case 5: // 5
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 6: // 6
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 7: // 7
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            break;
        case 8: // 8 completo
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 9: // 9
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+3, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
    }
}

/**
 * Dibujar dígito 0-9 ROTADO 180°
 */
static void DrawSmallDigit180(int x, int y, int digit, uint16_t color) {
    // Rotar 180° = invertir X e Y dentro del rango del dígito (5x8)
    switch (digit) {
        case 0: // Rectángulo 0
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 1: // Línea vertical 1
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-3, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 2: // 2
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 3: // 3
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 4: // 4
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            break;
        case 5: // 5
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 6: // 6
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 4; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 7: // 7
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            break;
        case 8: // 8 completo
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
        case 9: // 9
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y, color);
            for (int i = 0; i < 4; i++) ST7735_DrawPixel(x, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-3, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x-4, y-i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x-i, y-7, color);
            break;
    }
}

/**
 * Mostrar número pequeño X.XX con signo "=" ROTADO 180°
 */
static void DrawSmallValueWithEquals180(int x, int y, float value, uint16_t color) {
    int int_part = (int)value;
    int dec_part = (int)((value - int_part) * 100);
    
    if (int_part > 9) int_part = 9;
    if (dec_part > 99) dec_part = 99;
    
    // Decimales (derecha en rotación 180°)
    int d2 = dec_part % 10;
    int d1 = dec_part / 10;
    DrawSmallDigit180(x - 18, y, d2, color);
    DrawSmallDigit180(x - 12, y, d1, color);
    
    // Punto
    ST7735_DrawPixel(x - 6, y - 5, color);
    
    // Dígito entero
    DrawSmallDigit180(x - 4, y, int_part, color);
    
    // Dibujar "=" rotado (dos líneas horizontales)
    ST7735_DrawPixel(x, y - 2, color);
    ST7735_DrawPixel(x + 1, y - 2, color);
    ST7735_DrawPixel(x, y - 5, color);
    ST7735_DrawPixel(x + 1, y - 5, color);
}

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

void Graphics_RLC_Init(NewtonInterpolator *interp) {
    g_interp = interp;
    g_sampling_points = interp->num_points;  // Usar el número actual
}

/**
 * Cambiar número de puntos de muestreo Newton
 */
void Graphics_RLC_SetSamplingPoints(size_t num_points) {
    if (num_points < 1) num_points = 1;
    if (num_points > 25) num_points = 25;  // Máximo 25
    
    if (g_interp != NULL) {
        // Reinicializar con nuevo número de puntos
        Newton_Init_Subsampled(g_interp, g_interp->all_t_values, g_interp->all_y_values, 
                              g_interp->original_num, num_points);
        g_sampling_points = num_points;
    }
}

/**
 * Interpolación lineal entre los puntos RLC
 * Busca el intervalo [ti, ti+1] donde cae t y hace interpolación lineal
 */
static float LinearInterpolate(float t) {
    // Los datos están en puntos_rlc.h
    extern float t_puntos[100];
    extern float v_puntos[100];
    
    if (t <= t_puntos[0]) return v_puntos[0];
    if (t >= t_puntos[99]) return v_puntos[99];
    
    // Busca el intervalo
    for (int i = 0; i < 99; i++) {
        if (t >= t_puntos[i] && t <= t_puntos[i + 1]) {
            float t0 = t_puntos[i];
            float t1 = t_puntos[i + 1];
            float v0 = v_puntos[i];
            float v1 = v_puntos[i + 1];
            
            float alpha = (t - t0) / (t1 - t0);
            return v0 + alpha * (v1 - v0);
        }
    }
    return v_puntos[99];
}

void Graphics_DrawLine(int x0, int y0, int x1, int y1, uint16_t color) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int sx = (x1 > x0) ? 1 : -1;
    int sy = (y1 > y0) ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        ST7735_DrawPixel(x0, y0, color);
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void Graphics_DrawPoint(int x, int y, uint16_t color) {
    ST7735_DrawPixel(x, y, color);
    ST7735_DrawPixel(x + 1, y, color);
    ST7735_DrawPixel(x, y + 1, color);
    ST7735_DrawPixel(x + 1, y + 1, color);
}

void Graphics_RLC_Render(float time_eval, float value_eval) {
    if (!g_interp) return;
    
    // PANTALLA COMPLETA (160x128)
    int box_x = 0;
    int box_y = 0;
    int box_w = 160;
    int box_h = 128;
    
    // Dibujar fondo de la gráfica
    for (int x = box_x; x < box_x + box_w; x++) {
        for (int y = box_y; y < box_y + box_h; y++) {
            ST7735_DrawPixel(x, y, 0x0000);  // Negro
        }
    }
    
    // Dibujar bordes (caja alrededor)
    Graphics_DrawLine(box_x, box_y, box_x + box_w - 1, box_y, 0x0000);  // Superior
    Graphics_DrawLine(box_x, box_y + box_h - 1, box_x + box_w - 1, box_y + box_h - 1, 0x0000);  // Inferior
    Graphics_DrawLine(box_x, box_y, box_x, box_y + box_h - 1, 0x0000);  // Izquierda
    Graphics_DrawLine(box_x + box_w - 1, box_y, box_x + box_w - 1, box_y + box_h - 1, 0x0000);  // Derecha
    
    // ========== DIBUJAR CURVA LINEAL (VERDE) ==========
    int prev_px = -1, prev_py = -1;
    float step = (g_time_max - g_time_min) / (box_w - 4);
    
    for (int i = 0; i < (box_w - 4); i++) {
        float t = g_time_min + i * step;
        float v = LinearInterpolate(t);
        
        float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
        
        if (t_norm < 0) t_norm = 0;
        if (t_norm > 1) t_norm = 1;
        if (v_norm < 0) v_norm = 0;
        if (v_norm > 1) v_norm = 1;
        
        int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
        int py = box_y + 2 + (int)(v_norm * (box_h - 4));
        
        if (prev_px != -1) {
            Graphics_DrawLine(prev_px, prev_py, px, py, 0x07E0);  // Verde brillante
        }
        
        prev_px = px;
        prev_py = py;
    }
    
    // ========== DIBUJAR CURVA NEWTON (MAGENTA) ==========
    prev_px = -1;
    prev_py = -1;
    
    for (int i = 0; i < (box_w - 4); i++) {
        float t = g_time_min + i * step;
        float v = Newton_Evaluate(g_interp, t);
        
        if (v > 0) {  // Newton_Evaluate retorna 0 si está fuera de rango
            float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
            float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
            
            // Clamp para evitar picos
            if (v_norm < 0) v_norm = 0;
            if (v_norm > 1) v_norm = 1;
            
            int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
            int py = box_y + 2 + (int)(v_norm * (box_h - 4));
            
            if (prev_px != -1) {
                Graphics_DrawLine(prev_px, prev_py, px, py, 0xF81F);  // Magenta
            }
            
            prev_px = px;
            prev_py = py;
        }
    }
    
    // ========== DIBUJAR PUNTOS DE MUESTREO NEWTON (NARANJA) ==========
    for (size_t i = 0; i < g_interp->num_points; i++) {
        float t = g_interp->t_values[i];
        float v = g_interp->y_values[i];
        
        float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
        
        if (t_norm >= 0 && t_norm <= 1 && v_norm >= 0 && v_norm <= 1) {
            int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
            int py = box_y + 2 + (int)(v_norm * (box_h - 4));
            
            // Dibujar punto naranja más grande (3x3)
            ST7735_DrawPixel(px - 1, py - 1, 0xFCA0);
            ST7735_DrawPixel(px, py - 1, 0xFCA0);
            ST7735_DrawPixel(px + 1, py - 1, 0xFCA0);
            ST7735_DrawPixel(px - 1, py, 0xFCA0);
            ST7735_DrawPixel(px, py, 0xFCA0);
            ST7735_DrawPixel(px + 1, py, 0xFCA0);
            ST7735_DrawPixel(px - 1, py + 1, 0xFCA0);
            ST7735_DrawPixel(px, py + 1, 0xFCA0);
            ST7735_DrawPixel(px + 1, py + 1, 0xFCA0);
        }
    }
    
    // ========== MARCAR PUNTO EVALUADO (ROJO) Y MOSTRAR VALORES ==========
    // Siempre dibujar el panel (incluso sin punto evaluado)
    int panel_x = 0;      // Esquina superior izquierda
    int panel_y = 0;      // Esquina superior izquierda
    int panel_w = 65;
    int panel_h = 33;
    
    
    if (time_eval > 0) {
        float v_lineal = LinearInterpolate(time_eval);
        float v_newton = Newton_Evaluate(g_interp, time_eval);
        float error = (v_newton > 0) ? fabs(v_lineal - v_newton) : 0;
        
        float t_norm = (time_eval - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v_lineal - g_volt_min) / (g_volt_max - g_volt_min);
        
        if (t_norm < 0) t_norm = 0;
        if (t_norm > 1) t_norm = 1;
        if (v_norm < 0) v_norm = 0;
        if (v_norm > 1) v_norm = 1;
        
        // Punto rojo: usar MISMAS COORDENADAS que la recta verde
        int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
        int py = box_y + 2 + (int)(v_norm * (box_h - 4));
        
        // Dibujar punto rojo más grande (5x5)
        for (int dx = -2; dx <= 2; dx++) {
            for (int dy = -2; dy <= 2; dy++) {
                ST7735_DrawPixel(px + dx, py + dy, 0xF800);
            }
        }
        
        // ========== MOSTRAR VALORES - ROTADO 180° EN EL CENTRO, NÚMEROS EN BORDE IZQUIERDO ==========
        // L (Lineal/Verde): letra L ROTADA 180° - EN EL BORDE SUPERIOR
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 2 + i, 0x07E0);      // Línea vertical (derecha)
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(33 + i, 2, 0x07E0);    // Línea horizontal arriba
        DrawSmallValueWithEquals180(25, 9, v_lineal, 0x07E0);
        
        // N (Newton/Magenta): letra N ROTADA 180° - EN EL MEDIO
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 22 + i, 0xF81F);     // Línea vertical derecha
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(37 - i, 22 + i, 0xF81F); // Diagonal invertida
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(33, 22 + i, 0xF81F);     // Línea vertical izquierda
        if (v_newton > 0) {
            DrawSmallValueWithEquals180(25, 29, v_newton, 0xF81F);
        }
    } else {
        // Mostrar etiquetas L/N/E incluso sin punto evaluado - ROTADO 180° EN EL CENTRO, NÚMEROS EN BORDE
        // L en verde ROTADA 180° - EN EL BORDE SUPERIOR
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 2 + i, 0x07E0);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(33 + i, 2, 0x07E0);
        
        // N en magenta ROTADA 180° - EN EL MEDIO
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 22 + i, 0xF81F);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(37 - i, 22 + i, 0xF81F);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(33, 22 + i, 0xF81F);
    }
}
