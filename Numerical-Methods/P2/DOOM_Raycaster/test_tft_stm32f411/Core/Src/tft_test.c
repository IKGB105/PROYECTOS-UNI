#include "tft_test.h"

// ============================================================================
// PRUEBAS DE PANTALLA
// ============================================================================

/**
 * @brief Prueba 1: Pantalla con colores básicos
 */
void test_init_screen(void) {
    // Llenar con gradiente de gris
    for (int y = 0; y < TFT_HEIGHT; y++) {
        uint16_t gray = RGB565_COLOR((y * 8) & 0xFF, (y * 8) & 0xFF, (y * 8) & 0xFF);
        for (int x = 0; x < TFT_WIDTH; x++) {
            TFT_SetAddressWindow(x, y, x, y);
        }
    }
    
    // Mostrar sectores de color
    TFT_FillScreen(COLOR_BLACK);
    HAL_Delay(1000);
    
    TFT_FillScreen(COLOR_RED);
    HAL_Delay(1000);
    
    TFT_FillScreen(COLOR_GREEN);
    HAL_Delay(1000);
    
    TFT_FillScreen(COLOR_BLUE);
    HAL_Delay(1000);
    
    TFT_FillScreen(COLOR_WHITE);
    HAL_Delay(1000);
}

/**
 * @brief Prueba 2: Colores en framebuffer
 */
void test_colors(FrameBuffer *fb) {
    if (!fb) return;
    
    // Dividir pantalla en 3 franjas de color
    for (uint16_t y = 0; y < fb->height / 3; y++) {
        for (uint16_t x = 0; x < fb->width; x++) {
            TFT_FramebufferSetPixel(fb, x, y, COLOR_RED);
        }
    }
    
    for (uint16_t y = fb->height / 3; y < 2 * fb->height / 3; y++) {
        for (uint16_t x = 0; x < fb->width; x++) {
            TFT_FramebufferSetPixel(fb, x, y, COLOR_GREEN);
        }
    }
    
    for (uint16_t y = 2 * fb->height / 3; y < fb->height; y++) {
        for (uint16_t x = 0; x < fb->width; x++) {
            TFT_FramebufferSetPixel(fb, x, y, COLOR_BLUE);
        }
    }
    
    TFT_FramebufferFlush(fb);
    HAL_Delay(2000);
}

/**
 * @brief Prueba 3: Líneas en diferentes direcciones
 */
void test_lines(FrameBuffer *fb) {
    if (!fb) return;
    
    TFT_FramebufferClear(fb, COLOR_BLACK);
    
    // Líneas horizontales y verticales
    TFT_DrawLine(0, 0, fb->width - 1, 0, COLOR_WHITE);
    TFT_DrawLine(0, fb->height - 1, fb->width - 1, fb->height - 1, COLOR_WHITE);
    TFT_DrawLine(0, 0, 0, fb->height - 1, COLOR_WHITE);
    TFT_DrawLine(fb->width - 1, 0, fb->width - 1, fb->height - 1, COLOR_WHITE);
    
    // Diagonales
    TFT_DrawLine(0, 0, fb->width - 1, fb->height - 1, COLOR_YELLOW);
    TFT_DrawLine(fb->width - 1, 0, 0, fb->height - 1, COLOR_CYAN);
    
    // Líneas adicionales
    TFT_DrawLine(fb->width / 2, 0, fb->width / 2, fb->height - 1, COLOR_RED);
    TFT_DrawLine(0, fb->height / 2, fb->width - 1, fb->height / 2, COLOR_GREEN);
    
    TFT_FramebufferFlush(fb);
    HAL_Delay(2000);
}

/**
 * @brief Prueba 4: Rectángulos
 */
void test_rectangles(FrameBuffer *fb) {
    if (!fb) return;
    
    TFT_FramebufferClear(fb, COLOR_BLACK);
    
    // Rectángulos rellenos
    TFT_DrawRectFilled(10, 10, 40, 30, COLOR_RED);
    TFT_DrawRectFilled(60, 20, 50, 40, COLOR_GREEN);
    TFT_DrawRectFilled(20, 80, 60, 50, COLOR_BLUE);
    TFT_DrawRectFilled(100, 100, 30, 30, COLOR_YELLOW);
    
    // Rectángulos sin relleno
    TFT_DrawRect(5, 5, 220, 150, COLOR_WHITE);
    TFT_DrawRect(15, 15, 200, 130, COLOR_CYAN);
    
    TFT_FramebufferFlush(fb);
    HAL_Delay(2000);
}

/**
 * @brief Prueba 5: Círculos
 */
void test_circles(FrameBuffer *fb) {
    if (!fb) return;
    
    TFT_FramebufferClear(fb, COLOR_BLACK);
    
    // Círculos de diferentes tamaños
    TFT_DrawCircle(50, 50, 20, COLOR_RED);
    TFT_DrawCircle(120, 60, 25, COLOR_GREEN);
    TFT_DrawCircle(30, 120, 15, COLOR_BLUE);
    
    // Círculos rellenos
    TFT_DrawCircleFilled(150, 100, 15, COLOR_YELLOW);
    TFT_DrawCircleFilled(200, 150, 20, COLOR_MAGENTA);
    TFT_DrawCircleFilled(100, 150, 10, COLOR_CYAN);
    
    TFT_FramebufferFlush(fb);
    HAL_Delay(2000);
}

/**
 * @brief Prueba 6: Patrón combinado
 */
void test_pattern(FrameBuffer *fb) {
    if (!fb) return;
    
    TFT_FramebufferClear(fb, COLOR_BLACK);
    
    // Marco blanco
    TFT_DrawRect(0, 0, fb->width, fb->height, COLOR_WHITE);
    TFT_DrawRect(2, 2, fb->width - 4, fb->height - 4, COLOR_CYAN);
    
    // Elementos decorativos
    TFT_DrawRectFilled(10, 10, 30, 30, COLOR_RED);
    TFT_DrawCircleFilled(fb->width - 20, 20, 12, COLOR_GREEN);
    TFT_DrawRectFilled(20, fb->height - 40, 40, 30, COLOR_BLUE);
    TFT_DrawCircle(fb->width - 30, fb->height - 30, 15, COLOR_YELLOW);
    
    // Líneas diagonales
    TFT_DrawLine(0, 0, 50, 50, COLOR_MAGENTA);
    TFT_DrawLine(fb->width - 1, 0, fb->width - 50, 50, COLOR_MAGENTA);
    
    // Triángulos
    TFT_DrawTriangle(fb->width / 2, 50, fb->width / 2 - 30, 100, 
                     fb->width / 2 + 30, 100, COLOR_WHITE);
    TFT_DrawTriangle(fb->width / 2, fb->height - 50, 
                     fb->width / 2 - 30, fb->height - 100,
                     fb->width / 2 + 30, fb->height - 100, COLOR_CYAN);
    
    TFT_FramebufferFlush(fb);
    HAL_Delay(3000);
}

/**
 * @brief Prueba 7: Animación simple
 */
void test_animation(FrameBuffer *fb) {
    if (!fb) return;
    
    // Círculo que se mueve
    for (int i = 0; i < 100; i++) {
        TFT_FramebufferClear(fb, COLOR_BLACK);
        
        int x = 20 + (i % 100);
        int y = 50 + (i / 10) * 2;
        
        TFT_DrawCircleFilled(x, y, 10, COLOR_RED);
        TFT_DrawCircle(x, y, 15, COLOR_YELLOW);
        
        TFT_FramebufferFlush(fb);
        HAL_Delay(30);
    }
    
    // Rectángulo que crece
    TFT_FramebufferClear(fb, COLOR_BLACK);
    for (int i = 0; i < 50; i++) {
        TFT_FramebufferClear(fb, COLOR_BLACK);
        TFT_DrawRectFilled(fb->width / 2 - i, fb->height / 2 - i / 2,
                          i * 2, i, COLOR_GREEN);
        TFT_FramebufferFlush(fb);
        HAL_Delay(30);
    }
}
