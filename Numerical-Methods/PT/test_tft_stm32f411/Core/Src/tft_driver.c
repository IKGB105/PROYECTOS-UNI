#include "tft_driver.h"
#include <stdlib.h>

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================
static FrameBuffer *g_framebuffer = NULL;

// ============================================================================
// FUNCIONES PRIVADAS
// ============================================================================

/**
 * @brief Envía un byte SPI con control de CS
 */
static void TFT_SPI_Write(uint8_t byte) {
    HAL_SPI_Transmit(&TFT_SPI, &byte, 1, HAL_MAX_DELAY);
}

/**
 * @brief Envía múltiples bytes SPI
 */
static void TFT_SPI_WriteBuffer(uint8_t *data, uint16_t len) {
    HAL_SPI_Transmit(&TFT_SPI, data, len, HAL_MAX_DELAY);
}

// ============================================================================
// FUNCIONES PÚBLICAS - INICIALIZACIÓN
// ============================================================================

/**
 * @brief Resetea la pantalla
 */
HAL_StatusTypeDef TFT_Reset(void) {
    TFT_RST_HIGH();
    HAL_Delay(5);
    TFT_RST_LOW();
    HAL_Delay(20);
    TFT_RST_HIGH();
    HAL_Delay(150);
    
    return HAL_OK;
}

/**
 * @brief Control de backlight
 */
void TFT_Backlight(uint8_t state) {
    if (state) {
        TFT_BL_ON();
    } else {
        TFT_BL_OFF();
    }
}

/**
 * @brief Inicializa la pantalla TFT
 */
HAL_StatusTypeDef TFT_Init(void) {
    // Reset
    TFT_Reset();
    
    #ifdef TFT_ST7735S
    // Secuencia de inicialización para ST7735S
    TFT_WriteCommand(ST7735_SWRESET);
    HAL_Delay(150);
    
    TFT_WriteCommand(ST7735_SLPOUT);
    HAL_Delay(500);
    
    // Color mode: 16-bit RGB565
    TFT_WriteCommand(ST7735_COLMOD);
    uint8_t data = 0x05;
    TFT_WriteData(&data, 1);
    HAL_Delay(10);
    
    // MADCTL: Memory Data Access Control
    TFT_WriteCommand(ST7735_MADCTL);
    data = 0xC0;
    TFT_WriteData(&data, 1);
    
    // Display on
    TFT_WriteCommand(ST7735_DISPON);
    HAL_Delay(100);
    
    #elif defined(TFT_ILI9341)
    // Secuencia de inicialización para ILI9341
    TFT_WriteCommand(0xCF);
    uint8_t data_cf[] = {0x00, 0xC1, 0x30};
    TFT_WriteData(data_cf, 3);
    
    TFT_WriteCommand(0xED);
    uint8_t data_ed[] = {0x64, 0x03, 0x12, 0x81};
    TFT_WriteData(data_ed, 4);
    
    TFT_WriteCommand(0xE8);
    uint8_t data_e8[] = {0x85, 0x00, 0x78};
    TFT_WriteData(data_e8, 3);
    
    TFT_WriteCommand(0xCB);
    uint8_t data_cb[] = {0x39, 0x2C, 0x00, 0x34, 0x02};
    TFT_WriteData(data_cb, 5);
    
    TFT_WriteCommand(0xF7);
    data = 0x20;
    TFT_WriteData(&data, 1);
    
    TFT_WriteCommand(0xEA);
    uint8_t data_ea[] = {0x00, 0x00};
    TFT_WriteData(data_ea, 2);
    
    // Power Control
    TFT_WriteCommand(0xC0);
    data = 0x23;
    TFT_WriteData(&data, 1);
    
    TFT_WriteCommand(0xC1);
    data = 0x10;
    TFT_WriteData(&data, 1);
    
    // VCOM
    TFT_WriteCommand(0xC5);
    uint8_t data_c5[] = {0x3E, 0x28};
    TFT_WriteData(data_c5, 2);
    
    TFT_WriteCommand(0xC7);
    data = 0x86;
    TFT_WriteData(&data, 1);
    
    // Memory Access Control
    TFT_WriteCommand(0x36);
    data = 0x48;
    TFT_WriteData(&data, 1);
    
    // Pixel Format
    TFT_WriteCommand(0x3A);
    data = 0x55;
    TFT_WriteData(&data, 1);
    
    // Frame Rate
    TFT_WriteCommand(0xB1);
    uint8_t data_b1[] = {0x00, 0x18};
    TFT_WriteData(data_b1, 2);
    
    // Display Function Control
    TFT_WriteCommand(0xB6);
    uint8_t data_b6[] = {0x08, 0x82, 0x27};
    TFT_WriteData(data_b6, 3);
    
    // 3-gamma function
    TFT_WriteCommand(0xF2);
    data = 0x00;
    TFT_WriteData(&data, 1);
    
    // Gamma Curve
    TFT_WriteCommand(0x26);
    data = 0x01;
    TFT_WriteData(&data, 1);
    
    TFT_WriteCommand(0x11);
    HAL_Delay(120);
    
    TFT_WriteCommand(0x29);
    HAL_Delay(100);
    #endif
    
    // Backlight on
    TFT_Backlight(1);
    
    return HAL_OK;
}

// ============================================================================
// FUNCIONES PÚBLICAS - ENVÍO DE DATOS
// ============================================================================

/**
 * @brief Envía un comando a la pantalla
 */
void TFT_WriteCommand(uint8_t cmd) {
    TFT_CS_LOW();
    TFT_DC_LOW();      // DC=0 para comando
    TFT_SPI_Write(cmd);
    TFT_CS_HIGH();
}

/**
 * @brief Envía datos a la pantalla
 */
void TFT_WriteData(uint8_t *data, uint16_t len) {
    TFT_CS_LOW();
    TFT_DC_HIGH();     // DC=1 para datos
    TFT_SPI_WriteBuffer(data, len);
    TFT_CS_HIGH();
}

/**
 * @brief Envía un dato de 16 bits
 */
void TFT_WriteData16(uint16_t data) {
    uint8_t buf[2] = {data >> 8, data & 0xFF};
    TFT_WriteData(buf, 2);
}

/**
 * @brief Establece la ventana de dirección
 */
void TFT_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    // Column Address Set
    TFT_WriteCommand(0x2A);
    TFT_WriteData16(x0);
    TFT_WriteData16(x1);
    
    // Row Address Set
    TFT_WriteCommand(0x2B);
    TFT_WriteData16(y0);
    TFT_WriteData16(y1);
    
    // Write to RAM
    TFT_WriteCommand(0x2C);
}

/**
 * @brief Llena toda la pantalla con un color
 */
void TFT_FillScreen(uint16_t color) {
    TFT_SetAddressWindow(0, 0, TFT_WIDTH - 1, TFT_HEIGHT - 1);
    
    uint8_t buf[2] = {color >> 8, color & 0xFF};
    
    TFT_CS_LOW();
    TFT_DC_HIGH();
    
    for (uint32_t i = 0; i < TFT_WIDTH * TFT_HEIGHT; i++) {
        TFT_SPI_WriteBuffer(buf, 2);
    }
    
    TFT_CS_HIGH();
}

/**
 * @brief Envía colores al framebuffer de la pantalla
 */
void TFT_PushColor(uint16_t *colors, uint32_t len) {
    TFT_CS_LOW();
    TFT_DC_HIGH();
    
    for (uint32_t i = 0; i < len; i++) {
        uint8_t buf[2] = {colors[i] >> 8, colors[i] & 0xFF};
        TFT_SPI_WriteBuffer(buf, 2);
    }
    
    TFT_CS_HIGH();
}

// ============================================================================
// FUNCIONES PÚBLICAS - FRAMEBUFFER
// ============================================================================

/**
 * @brief Crea un framebuffer
 */
FrameBuffer* TFT_FramebufferCreate(void) {
    FrameBuffer *fb = (FrameBuffer *)malloc(sizeof(FrameBuffer));
    if (!fb) return NULL;
    
    fb->width = TFT_WIDTH;
    fb->height = TFT_HEIGHT;
    fb->size = TFT_WIDTH * TFT_HEIGHT * sizeof(uint16_t);
    fb->buffer = (uint16_t *)malloc(fb->size);
    
    if (!fb->buffer) {
        free(fb);
        return NULL;
    }
    
    g_framebuffer = fb;
    return fb;
}

/**
 * @brief Destruye un framebuffer
 */
void TFT_FramebufferDestroy(FrameBuffer *fb) {
    if (fb) {
        if (fb->buffer) free(fb->buffer);
        free(fb);
        g_framebuffer = NULL;
    }
}

/**
 * @brief Limpia el framebuffer
 */
void TFT_FramebufferClear(FrameBuffer *fb, uint16_t color) {
    if (!fb || !fb->buffer) return;
    
    for (uint32_t i = 0; i < fb->width * fb->height; i++) {
        fb->buffer[i] = color;
    }
}

/**
 * @brief Establece un píxel en el framebuffer
 */
void TFT_FramebufferSetPixel(FrameBuffer *fb, uint16_t x, uint16_t y, uint16_t color) {
    if (!fb || !fb->buffer) return;
    if (x >= fb->width || y >= fb->height) return;
    
    fb->buffer[y * fb->width + x] = color;
}

/**
 * @brief Obtiene un píxel del framebuffer
 */
uint16_t TFT_FramebufferGetPixel(FrameBuffer *fb, uint16_t x, uint16_t y) {
    if (!fb || !fb->buffer) return 0;
    if (x >= fb->width || y >= fb->height) return 0;
    
    return fb->buffer[y * fb->width + x];
}

/**
 * @brief Envía todo el framebuffer a la pantalla
 */
void TFT_FramebufferFlush(FrameBuffer *fb) {
    if (!fb || !fb->buffer) return;
    
    TFT_SetAddressWindow(0, 0, TFT_WIDTH - 1, TFT_HEIGHT - 1);
    TFT_PushColor(fb->buffer, TFT_WIDTH * TFT_HEIGHT);
}

// ============================================================================
// FUNCIONES PÚBLICAS - PRIMITIVAS DE DIBUJO
// ============================================================================

/**
 * @brief Dibuja una línea (Bresenham)
 */
void TFT_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color) {
    if (!g_framebuffer) return;
    
    int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int16_t dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = (dx > dy) ? (dx / 2) : -(dy / 2);
    
    int16_t x = x0, y = y0;
    while (1) {
        TFT_FramebufferSetPixel(g_framebuffer, x, y, color);
        
        if (x == x1 && y == y1) break;
        
        int16_t e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x += sx;
        }
        if (e2 < dy) {
            err += dx;
            y += sy;
        }
    }
}

/**
 * @brief Dibuja el borde de un rectángulo
 */
void TFT_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    TFT_DrawLine(x, y, x + w - 1, y, color);
    TFT_DrawLine(x + w - 1, y, x + w - 1, y + h - 1, color);
    TFT_DrawLine(x + w - 1, y + h - 1, x, y + h - 1, color);
    TFT_DrawLine(x, y + h - 1, x, y, color);
}

/**
 * @brief Dibuja un rectángulo relleno
 */
void TFT_DrawRectFilled(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    if (!g_framebuffer) return;
    
    for (uint16_t yy = y; yy < y + h && yy < g_framebuffer->height; yy++) {
        for (uint16_t xx = x; xx < x + w && xx < g_framebuffer->width; xx++) {
            TFT_FramebufferSetPixel(g_framebuffer, xx, yy, color);
        }
    }
}

/**
 * @brief Dibuja un círculo
 */
void TFT_DrawCircle(int16_t xc, int16_t yc, int16_t radius, uint16_t color) {
    if (!g_framebuffer) return;
    
    int16_t x = 0;
    int16_t y = radius;
    int16_t d = 3 - 2 * radius;
    
    while (x <= y) {
        TFT_FramebufferSetPixel(g_framebuffer, xc + x, yc + y, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc - x, yc + y, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc + x, yc - y, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc - x, yc - y, color);
        
        TFT_FramebufferSetPixel(g_framebuffer, xc + y, yc + x, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc - y, yc + x, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc + y, yc - x, color);
        TFT_FramebufferSetPixel(g_framebuffer, xc - y, yc - x, color);
        
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

/**
 * @brief Dibuja un círculo relleno
 */
void TFT_DrawCircleFilled(int16_t xc, int16_t yc, int16_t radius, uint16_t color) {
    if (!g_framebuffer) return;
    
    for (int16_t x = -radius; x <= radius; x++) {
        for (int16_t y = -radius; y <= radius; y++) {
            if (x * x + y * y <= radius * radius) {
                TFT_FramebufferSetPixel(g_framebuffer, xc + x, yc + y, color);
            }
        }
    }
}

/**
 * @brief Dibuja un triángulo
 */
void TFT_DrawTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2,
                      int16_t x3, int16_t y3, uint16_t color) {
    TFT_DrawLine(x1, y1, x2, y2, color);
    TFT_DrawLine(x2, y2, x3, y3, color);
    TFT_DrawLine(x3, y3, x1, y1, color);
}
