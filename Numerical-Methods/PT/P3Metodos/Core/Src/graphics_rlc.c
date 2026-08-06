/**
 * @file graphics_rlc.c
 * @brief Renderizado de gráficas RLC
 */

#include "graphics_rlc.h"
#include <math.h>
#include "puntos_rlc.h"

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================

static NewtonInterpolator *g_interp = NULL;
static float g_time_min = 0.00005f;   // 0.05 ms
static float g_time_max = 0.010f;    // 10 ms
static float g_volt_min = 0.0f;
static float g_volt_max = 5.5f;      // 5.5V
static size_t g_sampling_points = 20;  // Número de puntos de muestreo Newton (configurable, máx 25)

static void MapToScreen(float time, float voltage, int *px, int *py) {
    int box_x = 0;
    int box_y = 0;
    int box_w = 160;
    int box_h = 128;

    float norm_time = (time - g_time_min) / (g_time_max - g_time_min);
    float norm_volt = (voltage - g_volt_min) / (g_volt_max - g_volt_min);
    if (norm_time < 0) norm_time = 0;
    if (norm_time > 1) norm_time = 1;
    if (norm_volt < 0) norm_volt = 0;
    if (norm_volt > 1) norm_volt = 1;
    *px = box_x + 2 + (int)(norm_time * (box_w - 4));
    *py = box_y + (box_h - 2) - (int)(norm_volt * (box_h - 4));
    if (*px < box_x + 2) *px = box_x + 2;
    if (*px > box_x + box_w - 2) *px = box_x + box_w - 2;
    if (*py < box_y + 2) *py = box_y + 2;
    if (*py > box_y + box_h - 2) *py = box_y + box_h - 2;
}

static void DrawSmallDigit(int x, int y, int digit, uint16_t color) {
    switch (digit) {
        case 0:
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x, y+i, color);
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+4, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        case 1:
            for (int i = 0; i < 8; i++) ST7735_DrawPixel(x+3, y+i, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
        default:
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y, color);
            for (int i = 0; i < 5; i++) ST7735_DrawPixel(x+i, y+7, color);
            break;
    }
}

static void DrawSmallDigit180(int x, int y, int digit, uint16_t color) {
    // simplified rotation version
    DrawSmallDigit(x - 4, y - 7, digit, color);
}

static void DrawSmallValueWithEquals180(int x, int y, float value, uint16_t color) {
    int int_part = (int)value;
    int dec_part = (int)((value - int_part) * 100);
    if (int_part > 9) int_part = 9;
    if (dec_part > 99) dec_part = 99;
    int d2 = dec_part % 10;
    int d1 = dec_part / 10;
    DrawSmallDigit180(x - 18, y, d2, color);
    DrawSmallDigit180(x - 12, y, d1, color);
    ST7735_DrawPixel(x - 6, y - 5, color);
    DrawSmallDigit180(x - 4, y, int_part, color);
    ST7735_DrawPixel(x, y - 2, color);
    ST7735_DrawPixel(x + 1, y - 2, color);
    ST7735_DrawPixel(x, y - 5, color);
    ST7735_DrawPixel(x + 1, y - 5, color);
}

void Graphics_RLC_Init(NewtonInterpolator *interp) {
    g_interp = interp;
    if (interp) g_sampling_points = interp->num_points;
}

void Graphics_RLC_SetSamplingPoints(size_t num_points) {
    if (num_points < 1) num_points = 1;
    if (num_points > 25) num_points = 25;
    if (g_interp != NULL) {
        Newton_Init_Subsampled(g_interp, g_interp->original_num);
        g_sampling_points = num_points;
    }
}

static float LinearInterpolate(float t) {
    if (t <= t_puntos[0]) return v_puntos[0];
    if (t >= t_puntos[NUM_PUNTOS-1]) return v_puntos[NUM_PUNTOS-1];
    for (int i = 0; i < NUM_PUNTOS - 1; i++) {
        if (t >= t_puntos[i] && t <= t_puntos[i+1]) {
            float t0 = t_puntos[i];
            float t1 = t_puntos[i+1];
            float v0 = v_puntos[i];
            float v1 = v_puntos[i+1];
            float alpha = (t - t0) / (t1 - t0);
            return v0 + alpha * (v1 - v0);
        }
    }
    return v_puntos[NUM_PUNTOS-1];
}

void Graphics_DrawLine(int x0, int y0, int x1, int y1, uint16_t color) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;
    while (1) {
        ST7735_DrawPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx) { err += dx; y0 += sy; }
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
    int box_x = 0; int box_y = 0; int box_w = 160; int box_h = 128;
    for (int x = box_x; x < box_x + box_w; x++) {
        for (int y = box_y; y < box_y + box_h; y++) {
            ST7735_DrawPixel(x, y, 0x0000);
        }
    }
    Graphics_DrawLine(box_x, box_y, box_x + box_w - 1, box_y, 0x0000);
    Graphics_DrawLine(box_x, box_y + box_h - 1, box_x + box_w - 1, box_y + box_h - 1, 0x0000);
    Graphics_DrawLine(box_x, box_y, box_x, box_y + box_h - 1, 0x0000);
    Graphics_DrawLine(box_x + box_w - 1, box_y, box_x + box_w - 1, box_y + box_h - 1, 0x0000);

    int prev_px = -1, prev_py = -1;
    float step = (g_time_max - g_time_min) / (box_w - 4);
    for (int i = 0; i < (box_w - 4); i++) {
        float t = g_time_min + i * step;
        float v = LinearInterpolate(t);
        float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
        if (t_norm < 0) t_norm = 0; if (t_norm > 1) t_norm = 1;
        if (v_norm < 0) v_norm = 0; if (v_norm > 1) v_norm = 1;
        int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
        int py = box_y + 2 + (int)(v_norm * (box_h - 4));
        if (prev_px != -1) Graphics_DrawLine(prev_px, prev_py, px, py, 0x07E0);
        prev_px = px; prev_py = py;
    }

    prev_px = -1; prev_py = -1;
    for (int i = 0; i < (box_w - 4); i++) {
        float t = g_time_min + i * step;
        float v = Newton_Evaluate(g_interp, t);
        if (v > 0) {
            float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
            float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
            if (v_norm < 0) v_norm = 0; if (v_norm > 1) v_norm = 1;
            int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
            int py = box_y + 2 + (int)(v_norm * (box_h - 4));
            if (prev_px != -1) Graphics_DrawLine(prev_px, prev_py, px, py, 0xF81F);
            prev_px = px; prev_py = py;
        }
    }

    for (size_t i = 0; i < g_interp->num_points; i++) {
        float t = g_interp->t_values[i];
        float v = g_interp->y_values[i];
        float t_norm = (t - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v - g_volt_min) / (g_volt_max - g_volt_min);
        if (t_norm >= 0 && t_norm <= 1 && v_norm >= 0 && v_norm <= 1) {
            int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
            int py = box_y + 2 + (int)(v_norm * (box_h - 4));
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

    if (time_eval > 0) {
        float v_lineal = LinearInterpolate(time_eval);
        float v_newton = Newton_Evaluate(g_interp, time_eval);
        float error = (v_newton > 0) ? fabs(v_lineal - v_newton) : 0;
        float t_norm = (time_eval - g_time_min) / (g_time_max - g_time_min);
        float v_norm = (v_lineal - g_volt_min) / (g_volt_max - g_volt_min);
        if (t_norm < 0) t_norm = 0; if (t_norm > 1) t_norm = 1;
        if (v_norm < 0) v_norm = 0; if (v_norm > 1) v_norm = 1;
        int px = box_x + box_w - 2 - (int)(t_norm * (box_w - 4));
        int py = box_y + 2 + (int)(v_norm * (box_h - 4));
        for (int dx = -2; dx <= 2; dx++) for (int dy = -2; dy <= 2; dy++) ST7735_DrawPixel(px + dx, py + dy, 0xF800);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 2 + i, 0x07E0);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(33 + i, 2, 0x07E0);
        DrawSmallValueWithEquals180(25, 9, v_lineal, 0x07E0);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 22 + i, 0xF81F);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(37 - i, 22 + i, 0xF81F);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(33, 22 + i, 0xF81F);
        if (v_newton > 0) DrawSmallValueWithEquals180(25, 29, v_newton, 0xF81F);
    } else {
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 2 + i, 0x07E0);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(33 + i, 2, 0x07E0);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(37, 22 + i, 0xF81F);
        for (int i = 0; i < 5; i++) ST7735_DrawPixel(37 - i, 22 + i, 0xF81F);
        for (int i = 0; i < 9; i++) ST7735_DrawPixel(33, 22 + i, 0xF81F);
    }
}
