#ifndef TFT_TEST_H
#define TFT_TEST_H

#include "tft_driver.h"

// ============================================================================
// FUNCIONES DE PRUEBA
// ============================================================================

void test_init_screen(void);
void test_colors(FrameBuffer *fb);
void test_lines(FrameBuffer *fb);
void test_rectangles(FrameBuffer *fb);
void test_circles(FrameBuffer *fb);
void test_pattern(FrameBuffer *fb);
void test_animation(FrameBuffer *fb);

#endif /* TFT_TEST_H */
