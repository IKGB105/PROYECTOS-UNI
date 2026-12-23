/**
 * @file st7735.c
 * @brief Driver ST7735 compatible con raycaster - BASADO EN TFT_DRIVER
 */

#include "st7735.h"

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================
static FrameBuffer *g_framebuffer = NULL;

// ============================================================================
// FUNCIONES PRIVADAS
// ============================================================================

/**
 * @brief Envía un byte SPI
 */
static void ST7735_SPI_Write(uint8_t byte) {
    HAL_SPI_Transmit(&TFT_SPI, &byte, 1, HAL_MAX_DELAY);
}

/**
 * @brief Envía múltiples bytes SPI
 */
static void ST7735_SPI_WriteBuffer(uint8_t *data, uint16_t len) {
    HAL_SPI_Transmit(&TFT_SPI, data, len, HAL_MAX_DELAY);
}

// ============================================================================
// FUNCIONES PÚBLICAS - INICIALIZACIÓN
// ============================================================================

/**
 * @brief Resetea la pantalla
 */
void ST7735_Reset(void) {
    ST7735_RST_HIGH();
    HAL_Delay(5);
    ST7735_RST_LOW();
    HAL_Delay(20);
    ST7735_RST_HIGH();
    HAL_Delay(150);
}

/**
 * @brief Control de backlight
 */
void ST7735_Backlight(uint8_t state) {
    if (state) {
        ST7735_BL_ON();
    } else {
        ST7735_BL_OFF();
    }
}

/**
 * @brief Inicializa la pantalla ST7735
 */
void ST7735_Init(void) {
    // Reset
    ST7735_Reset();
    
    // Secuencia de inicialización para ST7735S
    ST7735_WriteCmd(ST7735_SWRESET);
    HAL_Delay(150);
    
    ST7735_WriteCmd(ST7735_SLPOUT);
    HAL_Delay(500);
    
    // Color mode: 16-bit RGB565
    ST7735_WriteCmd(ST7735_COLMOD);
    uint8_t data = 0x05;
    ST7735_WriteData(&data, 1);
    HAL_Delay(10);
    
    // MADCTL: Memory Data Access Control (rotada 90° - horizontal)
    ST7735_WriteCmd(ST7735_MADCTL);
    data = 0xA0;  // Rotación 90° horizontal
    ST7735_WriteData(&data, 1);
    ST7735_WriteData(&data, 1);
    
    // Display on
    ST7735_WriteCmd(ST7735_DISPON);
    HAL_Delay(100);
    
    // Backlight on
    ST7735_Backlight(1);
}

// ============================================================================
// FUNCIONES PÚBLICAS - ENVÍO DE DATOS
// ============================================================================

/**
 * @brief Envía un comando
 */
void ST7735_WriteCmd(uint8_t cmd) {
    ST7735_CS_LOW();
    ST7735_DC_LOW();      // DC=0 para comando
    ST7735_SPI_Write(cmd);
    ST7735_CS_HIGH();
}

/**
 * @brief Envía datos
 */
void ST7735_WriteData(uint8_t *data, uint16_t len) {
    ST7735_CS_LOW();
    ST7735_DC_HIGH();     // DC=1 para datos
    ST7735_SPI_WriteBuffer(data, len);
    ST7735_CS_HIGH();
}

/**
 * @brief Envía un dato de 16 bits
 */
void ST7735_WriteData16(uint16_t data) {
    uint8_t buf[2] = {data >> 8, data & 0xFF};
    ST7735_WriteData(buf, 2);
}

/**
 * @brief Configura la ventana de dirección
 */
void ST7735_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    // Column Address Set
    ST7735_WriteCmd(0x2A);
    ST7735_WriteData16(x0);
    ST7735_WriteData16(x1);
    
    // Row Address Set
    ST7735_WriteCmd(0x2B);
    ST7735_WriteData16(y0);
    ST7735_WriteData16(y1);
    
    // Write to RAM
    ST7735_WriteCmd(0x2C);
}

/**
 * @brief Llena toda la pantalla con un color
 */
void ST7735_FillScreen(uint16_t color) {
    ST7735_SetWindow(0, 0, ST7735_WIDTH - 1, ST7735_HEIGHT - 1);
    
    uint8_t buf[2] = {color >> 8, color & 0xFF};
    
    ST7735_CS_LOW();
    ST7735_DC_HIGH();
    
    for (uint32_t i = 0; i < ST7735_WIDTH * ST7735_HEIGHT; i++) {
        ST7735_SPI_WriteBuffer(buf, 2);
    }
    
    ST7735_CS_HIGH();
}

/**
 * @brief Dibuja una columna vertical (OPTIMIZADO PARA RAYCASTER)
 */
void ST7735_DrawColumn(uint16_t col, uint16_t *colors) {
    if (col >= ST7735_WIDTH) return;
    
    // Configura ventana: una columna, altura completa
    ST7735_SetWindow(col, 0, col, ST7735_HEIGHT - 1);
    
    ST7735_CS_LOW();
    ST7735_DC_HIGH();
    
    // Envía 160 colores (uno por cada fila)
    for (int i = 0; i < ST7735_HEIGHT; i++) {
        ST7735_SPI_Write((uint8_t)(colors[i] >> 8));
        ST7735_SPI_Write((uint8_t)(colors[i] & 0xFF));
    }
    
    ST7735_CS_HIGH();
}

// ============================================================================
// FUNCIONES PÚBLICAS - FRAMEBUFFER
// ============================================================================

/**
 * @brief Crea un framebuffer
 */
FrameBuffer* ST7735_FramebufferCreate(void) {
    FrameBuffer *fb = (FrameBuffer *)malloc(sizeof(FrameBuffer));
    if (!fb) return NULL;
    
    fb->width = ST7735_WIDTH;
    fb->height = ST7735_HEIGHT;
    fb->size = ST7735_WIDTH * ST7735_HEIGHT * sizeof(uint16_t);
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
void ST7735_FramebufferDestroy(FrameBuffer *fb) {
    if (fb) {
        if (fb->buffer) free(fb->buffer);
        free(fb);
        g_framebuffer = NULL;
    }
}

/**
 * @brief Envía todo el framebuffer a la pantalla
 */
void ST7735_FramebufferFlush(FrameBuffer *fb) {
    if (!fb || !fb->buffer) return;
    
    ST7735_SetWindow(0, 0, ST7735_WIDTH - 1, ST7735_HEIGHT - 1);
    
    ST7735_CS_LOW();
    ST7735_DC_HIGH();
    
    for (uint32_t i = 0; i < ST7735_WIDTH * ST7735_HEIGHT; i++) {
        ST7735_SPI_Write((uint8_t)(fb->buffer[i] >> 8));
        ST7735_SPI_Write((uint8_t)(fb->buffer[i] & 0xFF));
    }
    
    ST7735_CS_HIGH();
}

/**
 * @brief Dibuja un píxel individual
 */
void ST7735_DrawPixel(int x, int y, uint16_t color) {
    if (x < 0 || x >= ST7735_WIDTH || y < 0 || y >= ST7735_HEIGHT) {
        return;  // Fuera de rango
    }
    
    ST7735_SetWindow(x, y, x, y);
    
    ST7735_CS_LOW();
    ST7735_DC_HIGH();
    
    uint8_t data[2];
    data[0] = (uint8_t)(color >> 8);
    data[1] = (uint8_t)(color & 0xFF);
    ST7735_SPI_WriteBuffer(data, 2);
    
    ST7735_CS_HIGH();
}
