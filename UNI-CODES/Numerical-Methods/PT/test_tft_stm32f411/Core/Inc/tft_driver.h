#ifndef TFT_DRIVER_H
#define TFT_DRIVER_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <string.h>

// ============================================================================
// CONFIGURACIÓN DE PANTALLA ST7735S/ILI9341
// ============================================================================

// Uncomment según la pantalla que uses
#define TFT_ST7735S      // 128x160
// #define TFT_ILI9341       // 240x320

#ifdef TFT_ST7735S
    #define TFT_WIDTH    128
    #define TFT_HEIGHT   160
#elif defined(TFT_ILI9341)
    #define TFT_WIDTH    240
    #define TFT_HEIGHT   320
#endif

#define TFT_BPP          16  // 16-bit color (RGB565)

// ============================================================================
// CONFIGURACIÓN DE PINES (ADAPTAR A TU PROYECTO)
// ============================================================================

// SPI Configuration
#define TFT_SPI          hspi1
extern SPI_HandleTypeDef hspi1;

// GPIO Pins
#define TFT_CS_GPIO_Port    GPIOA
#define TFT_CS_Pin          GPIO_PIN_4

#define TFT_DC_GPIO_Port    GPIOB
#define TFT_DC_Pin          GPIO_PIN_0

#define TFT_RST_GPIO_Port   GPIOB
#define TFT_RST_Pin         GPIO_PIN_1

#define TFT_BL_GPIO_Port    GPIOB
#define TFT_BL_Pin          GPIO_PIN_10

// Macros para control de pines
#define TFT_CS_LOW()        HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET)
#define TFT_CS_HIGH()       HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET)

#define TFT_DC_LOW()        HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_RESET)
#define TFT_DC_HIGH()       HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_SET)

#define TFT_RST_LOW()       HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_RESET)
#define TFT_RST_HIGH()      HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_SET)

#define TFT_BL_ON()         HAL_GPIO_WritePin(TFT_BL_GPIO_Port, TFT_BL_Pin, GPIO_PIN_SET)
#define TFT_BL_OFF()        HAL_GPIO_WritePin(TFT_BL_GPIO_Port, TFT_BL_Pin, GPIO_PIN_RESET)

// ============================================================================
// COMANDOS ST7735S
// ============================================================================
#define ST7735_SWRESET   0x01
#define ST7735_RDDID     0x04
#define ST7735_RDDST     0x09
#define ST7735_SLPIN     0x10
#define ST7735_SLPOUT    0x11
#define ST7735_PTLON     0x12
#define ST7735_NORON     0x13
#define ST7735_INVOFF    0x20
#define ST7735_INVON     0x21
#define ST7735_DISPOFF   0x28
#define ST7735_DISPON    0x29
#define ST7735_CASET     0x2A
#define ST7735_RASET     0x2B
#define ST7735_RAMWR     0x2C
#define ST7735_RAMRD     0x2E
#define ST7735_COLMOD    0x3A
#define ST7735_MADCTL    0x36
#define ST7735_FRMCTR1   0xB1
#define ST7735_FRMCTR2   0xB2
#define ST7735_FRMCTR3   0xB3
#define ST7735_INVCTR    0xB4
#define ST7735_PWCTR1    0xC0
#define ST7735_PWCTR2    0xC1
#define ST7735_PWCTR3    0xC2
#define ST7735_PWCTR4    0xC3
#define ST7735_PWCTR5    0xC4
#define ST7735_VMCTR1    0xC5
#define ST7735_GMCTRP1   0xE0
#define ST7735_GMCTRN1   0xE1

// ============================================================================
// COLORES RGB565
// ============================================================================
typedef struct {
    uint8_t r;  // 0-31 (5 bits)
    uint8_t g;  // 0-63 (6 bits)
    uint8_t b;  // 0-31 (5 bits)
} RGB565;

static inline uint16_t RGB565_COLOR(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

#define COLOR_BLACK       0x0000
#define COLOR_WHITE       0xFFFF
#define COLOR_RED         0xF800
#define COLOR_GREEN       0x07E0
#define COLOR_BLUE        0x001F
#define COLOR_YELLOW      0xFFE0
#define COLOR_CYAN        0x07FF
#define COLOR_MAGENTA     0xF81F
#define COLOR_GRAY        0x8410
#define COLOR_DARKGRAY    0x4208
#define COLOR_ORANGE      0xFD20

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
HAL_StatusTypeDef TFT_Init(void);
HAL_StatusTypeDef TFT_Reset(void);
void TFT_Backlight(uint8_t state);

/* Envío de datos */
void TFT_WriteCommand(uint8_t cmd);
void TFT_WriteData(uint8_t *data, uint16_t len);
void TFT_WriteData16(uint16_t data);

/* Control de área */
void TFT_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void TFT_FillScreen(uint16_t color);
void TFT_PushColor(uint16_t *colors, uint32_t len);

/* Framebuffer */
FrameBuffer* TFT_FramebufferCreate(void);
void TFT_FramebufferDestroy(FrameBuffer *fb);
void TFT_FramebufferClear(FrameBuffer *fb, uint16_t color);
void TFT_FramebufferSetPixel(FrameBuffer *fb, uint16_t x, uint16_t y, uint16_t color);
uint16_t TFT_FramebufferGetPixel(FrameBuffer *fb, uint16_t x, uint16_t y);
void TFT_FramebufferFlush(FrameBuffer *fb);

/* Primitivas de dibujo */
void TFT_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void TFT_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void TFT_DrawRectFilled(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void TFT_DrawCircle(int16_t xc, int16_t yc, int16_t radius, uint16_t color);
void TFT_DrawCircleFilled(int16_t xc, int16_t yc, int16_t radius, uint16_t color);
void TFT_DrawTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, 
                      int16_t x3, int16_t y3, uint16_t color);

#endif /* TFT_DRIVER_H */
