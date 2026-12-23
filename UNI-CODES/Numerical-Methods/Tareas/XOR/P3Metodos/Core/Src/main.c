/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body con Red Neuronal XOR Estable y Ajustada
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "commander.h"
#include "st7735.h"
#include "uart_callbacks.h"
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PFP */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
#define FONT_W 5
#define FONT_H 7
#define XOR_MAX_GRAPH_POINTS 140U
#define XOR_EARLY_STOP_LOSS 0.005f

typedef struct {
  float w1[2][2];
  float b1[2];
  float w2[2];
  float b2;
} xor_net_t;

typedef struct {
  uint16_t epochs_done;
  uint32_t iterations;   
  float final_loss;
  float outputs[4];
  uint8_t learned;
  xor_net_t net;  
} xor_result_t;

/* --- FUNCIONES AUXILIARES DE FORMATEO Y TEXTO --- */
static int format_float_fixed(char *out, size_t out_size, float value, uint8_t decimals) {
    if (!out || out_size == 0) return 0;
    if (value != value) return snprintf(out, out_size, "NaN");
    int neg = (value < 0.0f);
    if (neg) value = -value;
    uint32_t int_part = (uint32_t)value;
    float frac = value - (float)int_part;
    uint32_t mult = 1;
    for (uint8_t i = 0; i < decimals; i++) mult *= 10;
    uint32_t frac_part = (uint32_t)(frac * (float)mult + 0.5f);
    if (frac_part >= mult) { frac_part = 0; int_part++; }
    if (decimals == 0) return snprintf(out, out_size, "%s%lu", neg ? "-" : "", (unsigned long)int_part);
    char fmt[16];
    snprintf(fmt, sizeof(fmt), "%%s%%lu.%%0%ulu", (unsigned)decimals);
    return snprintf(out, out_size, fmt, neg ? "-" : "", (unsigned long)int_part, (unsigned long)frac_part);
}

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
  glyph_5x7(ch, glyph);
  for (uint8_t col = 0; col < FONT_W; col++) {
    for (uint8_t row = 0; row < FONT_H; row++) {
      uint16_t color = ((glyph[col] >> row) & 0x01U) ? fg : bg;
      ST7735_DrawPixel((int)(x + col), (int)(y + row), color);
    }
  }
  for (uint8_t row = 0; row < FONT_H; row++) {
    ST7735_DrawPixel((int)(x + FONT_W), (int)(y + row), bg);
  }
}

static void tft_draw_text(uint16_t x, uint16_t y, const char *text, uint16_t fg, uint16_t bg) {
  uint16_t cx = x; uint16_t cy = y;
  if (!text) return;
  while (*text) {
    if (*text == '\n') { cx = x; cy = (uint16_t)(cy + FONT_H + 2U); }
    else { tft_draw_char(cx, cy, *text, fg, bg); cx = (uint16_t)(cx + FONT_W + 1U); }
    text++;
  }
}

static void tft_show_ready(void) {
  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 6, "P3 NUMERICAL", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 20, "WEB:INPUT ONLY", COLOR_GREEN, COLOR_BLACK);
  tft_draw_text(6, 34, "TFT:RESULTS", COLOR_WHITE, COLOR_BLACK);
  tft_draw_text(6, 50, "SIMP/RAL/XOR", COLOR_CYAN, COLOR_BLACK);
}

static void draw_line_fast(int x0, int y0, int x1, int y1, uint16_t color) {
  int dx = abs(x1 - x0); int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0); int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  while (1) {
    ST7735_DrawPixel(x0, y0, color);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

/* --- LÓGICA GRÁFICA DEL PLANO XOR --- */
static void draw_xor_axes(void) {
  const int left = 14; const int top = 28;
  const int right = 154; const int bottom = 110;
  draw_line_fast(left, top, left, bottom, COLOR_WHITE);
  draw_line_fast(left, bottom, right, bottom, COLOR_WHITE);
  draw_line_fast(left, top, right, top, COLOR_DARKGRAY);
  draw_line_fast(right, top, right, bottom, COLOR_DARKGRAY);
}
static void draw_xor_point(float x, float y, uint16_t color) {
  const int left = 14; const int top = 28;
  const int right = 154; const int bottom = 110;
  
  // Rango matemático: mínimo = -0.5, máximo = 1.5 (Ancho total del rango = 2.0)
  float x_min = -0.5f; float x_max = 1.5f;
  float y_min = -0.5f; float y_max = 1.5f;
  
  // Mapeo normalizado al rango [-0.5, 1.5]
  int px = left + (int)(((x - x_min) / (x_max - x_min)) * (float)(right - left));
  int py = bottom - (int)(((y - y_min) / (y_max - y_min)) * (float)(bottom - top));
  
  // Validar límites por seguridad antes de pintar los píxeles
  if (px >= left && px <= right && py >= top && py <= bottom) {
    for (int dx = -2; dx <= 2; dx++) {
      for (int dy = -2; dy <= 2; dy++) {
        if (abs(dx) + abs(dy) <= 3) {
          int out_x = px + dx; int out_y = py + dy;
          if (out_x >= left && out_x <= right && out_y >= top && out_y <= bottom) {
            ST7735_DrawPixel(out_x, out_y, color);
          }
        }
      }
    }
  }
}
static void draw_perceptron_line(const xor_net_t *net, int neuron_idx, uint16_t color) {
  const int left = 14; const int top = 28;
  const int right = 154; const int bottom = 110;
  const int height = bottom - top;

  float wx = net->w1[neuron_idx][0];
  float wy = net->w1[neuron_idx][1];
  float b  = net->b1[neuron_idx];

  if (fabsf(wy) < 1e-4f || wx != wx || wy != wy || b != b) return;

  // Nuevos límites del plano con "Zoom Out"
  float x_min = -0.5f;
  float x_max = 1.5f;
  float y_min = -0.5f;
  float y_max = 1.5f;
  float y_range = y_max - y_min;

  // Calculamos 'y' matemática en los nuevos extremos del plano (X = -0.5 y X = 1.5)
  // Ecuación: wx*x + wy*y + b = 0  ->  y = (-b - wx*x) / wy
  float y_at_xmin = (-b - wx * x_min) / wy;
  float y_at_xmax = (-b - wx * x_max) / wy;

  // Convertimos las coordenadas a pixeles mapeando el rango [-0.5, 1.5]
  int y0 = bottom - (int)(((y_at_xmin - y_min) / y_range) * (float)height);
  int y1 = bottom - (int)(((y_at_xmax - y_min) / y_range) * (float)height);

  // Truncado estricto para que la línea no pinte fuera del cuadro gris/blanco
  if (y0 < top)    { y0 = top; }
  if (y0 > bottom) { y0 = bottom; }
  if (y1 < top)    { y1 = top; }
  if (y1 > bottom) { y1 = bottom; }

  // Dibuja la recta cruzando horizontalmente todo el recuadro
  draw_line_fast(left, y0, right, y1, color);
}

static void draw_xor_polyline(const float *loss_points, uint32_t count, float min_loss, float max_loss) {
  if (!loss_points || count < 2) return;
  const int left = 14; const int top = 28;
  const int right = 154; const int bottom = 110;
  float range = max_loss - min_loss;
  if (range < 1e-5f) range = 1.0f;

  int prev_x = left;
  int prev_y = bottom - (int)(((loss_points[0] - min_loss) / range) * (float)(bottom - top));

  for (uint32_t i = 1; i < count; i++) {
    int x = left + (int)((float)(right - left) * ((float)i / (float)(count - 1U)));
    int y = bottom - (int)(((loss_points[i] - min_loss) / range) * (float)(bottom - top));
    if (y < top)    { y = top; }
    if (y > bottom) { y = bottom; }
    draw_line_fast(prev_x, prev_y, x, y, COLOR_CYAN);
    prev_x = x; prev_y = y;
  }
}

/* --- MATEMÁTICAS PROTEGIDAS DE LA RED NEURONAL --- */
static float sigmoidf_fast(float x) {
  if (x < -10.0f) return 1e-5f;
  if (x > 10.0f)  return 0.99999f;
  return 1.0f / (1.0f + expf(-x));
}

static void xor_net_init(xor_net_t *net) {
  if (!net) return;
  net->w1[0][0] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->w1[0][1] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->w1[1][0] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->w1[1][1] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->b1[0] = 0.0f; net->b1[1] = 0.0f;

  net->w2[0] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->w2[1] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
  net->b2 = 0.0f;
}

static void xor_net_forward(const xor_net_t *net, float x1, float x2, float h[2], float *y) {
  h[0] = sigmoidf_fast(net->w1[0][0] * x1 + net->w1[0][1] * x2 + net->b1[0]);
  h[1] = sigmoidf_fast(net->w1[1][0] * x1 + net->w1[1][1] * x2 + net->b1[1]);
  *y   = sigmoidf_fast(net->w2[0] * h[0] + net->w2[1] * h[1] + net->b2);
}

static void tft_show_xor_training(const xor_net_t *net, uint16_t epoch, float curr_loss, uint16_t total_epochs) {
  char line[40]; char loss_str[24];
  format_float_fixed(loss_str, sizeof(loss_str), curr_loss, 6);
  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "TRAINING XOR...", COLOR_YELLOW, COLOR_BLACK);
  snprintf(line, sizeof(line), "E:%u/%u", (unsigned)epoch, (unsigned)total_epochs);
  tft_draw_text(6, 14, line, COLOR_GREEN, COLOR_BLACK);
  snprintf(line, sizeof(line), "L:%s", loss_str);
  tft_draw_text(85, 14, line, COLOR_WHITE, COLOR_BLACK);

  draw_xor_axes();
  draw_perceptron_line(net, 0, COLOR_RED);
  draw_perceptron_line(net, 1, COLOR_BLUE);
  
  draw_xor_point(0.0f, 0.0f, COLOR_RED);
  draw_xor_point(0.0f, 1.0f, COLOR_GREEN);
  draw_xor_point(1.0f, 0.0f, COLOR_GREEN);
  draw_xor_point(1.0f, 1.0f, COLOR_RED);
}

static void tft_show_xor_perceptrons(const xor_result_t *res) {
  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "XOR PERCEPTRONS", COLOR_YELLOW, COLOR_BLACK);
  tft_draw_text(6, 14, res->learned ? "LEARNED OK" : "PARTIAL CONV", res->learned ? COLOR_GREEN : COLOR_RED, COLOR_BLACK);
  draw_xor_axes();
  draw_perceptron_line(&res->net, 0, COLOR_RED);
  draw_perceptron_line(&res->net, 1, COLOR_BLUE);
}

static void tft_show_xor_result(const xor_result_t *res, const float *loss_points, uint32_t count, float min_loss, float max_loss) {
  char line[40]; char val[16];
  tft_show_xor_perceptrons(res);
  HAL_Delay(4000);

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "XOR CONVERGENCE", COLOR_YELLOW, COLOR_BLACK);
  draw_xor_axes();
  draw_xor_polyline(loss_points, count, min_loss, max_loss);
  HAL_Delay(4000);

  ST7735_FillScreen(COLOR_BLACK);
  tft_draw_text(6, 4, "XOR EVALUATION", COLOR_YELLOW, COLOR_BLACK);
  snprintf(line, sizeof(line), "ITER: %lu", (unsigned long)res->iterations);
  tft_draw_text(6, 16, line, COLOR_GREEN, COLOR_BLACK);
  
  format_float_fixed(val, sizeof(val), res->final_loss, 5);
  snprintf(line, sizeof(line), "LOSS: %s", val);
  tft_draw_text(6, 26, line, COLOR_WHITE, COLOR_BLACK);

  format_float_fixed(val, sizeof(val), res->outputs[0], 3); snprintf(line, sizeof(line), "0,0 -> %s [0]", val); tft_draw_text(6, 42, line, COLOR_CYAN, COLOR_BLACK);
  format_float_fixed(val, sizeof(val), res->outputs[1], 3); snprintf(line, sizeof(line), "0,1 -> %s [1]", val); tft_draw_text(6, 54, line, COLOR_CYAN, COLOR_BLACK);
  format_float_fixed(val, sizeof(val), res->outputs[2], 3); snprintf(line, sizeof(line), "1,0 -> %s [1]", val); tft_draw_text(6, 66, line, COLOR_CYAN, COLOR_BLACK);
  format_float_fixed(val, sizeof(val), res->outputs[3], 3); snprintf(line, sizeof(line), "1,1 -> %s [0]", val); tft_draw_text(6, 78, line, COLOR_CYAN, COLOR_BLACK);
  HAL_Delay(6000);
}

/* --- ENTRENAMIENTO ADAPTADO AL MODULO COMMANDER ORIGINAL --- */
static void train_xor(float *loss_points, uint32_t max_points, uint32_t *out_count, float *out_min_loss, float *out_max_loss, xor_result_t *result) {
  xor_net_t net;
  xor_net_init(&net);

  const float inputs[4][2] = {{0,0}, {0,1}, {1,0}, {1,1}};
  const float targets[4]   = {0, 1, 1, 0};

  calc_params_t p;
  Commander_GetParams(&p);   /* CORRECTO: se pasa puntero */
  float lr = (p.lr > 0.0f) ? p.lr : 0.20f;
  uint32_t max_iterations = (p.epochs > 0) ? p.epochs : 4000U;
  uint32_t report_every = (p.plot_every > 0) ? p.plot_every : 20U;

  uint32_t point_count = 0;
  float min_loss = 1e9f; float max_loss = -1e9f;

  for (uint32_t iteration = 1; iteration <= max_iterations; iteration++) {
    float epoch_loss = 0.0f;
    
    for (int s = 0; s < 4; s++) {
      float x1 = inputs[s][0]; float x2 = inputs[s][1]; float t = targets[s];
      float h[2], y;
      xor_net_forward(&net, x1, x2, h, &y);

      float error = y - t;
      epoch_loss += 0.5f * (error * error);

      float delta_out = error * y * (1.0f - y);
      float delta_h0 = delta_out * net.w2[0] * h[0] * (1.0f - h[0]);
      float delta_h1 = delta_out * net.w2[1] * h[1] * (1.0f - h[1]);

      net.w2[0] -= lr * delta_out * h[0];
      net.w2[1] -= lr * delta_out * h[1];
      net.b2    -= lr * delta_out;

      net.w1[0][0] -= lr * delta_h0 * x1;
      net.w1[0][1] -= lr * delta_h0 * x2;
      net.b1[0]    -= lr * delta_h0;

      net.w1[1][0] -= lr * delta_h1 * x1;
      net.w1[1][1] -= lr * delta_h1 * x2;
      net.b1[1]    -= lr * delta_h1;
    }

    epoch_loss /= 4.0f;

    /* REBAJADO: Gradient Clipping a límites realistas para evitar desvanecimiento extremo */
    for (int n = 0; n < 2; n++) {
      for (int i = 0; i < 2; i++) {
        if (net.w1[n][i] > 15.0f)  { net.w1[n][i] = 15.0f; }
        if (net.w1[n][i] < -15.0f) { net.w1[n][i] = -15.0f; }
      }
      if (net.b1[n] > 15.0f)  { net.b1[n] = 15.0f; }
      if (net.b1[n] < -15.0f) { net.b1[n] = -15.0f; }
      if (net.w2[n] > 15.0f)  { net.w2[n] = 15.0f; }
      if (net.w2[n] < -15.0f) { net.w2[n] = -15.0f; }
    }
    if (net.b2 > 15.0f)  { net.b2 = 15.0f; }
    if (net.b2 < -15.0f) { net.b2 = -15.0f; }

    if (epoch_loss < min_loss) min_loss = epoch_loss;
    if (epoch_loss > max_loss) max_loss = epoch_loss;

    if ((iteration % report_every) == 0U || iteration == 1U) {
      if (point_count < max_points) loss_points[point_count++] = epoch_loss;
      tft_show_xor_training(&net, iteration, epoch_loss, max_iterations);

      char txbuf[80]; char loss_str[20];
      format_float_fixed(loss_str, sizeof(loss_str), epoch_loss, 6);
      int len = snprintf(txbuf, sizeof(txbuf), "XOR_PROG=I:%lu,LOSS:%s\n", (unsigned long)iteration, loss_str);
      HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);
    }

    if (epoch_loss <= XOR_EARLY_STOP_LOSS || iteration == max_iterations) {
      result->iterations = iteration;
      result->final_loss = epoch_loss;
      break;
    }
  }

  result->net = net;
  result->learned = (result->final_loss <= 0.06f) ? 1 : 0;
  
  // EVALUACIÓN FINAL: Aquí aplicamos el concepto de Heaviside (Umbral en 0.5)
  for (int s = 0; s < 4; s++) {
    float h[2];
    float raw_output;
    // La red procesa con sigmoide de forma normal
    xor_net_forward(&net, inputs[s][0], inputs[s][1], h, &raw_output);
    
    // FUNCIÓN HEAVISIDE / ESCALÓN: Si es mayor o igual a 0.5 se vuelve 1, si no 0
    if (raw_output >= 0.5f) {
      result->outputs[s] = 1.0f;
    } else {
      result->outputs[s] = 0.0f;
    }
  }

  *out_count = point_count;
  *out_min_loss = min_loss;
  *out_max_loss = max_loss;
}
/* USER CODE END 0 */

int main(void) {
  HAL_Init();
  SystemClock_Config();
  
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  srand(HAL_GetTick()); 

  ST7735_Init();
  tft_show_ready();
  UART_StartRx();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {
    calc_params_t params;
    Commander_GetParams(&params);
    
    if (params.new_data) {
      /* Apagamos la bandera para procesar este comando */
      Commander_ClearFlag(); 
      
      if (params.method == METHOD_XOR) {
        static float loss_points[XOR_MAX_GRAPH_POINTS];
        uint32_t point_count = 0;
        float min_loss, max_loss;
        xor_result_t xor_res;

        char txbuf[64];
        int len = snprintf(txbuf, sizeof(txbuf), "XOR_START\n");
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);

        /* Ejecuta el entrenamiento */
        train_xor(loss_points, XOR_MAX_GRAPH_POINTS, &point_count, &min_loss, &max_loss, &xor_res);

        len = snprintf(txbuf, sizeof(txbuf), "XOR_DONE=LOSS:%f,OK:%u,ITER:%lu\n", xor_res.final_loss, xor_res.learned, (unsigned long)xor_res.iterations);
        HAL_UART_Transmit(&huart2, (uint8_t*)txbuf, len, HAL_MAX_DELAY);

        /* ================================================================= */
        /* BUCLE DE VISUALIZACIÓN ALTERNANTE: RECTAS VS VALORES (10s y 10s)  */
        /* ================================================================= */
        uint8_t pantalla_actual = 0; // 0 = Rectas/Perceptrones, 1 = Valores

        while (1) {
          // Verificar si llegó un NUEVO comando por UART para interrumpir el ciclo de inmediato
          Commander_GetParams(&params);
          if (params.new_data) {
            break; 
          }

          if (pantalla_actual == 0) {
            // --- PANTALLA 1: MOSTRAR PLANO XOR CON LAS RECTAS CORREGIDAS ---
            ST7735_FillScreen(COLOR_BLACK);
            tft_draw_text(6, 4, "XOR PERCEPTRONS", COLOR_YELLOW, COLOR_BLACK);
            tft_draw_text(6, 14, xor_res.learned ? "LEARNED OK" : "PARTIAL CONV", xor_res.learned ? COLOR_GREEN : COLOR_RED, COLOR_BLACK);
            draw_xor_axes();
            draw_perceptron_line(&xor_res.net, 0, COLOR_RED);
            draw_perceptron_line(&xor_res.net, 1, COLOR_BLUE);
            
            // Dibujar los 4 puntos clave de la XOR sobre el plano
            draw_xor_point(0.0f, 0.0f, COLOR_RED);
            draw_xor_point(0.0f, 1.0f, COLOR_GREEN);
            draw_xor_point(1.0f, 0.0f, COLOR_GREEN);
            draw_xor_point(1.0f, 1.0f, COLOR_RED);
            
            pantalla_actual = 1; // La siguiente será la de valores
          } else {
            // --- PANTALLA 2: MOSTRAR VALORES DE EVALUACIÓN TRUNCADOS (0 o 1) ---
            char line[40]; char val[16];
            ST7735_FillScreen(COLOR_BLACK);
            tft_draw_text(6, 4, "XOR EVALUATION", COLOR_YELLOW, COLOR_BLACK);
            
            snprintf(line, sizeof(line), "ITER: %lu", (unsigned long)xor_res.iterations);
            tft_draw_text(6, 16, line, COLOR_GREEN, COLOR_BLACK);
            
            format_float_fixed(val, sizeof(val), xor_res.final_loss, 5);
            snprintf(line, sizeof(line), "LOSS: %s", val);
            tft_draw_text(6, 26, line, COLOR_WHITE, COLOR_BLACK);

            format_float_fixed(val, sizeof(val), xor_res.outputs[0], 3); snprintf(line, sizeof(line), "0,0 -> %s [0]", val); tft_draw_text(6, 42, line, COLOR_CYAN, COLOR_BLACK);
            format_float_fixed(val, sizeof(val), xor_res.outputs[1], 3); snprintf(line, sizeof(line), "0,1 -> %s [1]", val); tft_draw_text(6, 54, line, COLOR_CYAN, COLOR_BLACK);
            format_float_fixed(val, sizeof(val), xor_res.outputs[2], 3); snprintf(line, sizeof(line), "1,0 -> %s [1]", val); tft_draw_text(6, 66, line, COLOR_CYAN, COLOR_BLACK);
            format_float_fixed(val, sizeof(val), xor_res.outputs[3], 3); snprintf(line, sizeof(line), "1,1 -> %s [0]", val); tft_draw_text(6, 78, line, COLOR_CYAN, COLOR_BLACK);
            
            pantalla_actual = 0; // La siguiente volverá a ser la de las rectas
          }

          // Esperar 10 segundos de forma responsiva sin congelar la lectura UART
          for (int i = 0; i < 50; i++) {
            HAL_Delay(200);
            Commander_GetParams(&params);
            if (params.new_data) {
              break; 
            }
          }
          
          if (params.new_data) {
            break;
          }
        }
        /* ================================================================= */
      }
      
      tft_show_ready();
    }
    HAL_Delay(20);
    /* USER CODE END WHILE */
  }
}

void SystemClock_Config(void) {
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
    Error_Handler();
  }
}

static void MX_SPI1_Init(void) {
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK) { Error_Handler(); }
}

static void MX_USART2_UART_Init(void) {
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK) { Error_Handler(); }
}

static void MX_GPIO_Init(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, TFT_DC_Pin|TFT_RST_Pin|TFT_BL_Pin, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = TFT_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_CS_GPIO_Port, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = TFT_DC_Pin|TFT_RST_Pin|TFT_BL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void Error_Handler(void) {
  __disable_irq();
  while (1) {}
}