/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "commander.h"
#include "st7735.h"
#include "uart_callbacks.h"
#include "simpson_vrms.h"
#include "ralston_stm32.h"
#include "newton_interpolation.h"
#include "extra_methods.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define FONT_W 5
#define FONT_H 7

#define SIMPSON_T0 0.0f
#define SIMPSON_TF (2.0f * M_PI)
#define SIMPSON_SEGMENTS VRMS_DEFAULT_SEGMENTS
#define SIMPSON_DISPLAY_W 160
#define SIMPSON_DISPLAY_H 128
#define SIMPSON_GRAPH_POINTS 64U

#define RLC_T0 0.0f
#define RLC_TF 50.0f
#define RLC_H 0.1f
#define RLC_MAX_SAMPLES 501U

typedef struct {
  float q;
  float dq;
} rlc_state_t;

static NewtonInterpolator g_newton_interp = {0};

static int format_float_fixed(char *out, size_t out_size, float value, uint8_t decimals);
static void tft_show_menu(void);
static void tft_show_error(const char *msg);
static void tft_show_simpson(float amplitude, const vrms_resultado_t *result);
static void tft_show_simpson_graph(float amplitude, const vrms_resultado_t *result);
static void tft_show_newton_graph(float t_query, float v_query, uint16_t npts);
static void tft_show_rlc_result(const rlc_state_t *final_state, uint32_t steps, float h, float tf, float y0);
static void tft_show_rlc_graph(const float *samples, uint32_t count, float min_q, float max_q, const rlc_state_t *final_state, uint32_t steps, float h, float tf, float y0);
static void sample_simpson_waveform(float amplitude, float *samples, uint32_t max_samples, uint32_t *sample_count, float *min_v, float *max_v);
static void sample_newton_waveform(float *samples, uint32_t max_samples, uint32_t *sample_count, float *min_v, float *max_v);
static void tft_show_bisection_result(const bisection_result_t *result, float a, float b);
static void tft_show_gauss_jordan_result(const gauss_jordan_result_t *result, float rhs_scale, const double matrix[GJ_N][GJ_N + 1], uint8_t has_custom_matrix);
static float rlc_acceleration(float t, float q);
static void solve_rlc_ralston(float t0, float tf, float h, rlc_state_t initial_state, float *samples, uint32_t max_samples, uint32_t *sample_count, rlc_state_t *final_state);
static void draw_graph_axes(void);
static void draw_line_fast(int x0, int y0, int x1, int y1, uint16_t color);
static void draw_graph_polyline(const float *samples, uint32_t count, float min_q, float max_q);

static void glyph_5x7(char ch, uint8_t out[5]) {
  #define SET_GLYPH(a, b, c, d, e) do { out[0] = (a); out[1] = (b); out[2] = (c); out[3] = (d); out[4] = (e); } while (0)
  switch (ch) {
    case '0': SET_GLYPH(0x3E, 0x51, 0x49, 0x45, 0x3E); break;
    case '1': SET_GLYPH(0x00, 0x42, 0x7F, 0x40, 0x00); break;
    case '2': SET_GLYPH(0x42, 0x61, 0x51, 0x49, 0x46); break;
    case '3': SET_GLYPH(0x21, 0x41, 0x45, 0x4B, 0x31); break;
    case '4': SET_GLYPH(0x18, 0x14, 0x12, 0x7F, 0x10); break;
    case '5': SET_GLYPH(0x27, 0x45, 0x45, 0x45, 0x39); break;
    case '6': SET_GLYPH(0x3C, 0x4A, 0x49, 0x49, 0x30); break;
    case '7': SET_GLYPH(0x01, 0x71, 0x09, 0x05, 0x03); break;
    case '8': SET_GLYPH(0x36, 0x49, 0x49, 0x49, 0x36); break;
    case '9': SET_GLYPH(0x06, 0x49, 0x49, 0x29, 0x1E); break;
    case 'A': SET_GLYPH(0x7E, 0x11, 0x11, 0x11, 0x7E); break;
    case 'B': SET_GLYPH(0x7F, 0x49, 0x49, 0x49, 0x36); break;
    case 'C': SET_GLYPH(0x3E, 0x41, 0x41, 0x41, 0x22); break;
    case 'D': SET_GLYPH(0x7F, 0x41, 0x41, 0x22, 0x1C); break;
    case 'E': SET_GLYPH(0x7F, 0x49, 0x49, 0x49, 0x41); break;
    case 'F': SET_GLYPH(0x7F, 0x09, 0x09, 0x09, 0x01); break;
    case 'G': SET_GLYPH(0x3E, 0x41, 0x49, 0x49, 0x7A); break;
    case 'H': SET_GLYPH(0x7F, 0x08, 0x08, 0x08, 0x7F); break;
    case 'I': SET_GLYPH(0x00, 0x41, 0x7F, 0x41, 0x00); break;
    case 'J': SET_GLYPH(0x20, 0x40, 0x41, 0x3F, 0x01); break;
    case 'K': SET_GLYPH(0x7F, 0x08, 0x14, 0x22, 0x41); break;
    case 'L': SET_GLYPH(0x7F, 0x40, 0x40, 0x40, 0x40); break;
    case 'M': SET_GLYPH(0x7F, 0x02, 0x0C, 0x02, 0x7F); break;
    case 'N': SET_GLYPH(0x7F, 0x04, 0x08, 0x10, 0x7F); break;
    case 'O': SET_GLYPH(0x3E, 0x41, 0x41, 0x41, 0x3E); break;
    case 'P': SET_GLYPH(0x7F, 0x09, 0x09, 0x09, 0x06); break;
    case 'Q': SET_GLYPH(0x3E, 0x41, 0x51, 0x21, 0x5E); break;
    case 'R': SET_GLYPH(0x7F, 0x09, 0x19, 0x29, 0x46); break;
    case 'S': SET_GLYPH(0x46, 0x49, 0x49, 0x49, 0x31); break;
    case 'T': SET_GLYPH(0x01, 0x01, 0x7F, 0x01, 0x01); break;
    case 'U': SET_GLYPH(0x3F, 0x40, 0x40, 0x40, 0x3F); break;
    case 'V': SET_GLYPH(0x1F, 0x20, 0x40, 0x20, 0x1F); break;
    case 'W': SET_GLYPH(0x3F, 0x40, 0x38, 0x40, 0x3F); break;
    case 'X': SET_GLYPH(0x63, 0x14, 0x08, 0x14, 0x63); break;
    case 'Y': SET_GLYPH(0x07, 0x08, 0x70, 0x08, 0x07); break;
    case 'Z': SET_GLYPH(0x61, 0x51, 0x49, 0x45, 0x43); break;
    case '.': SET_GLYPH(0x00, 0x60, 0x60, 0x00, 0x00); break;
    case '-': SET_GLYPH(0x08, 0x08, 0x08, 0x08, 0x08); break;
    case ':': SET_GLYPH(0x00, 0x36, 0x36, 0x00, 0x00); break;
    case '=': SET_GLYPH(0x14, 0x14, 0x14, 0x14, 0x14); break;
    case '/': SET_GLYPH(0x20, 0x10, 0x08, 0x04, 0x02); break;
    case '_': SET_GLYPH(0x40, 0x40, 0x40, 0x40, 0x40); break;
    case ' ': SET_GLYPH(0x00, 0x00, 0x00, 0x00, 0x00); break;
    default:  SET_GLYPH(0x7F, 0x41, 0x49, 0x41, 0x7F); break;
  }
  #undef SET_GLYPH
}

static void tft_draw_char(uint16_t x, uint16_t y, char ch, uint16_t fg, uint16_t bg) {
  uint8_t glyph[5];
  uint8_t col;
  uint8_t row;
  glyph_5x7(ch, glyph);

  for (col = 0; col < FONT_W; col++) {
    for (row = 0; row < FONT_H; row++) {
      uint16_t color = ((glyph[col] >> row) & 0x01U) ? fg : bg;
      ST7735_DrawPixel((int)(x + col), (int)(y + row), color);
    }
  }

  // Espacio entre caracteres
  for (row = 0; row < FONT_H; row++) {
    ST7735_DrawPixel((int)(x + FONT_W), (int)(y + row), bg);
  }
}

static void tft_draw_text(uint16_t x, uint16_t y, const char *text, uint16_t fg, uint16_t bg) {
  uint16_t cx = x;
  uint16_t cy = y;
  if (!text) return;

  while (*text) {
    if (*text == '\n') {
      cx = x;
      cy = (uint16_t)(cy + FONT_H + 2U);
    } else {
      tft_draw_char(cx, cy, *text, fg, bg);
      cx = (uint16_t)(cx + FONT_W + 1U);
    }
    text++;
  }
}

static void tft_show_menu(void) {
  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 METODOS", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, "MENU PRINCIPAL", COLOR_GREEN, COLOR_BLACK);
  tft_draw_text(6, 34, "1 SIMPSON VRMS", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 48, "2 RALSTON RLC", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 62, "3 NEWTON RLC", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 76, "4 BISECCION", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 90, "5 GAUSS-JORDAN", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 108, "SELEC: WEB UART", COLOR_CYAN, COLOR_BLACK);
}

static void tft_show_error(const char *msg) {
  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 RESULT", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 22, "STATUS:ERROR", COLOR_RED, COLOR_BLACK);
  tft_draw_text(6, 38, msg, COLOR_WHITE, COLOR_BLACK);
}

static void tft_show_simpson(float amplitude, const vrms_resultado_t *result) {
  char line[40];
  char amp_str[24];
  char vrms_str[24];
  char int_str[24];

  if (!result) return;

  format_float_fixed(amp_str, sizeof(amp_str), amplitude, 4);
  format_float_fixed(vrms_str, sizeof(vrms_str), result->vrms, 6);
  format_float_fixed(int_str, sizeof(int_str), result->integral_v2, 6);

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 RESULT", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, "METHOD:SIMPSON", COLOR_GREEN, COLOR_BLACK);

  snprintf(line, sizeof(line), "A:%s", amp_str);
  tft_draw_text(6, 34, line, COLOR_WHITE, COLOR_BLACK);

  tft_draw_text(6, 46, "W:1.8708", COLOR_WHITE, COLOR_BLACK);

  tft_draw_text(6, 58, "PHI:0.0000", COLOR_WHITE, COLOR_BLACK);

  snprintf(line, sizeof(line), "N:%u", (unsigned)SIMPSON_SEGMENTS);
  tft_draw_text(6, 70, line, COLOR_WHITE, COLOR_BLACK);

  snprintf(line, sizeof(line), "VRMS:%s", vrms_str);
  tft_draw_text(6, 84, line, COLOR_CYAN, COLOR_BLACK);

  snprintf(line, sizeof(line), "INT:%s", int_str);
  tft_draw_text(6, 96, line, COLOR_CYAN, COLOR_BLACK);
}

static void sample_simpson_waveform(float amplitude, float *samples, uint32_t max_samples, uint32_t *sample_count, float *min_v, float *max_v) {
  if (!samples || max_samples < 2U) {
    if (sample_count) *sample_count = 0;
    return;
  }

  for (uint32_t i = 0; i < max_samples; i++) {
    float t = SIMPSON_T0 + (SIMPSON_TF - SIMPSON_T0) * ((float)i / (float)(max_samples - 1U));
    float value = amplitude * sinf(VRMS_OMEGA_FIXED * t + VRMS_PHI_FIXED);
    samples[i] = value;
    if (i == 0U || value < *min_v) *min_v = value;
    if (i == 0U || value > *max_v) *max_v = value;
  }

  if (sample_count) *sample_count = max_samples;
}

static void tft_show_simpson_graph(float amplitude, const vrms_resultado_t *result) {
  float samples[SIMPSON_GRAPH_POINTS] = {0};
  float min_v = 0.0f;
  float max_v = 0.0f;
  uint32_t sample_count = 0;
  char line[40];
  char vrms_str[24];

  if (result) {
    format_float_fixed(vrms_str, sizeof(vrms_str), result->vrms, 6);
  }

  sample_simpson_waveform(amplitude, samples, SIMPSON_GRAPH_POINTS, &sample_count, &min_v, &max_v);

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "P3 SIMPSON GRAPH", COLOR_YELLOW, COLOR_BLACK);
  snprintf(line, sizeof(line), "A=%.4f", amplitude);
  tft_draw_text(6, 16, line, COLOR_GREEN, COLOR_BLACK);
  draw_graph_axes();
  draw_graph_polyline(samples, sample_count, min_v, max_v);
  if (result) {
    snprintf(line, sizeof(line), "VRMS:%s", vrms_str);
    tft_draw_text(6, 116, line, COLOR_CYAN, COLOR_BLACK);
  }
}

static void sample_newton_waveform(float *samples, uint32_t max_samples, uint32_t *sample_count, float *min_v, float *max_v) {
  if (!samples || max_samples < 2U || g_newton_interp.num_points == 0U) {
    if (sample_count) *sample_count = 0;
    return;
  }

  float start = g_newton_interp.t_values[0];
  float end = g_newton_interp.t_values[g_newton_interp.num_points - 1U];

  for (uint32_t i = 0; i < max_samples; i++) {
    float t = start + (end - start) * ((float)i / (float)(max_samples - 1U));
    float value = Newton_Evaluate(&g_newton_interp, t);
    samples[i] = value;
    if (i == 0U || value < *min_v) *min_v = value;
    if (i == 0U || value > *max_v) *max_v = value;
  }

  if (sample_count) *sample_count = max_samples;
}

static void tft_show_newton_graph(float t_query, float v_query, uint16_t npts) {
  float samples[SIMPSON_GRAPH_POINTS] = {0};
  float min_v = 0.0f;
  float max_v = 0.0f;
  uint32_t sample_count = 0;
  char line[40];

  sample_newton_waveform(samples, SIMPSON_GRAPH_POINTS, &sample_count, &min_v, &max_v);

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "P3 NEWTON", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 16, Newton_GetTransferFunction(), COLOR_GREEN, COLOR_BLACK);
  draw_graph_axes();
  draw_graph_polyline(samples, sample_count, min_v, max_v);
  snprintf(line, sizeof(line), "N:%u", (unsigned)npts);
  tft_draw_text(6, 116, line, COLOR_WHITE, COLOR_BLACK);
  snprintf(line, sizeof(line), "TQ:%.5f", t_query);
  tft_draw_text(60, 116, line, COLOR_WHITE, COLOR_BLACK);
  snprintf(line, sizeof(line), "V:%.4f", v_query);
  tft_draw_text(6, 106, line, COLOR_CYAN, COLOR_BLACK);
}

static void tft_show_bisection_result(const bisection_result_t *result, float a, float b) {
  char line[40];
  char value_str[24];

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 BISECCION", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, result && result->converged ? "CONVERGIO" : "SIN SOLUCION", result && result->converged ? COLOR_GREEN : COLOR_RED, COLOR_BLACK);

  if (!result) {
    return;
  }

  format_float_fixed(value_str, sizeof(value_str), (float)result->root, 6);
  snprintf(line, sizeof(line), "R:%s", value_str);
  tft_draw_text(6, 38, line, COLOR_WHITE, COLOR_BLACK);

  format_float_fixed(value_str, sizeof(value_str), (float)result->error_percent, 6);
  snprintf(line, sizeof(line), "EA:%s%%", value_str);
  tft_draw_text(6, 52, line, COLOR_CYAN, COLOR_BLACK);

  snprintf(line, sizeof(line), "N:%d", result->iterations);
  tft_draw_text(6, 66, line, COLOR_WHITE, COLOR_BLACK);

  snprintf(line, sizeof(line), "[%.2f,%.2f]", a, b);
  tft_draw_text(6, 80, line, COLOR_WHITE, COLOR_BLACK);
}

static void tft_show_gauss_jordan_result(const gauss_jordan_result_t *result, float rhs_scale, const double matrix[GJ_N][GJ_N + 1], uint8_t has_custom_matrix) {
  char line[40];
  char row_line[48];
  char value_str[24];

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 GAUSS-JORDAN", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, result && result->converged ? "SOLUCION" : "SISTEMA INDEFINIDO", result && result->converged ? COLOR_GREEN : COLOR_RED, COLOR_BLACK);
  tft_draw_text(100, 20, has_custom_matrix ? "M:USR" : "M:DEF", COLOR_CYAN, COLOR_BLACK);

  if (matrix) {
    for (uint32_t i = 0; i < 6U; i++) {
      char *cursor = row_line;
      size_t remaining = sizeof(row_line);
      int written = snprintf(cursor, remaining, "R%lu:", (unsigned long)i);
      if (written < 0 || (size_t)written >= remaining) {
        continue;
      }
      cursor += written;
      remaining -= (size_t)written;
      for (uint32_t j = 0; j < 7U; j++) {
        if (j > 0U) {
          written = snprintf(cursor, remaining, ",");
          if (written < 0 || (size_t)written >= remaining) {
            break;
          }
          cursor += written;
          remaining -= (size_t)written;
        }

        if (format_float_fixed(value_str, sizeof(value_str), (float)matrix[i][j], 0) != 0) {
          break;
        }

        written = snprintf(cursor, remaining, "%s", value_str);
        if (written < 0 || (size_t)written >= remaining) {
          break;
        }
        cursor += written;
        remaining -= (size_t)written;
      }
      tft_draw_text(6, (uint16_t)(34U + i * 12U), row_line, COLOR_WHITE, COLOR_BLACK);
    }
  }

  if (!result) {
    return;
  }

  for (uint32_t i = 0; i < 6U; i++) {
    if (format_float_fixed(value_str, sizeof(value_str), (float)result->currents[i], 4) != 0) {
      continue;
    }
    snprintf(line, sizeof(line), "I%lu=%s", (unsigned long)(i + 1U), value_str);
    tft_draw_text(88, (uint16_t)(34U + (i % 3U) * 12U), line, COLOR_CYAN, COLOR_BLACK);
  }

  if (format_float_fixed(value_str, sizeof(value_str), rhs_scale, 3) == 0) {
    snprintf(line, sizeof(line), "S=%s", value_str);
    tft_draw_text(100, 8, line, COLOR_CYAN, COLOR_BLACK);
  }
}

static void tft_show_rlc_result(const rlc_state_t *final_state, uint32_t steps, float h, float tf, float y0) {
  char line[40];
  char qf_str[24];

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 RALSTON", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, "RESULTADO", COLOR_GREEN, COLOR_BLACK);
  tft_draw_text(6, 34, "RLC TRANSITORIO", COLOR_WHITE, COLOR_BLACK);

  if (final_state) {
    format_float_fixed(qf_str, sizeof(qf_str), final_state->q, 6);
    snprintf(line, sizeof(line), "QF:%s", qf_str);
    tft_draw_text(6, 58, line, COLOR_CYAN, COLOR_BLACK);
  }

  snprintf(line, sizeof(line), "N:%lu", (unsigned long)steps);
  tft_draw_text(6, 72, line, COLOR_WHITE, COLOR_BLACK);

  snprintf(line, sizeof(line), "Y0:%.3f", y0);
  tft_draw_text(6, 86, line, COLOR_WHITE, COLOR_BLACK);
  snprintf(line, sizeof(line), "H:%.3f TF:%.1f", h, tf);
  tft_draw_text(6, 100, line, COLOR_WHITE, COLOR_BLACK);
}

static void draw_line_fast(int x0, int y0, int x1, int y1, uint16_t color) {
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;

  while (1) {
    ST7735_DrawPixel(x0, y0, color);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}

static void draw_graph_axes(void) {
  const int left = 14;
  const int top = 28;
  const int right = 154;
  const int bottom = 110;

  draw_line_fast(left, top, left, bottom, COLOR_WHITE);
  draw_line_fast(left, bottom, right, bottom, COLOR_WHITE);
  draw_line_fast(left, top, right, top, COLOR_DARKGRAY);
  draw_line_fast(right, top, right, bottom, COLOR_DARKGRAY);
}

static void draw_graph_polyline(const float *samples, uint32_t count, float min_q, float max_q) {
  if (!samples || count < 2) return;

  const int left = 14;
  const int top = 28;
  const int right = 154;
  const int bottom = 116;
  const int width = right - left;
  const int height = bottom - top;
  float range = max_q - min_q;
  if (range < 1e-6f) range = 1.0f;

  int prev_x = left;
  int prev_y = bottom - (int)(((samples[0] - min_q) / range) * (float)height);
  if (prev_y < top) prev_y = top;
  if (prev_y > bottom) prev_y = bottom;

  for (uint32_t i = 1; i < count; i++) {
    int x = left + (int)((float)width * ((float)i / (float)(count - 1)));
    int y = bottom - (int)(((samples[i] - min_q) / range) * (float)height);
    if (y < top) y = top;
    if (y > bottom) y = bottom;
    draw_line_fast(prev_x, prev_y, x, y, COLOR_CYAN);
    prev_x = x;
    prev_y = y;
  }
}

static float rlc_acceleration(float t, float q) {
  const float omega_sq = 3.5f;
  const float forcing_amp = 0.9354f;
  return -omega_sq * q + forcing_amp * sinf(2.0f * t);
}

static void solve_rlc_ralston(float t0, float tf, float h, rlc_state_t initial_state, float *samples, uint32_t max_samples, uint32_t *sample_count, rlc_state_t *final_state) {
  float t = t0;
  rlc_state_t state = initial_state;
  uint32_t idx = 0;

  if (samples && max_samples > 0) {
    samples[idx++] = state.q;
  }

  while (t < tf - 1e-7f) {
    float h_adj = h;
    if (t + h_adj > tf) {
      h_adj = tf - t;
    }

    float k1_q = state.dq;
    float k1_dq = rlc_acceleration(t, state.q);

    float q2 = state.q + 0.75f * h_adj * k1_q;
    float dq2 = state.dq + 0.75f * h_adj * k1_dq;
    float k2_q = dq2;
    float k2_dq = rlc_acceleration(t + 0.75f * h_adj, q2);

    state.q += h_adj * ((1.0f / 3.0f) * k1_q + (2.0f / 3.0f) * k2_q);
    state.dq += h_adj * ((1.0f / 3.0f) * k1_dq + (2.0f / 3.0f) * k2_dq);
    t += h_adj;

    if (samples && idx < max_samples) {
      samples[idx++] = state.q;
    }
  }

  if (sample_count) *sample_count = idx;
  if (final_state) *final_state = state;
}

static void tft_show_rlc_graph(const float *samples, uint32_t count, float min_q, float max_q, const rlc_state_t *final_state, uint32_t steps, float h, float tf, float y0) {
  char line[40];
  char qf_str[24];

    ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "P3 RLC RALSTON", COLOR_YELLOW, COLOR_BLACK);
  snprintf(line, sizeof(line), "H=%.3f T=0..%.1f", h, tf);
  tft_draw_text(6, 16, line, COLOR_GREEN, COLOR_BLACK);
  draw_graph_axes();
  draw_graph_polyline(samples, count, min_q, max_q);

  if (final_state) {
    format_float_fixed(qf_str, sizeof(qf_str), final_state->q, 6);
    snprintf(line, sizeof(line), "QF:%s", qf_str);
    tft_draw_text(6, 116, line, COLOR_WHITE, COLOR_BLACK);
  }

  snprintf(line, sizeof(line), "N:%lu", (unsigned long)steps);
  tft_draw_text(90, 116, line, COLOR_WHITE, COLOR_BLACK);
  snprintf(line, sizeof(line), "Y0:%.3f", y0);
  tft_draw_text(6, 106, line, COLOR_WHITE, COLOR_BLACK);
}

static int format_float_fixed(char *out, size_t out_size, float value, uint8_t decimals) {
  uint32_t scale = 1;
  uint8_t i;
  uint32_t int_part;
  uint32_t frac_part;
  int negative = 0;

  if (!out || out_size == 0) {
    return -1;
  }

  if (!isfinite(value)) {
    if (isnan(value)) {
      return (snprintf(out, out_size, "nan") >= 0) ? 0 : -1;
    }
    return (snprintf(out, out_size, "%sinf", signbit(value) ? "-" : "") >= 0) ? 0 : -1;
  }

  if (value < 0.0f) {
    negative = 1;
    value = -value;
  }

  for (i = 0; i < decimals; i++) {
    scale *= 10U;
  }

  int_part = (uint32_t)value;
  frac_part = (uint32_t)((value - (float)int_part) * (float)scale + 0.5f);

  if (frac_part >= scale) {
    int_part++;
    frac_part = 0;
  }

  if (decimals == 0U) {
    return (snprintf(out, out_size, "%s%lu", negative ? "-" : "", (unsigned long)int_part) >= 0) ? 0 : -1;
  }

  return (snprintf(out, out_size, "%s%lu.%0*lu", negative ? "-" : "", (unsigned long)int_part,
                  (int)decimals, (unsigned long)frac_part) >= 0) ? 0 : -1;
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
    /* USER CODE BEGIN 2 */
    /* Inicializar periféricos de aplicación */
    Commander_Init();
    ST7735_Init();

  Newton_Init_Subsampled(&g_newton_interp, 20U);

    // Pantalla inicial de menu: los datos llegan por web/UART y la TFT muestra resultados.
    tft_show_menu();

    // Iniciar recepción UART por interrupción
    UART_StartRx();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if (Commander_HasMenuRequest()) {
      Commander_ClearMenuFlag();
      tft_show_menu();
      HAL_Delay(15);
      continue;
    }

    if (Commander_HasNew()) {
      calc_params_t params;
      Commander_GetParams(&params);
      Commander_ClearFlag();

      if (params.method == METHOD_SIMPSON && !isfinite(params.amplitude)) {
        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "ERROR=AMP_INVALID\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
        tft_show_error("AMP_INVALID");
        continue;
      }

      if (params.method == METHOD_RALSTON && (!isfinite(params.y0) || !isfinite(params.ralston_h) || !isfinite(params.ralston_tf) || params.ralston_h <= 0.0f || params.ralston_tf <= 0.0f)) {
        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "ERROR=RALSTON_PARAM\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
        tft_show_error("RALSTON_PARAM");
        continue;
      }

      if (params.method == METHOD_NEWTON && (!isfinite(params.newton_t_query) || params.newton_points < 2U)) {
        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "ERROR=NEWTON_PARAM\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
        tft_show_error("NEWTON_PARAM");
        continue;
      }

      if (params.method == METHOD_BISECTION && (!isfinite(params.bisection_a) || !isfinite(params.bisection_b) || params.bisection_a >= params.bisection_b)) {
        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "ERROR=BISECTION_RANGE\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
        tft_show_error("BISECTION_RANGE");
        continue;
      }

      if (params.method == METHOD_GAUSSJORDAN && (!isfinite(params.gauss_rhs_scale) || fabsf(params.gauss_rhs_scale) < 1e-6f)) {
        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "ERROR=GJ_PARAM\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
        tft_show_error("GJ_PARAM");
        continue;
      }

      if (params.method == METHOD_SIMPSON) {
          char txbuf[128];
          vrms_resultado_t res = calcular_vrms(params.amplitude, SIMPSON_T0, SIMPSON_TF, SIMPSON_SEGMENTS);
          char vrms_str[32];
          char int_str[32];
          format_float_fixed(vrms_str, sizeof(vrms_str), res.vrms, 6);
          format_float_fixed(int_str, sizeof(int_str), res.integral_v2, 6);

          int len = snprintf(txbuf, sizeof(txbuf), "VRMS=%s\n", vrms_str);
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
          len = snprintf(txbuf, sizeof(txbuf), "INT=%s\n", int_str);
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);

          if (params.view == VIEW_GRAPH) {
            tft_show_simpson_graph(params.amplitude, &res);
          } else {
            tft_show_simpson(params.amplitude, &res);
          }
        } else if (params.method == METHOD_RALSTON) {
          char txbuf[128];
          float samples[RLC_MAX_SAMPLES] = {0};
          float effective_h = params.ralston_h;
          float effective_tf = params.ralston_tf;
          uint32_t estimated_steps = (uint32_t)(effective_tf / effective_h) + 2U;
          if (estimated_steps > RLC_MAX_SAMPLES) {
            float min_h = effective_tf / (float)(RLC_MAX_SAMPLES - 2U);
            effective_h = min_h;
          }

          rlc_state_t initial_state = { .q = params.y0, .dq = 0.0f };
          rlc_state_t final_state = {0};
          uint32_t sample_count = 0;

          solve_rlc_ralston(RLC_T0, effective_tf, effective_h, initial_state, samples, RLC_MAX_SAMPLES, &sample_count, &final_state);

          char y_final_str[32];
          format_float_fixed(y_final_str, sizeof(y_final_str), final_state.q, 6);
          int len = snprintf(txbuf, sizeof(txbuf), "RALSTON=%s,PASOS=%lu\n", y_final_str, (unsigned long)(sample_count > 0 ? sample_count - 1U : 0U));
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);

          float min_q = samples[0];
          float max_q = samples[0];
          for (uint32_t i = 1; i < sample_count; i++) {
            if (samples[i] < min_q) min_q = samples[i];
            if (samples[i] > max_q) max_q = samples[i];
          }
          if (params.view == VIEW_GRAPH) {
            tft_show_rlc_graph(samples, sample_count, min_q, max_q, &final_state, sample_count > 0 ? sample_count - 1U : 0U, effective_h, effective_tf, params.y0);
          } else {
            tft_show_rlc_result(&final_state, sample_count > 0 ? sample_count - 1U : 0U, effective_h, effective_tf, params.y0);
          }
      } else if (params.method == METHOD_NEWTON) {
          char txbuf[96];
          uint16_t npts = params.newton_points;
          if (npts > 100U) npts = 100U;

          Newton_Free(&g_newton_interp);
          Newton_Init_Subsampled(&g_newton_interp, (size_t)npts);
          float vq = Newton_Evaluate(&g_newton_interp, params.newton_t_query);

          int len = snprintf(txbuf, sizeof(txbuf), "NEWTON=TQ:%0.6f,V:%0.6f,N:%u\n", params.newton_t_query, vq, (unsigned)npts);
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
          tft_show_newton_graph(params.newton_t_query, vq, npts);
      } else if (params.method == METHOD_BISECTION) {
          bisection_result_t result = solve_bisection_rlc_range(params.bisection_a, params.bisection_b);
          char txbuf[128];
          int len = snprintf(txbuf, sizeof(txbuf), "BISECTION=R:%0.8f,EA:%0.6f,IT:%d\n", result.root, result.error_percent, result.iterations);
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
          tft_show_bisection_result(&result, params.bisection_a, params.bisection_b);
      } else if (params.method == METHOD_GAUSSJORDAN) {
          gauss_jordan_result_t result;
          if (params.gauss_matrix_custom) {
            result = solve_gauss_jordan_matrix(params.gauss_matrix);
          } else {
            result = solve_gauss_jordan_scaled(params.gauss_rhs_scale);
          }
          char txbuf[160];
          char i1[24];
          char i2[24];
          char i3[24];
          char i4[24];
          char i5[24];
          char i6[24];

          format_float_fixed(i1, sizeof(i1), (float)result.currents[0], 4);
          format_float_fixed(i2, sizeof(i2), (float)result.currents[1], 4);
          format_float_fixed(i3, sizeof(i3), (float)result.currents[2], 4);
          format_float_fixed(i4, sizeof(i4), (float)result.currents[3], 4);
          format_float_fixed(i5, sizeof(i5), (float)result.currents[4], 4);
          format_float_fixed(i6, sizeof(i6), (float)result.currents[5], 4);

          int len = snprintf(txbuf, sizeof(txbuf), "GJ=I1:%s,I2:%s,I3:%s,I4:%s,I5:%s,I6:%s\n",
                   i1, i2, i3, i4, i5, i6);
          HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
            tft_show_gauss_jordan_result(&result, params.gauss_rhs_scale, params.gauss_matrix, params.gauss_matrix_custom);
      }
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TFT_DC_Pin|TFT_RST_Pin|TFT_BL_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_CS_Pin */
  GPIO_InitStruct.Pin = TFT_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TFT_DC_Pin TFT_RST_Pin TFT_BL_Pin */
  GPIO_InitStruct.Pin = TFT_DC_Pin|TFT_RST_Pin|TFT_BL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
