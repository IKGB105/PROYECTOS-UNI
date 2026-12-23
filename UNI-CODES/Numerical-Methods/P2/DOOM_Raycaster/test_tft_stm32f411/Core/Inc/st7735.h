#ifndef ST7735_H
#define ST7735_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// ============================================================================
// CONFIGURACIÓN DE PANTALLA ST7735S - HORIZONTAL (Rotada 90°)
// ============================================================================

#define ST7735_WIDTH    160
#define ST7735_HEIGHT   128

// ============================================================================
// CONFIGURACIÓN DE PINES
// ============================================================================

// SPI Configuration
#define TFT_SPI          hspi1
extern SPI_HandleTypeDef hspi1;

// GPIO Pins
#define ST7735_CS_PORT     GPIOA
#define ST7735_CS_PIN      GPIO_PIN_4

#define ST7735_DC_PORT     GPIOB
#define ST7735_DC_PIN      GPIO_PIN_0

#define ST7735_RST_PORT    GPIOB
#define ST7735_RST_PIN     GPIO_PIN_1

#define ST7735_BL_PORT     GPIOB
#define ST7735_BL_PIN      GPIO_PIN_10

// Macros de control
#define ST7735_CS_LOW()    HAL_GPIO_WritePin(ST7735_CS_PORT, ST7735_CS_PIN, GPIO_PIN_RESET)
#define ST7735_CS_HIGH()   HAL_GPIO_WritePin(ST7735_CS_PORT, ST7735_CS_PIN, GPIO_PIN_SET)

#define ST7735_DC_LOW()    HAL_GPIO_WritePin(ST7735_DC_PORT, ST7735_DC_PIN, GPIO_PIN_RESET)
#define ST7735_DC_HIGH()   HAL_GPIO_WritePin(ST7735_DC_PORT, ST7735_DC_PIN, GPIO_PIN_SET)

#define ST7735_RST_LOW()   HAL_GPIO_WritePin(ST7735_RST_PORT, ST7735_RST_PIN, GPIO_PIN_RESET)
#define ST7735_RST_HIGH()  HAL_GPIO_WritePin(ST7735_RST_PORT, ST7735_RST_PIN, GPIO_PIN_SET)

#define ST7735_BL_ON()     HAL_GPIO_WritePin(ST7735_BL_PORT, ST7735_BL_PIN, GPIO_PIN_SET)
#define ST7735_BL_OFF()    HAL_GPIO_WritePin(ST7735_BL_PORT, ST7735_BL_PIN, GPIO_PIN_RESET)

// ============================================================================
// COMANDOS ST7735S
// ============================================================================
#define ST7735_SWRESET   0x01
#define ST7735_SLPIN     0x10
#define ST7735_SLPOUT    0x11
#define ST7735_INVOFF    0x20
#define ST7735_INVON     0x21
#define ST7735_DISPOFF   0x28
#define ST7735_DISPON    0x29
#define ST7735_CASET     0x2A
#define ST7735_RASET     0x2B
#define ST7735_RAMWR     0x2C
#define ST7735_COLMOD    0x3A
#define ST7735_MADCTL    0x36
#define ST7735_FRMCTR1   0xB1
#define ST7735_PWCTR1    0xC0
#define ST7735_PWCTR2    0xC1
#define ST7735_PWCTR3    0xC2
#define ST7735_VMCTR1    0xC5
#define ST7735_GAMCTRP1  0xE0
#define ST7735_GAMCTRN1  0xE1

// ============================================================================
// COLORES RGB565
// ============================================================================

#define COLOR_BLACK         0x0000
#define COLOR_WHITE         0xFFFF
#define COLOR_RED           0xF800
#define COLOR_GREEN         0x07E0
#define COLOR_BLUE          0x001F
#define COLOR_CYAN          0x07FF
#define COLOR_MAGENTA       0xF81F
#define COLOR_YELLOW        0xFFE0
#define COLOR_GRAY          0x8410
#define COLOR_DARKGRAY      0x4208

// ============================================================================
// ESTRUCTURA DE FRAMEBUFFER
// ============================================================================
typedef struct {
    uint16_t *buffer;
    uint16_t width;
    uint16_t height;
    uint32_t size;
} FrameBuffer;

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

/* Inicialización */
void ST7735_Init(void);
void ST7735_Reset(void);
void ST7735_Backlight(uint8_t state);

/* Envío de datos */
void ST7735_WriteCmd(uint8_t cmd);
void ST7735_WriteData(uint8_t *data, uint16_t len);
void ST7735_WriteData16(uint16_t data);

/* Control de área */
void ST7735_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void ST7735_FillScreen(uint16_t color);

/* Framebuffer */
FrameBuffer* ST7735_FramebufferCreate(void);
void ST7735_FramebufferDestroy(FrameBuffer *fb);
void ST7735_FramebufferFlush(FrameBuffer *fb);

/* Dibujar columna (para raycaster) */
void ST7735_DrawColumn(uint16_t col, uint16_t *colors);

/* Dibujar píxel individual */
void ST7735_DrawPixel(int x, int y, uint16_t color);

#endif // ST7735_H
