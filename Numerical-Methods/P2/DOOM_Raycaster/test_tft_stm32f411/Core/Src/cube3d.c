/**
 * @file cube3d.c
 * @brief Cubo 3D rotativo controlado con joystick
 */

#include "cube3d.h"
#include "st7735.h"
#include <math.h>
#include <string.h>

// ============================================================================
// ESTRUCTURA 3D DEL CUBO
// ============================================================================

// Vértices del cubo unitario centrado en origen
static const float CUBE_VERTICES[8][3] = {
    {-1, -1, -1},  // 0
    { 1, -1, -1},  // 1
    { 1,  1, -1},  // 2
    {-1,  1, -1},  // 3
    {-1, -1,  1},  // 4
    { 1, -1,  1},  // 5
    { 1,  1,  1},  // 6
    {-1,  1,  1},  // 7
};

// Aristas del cubo (pares de índices de vértices)
static const uint8_t CUBE_EDGES[12][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0},  // cara frontal
    {4, 5}, {5, 6}, {6, 7}, {7, 4},  // cara trasera
    {0, 4}, {1, 5}, {2, 6}, {3, 7},  // aristas laterales
};

// ============================================================================
// ESTADO GLOBAL
// ============================================================================

typedef struct {
    float rotX;      // Rotación en eje X
    float rotY;      // Rotación en eje Y
    float rotZ;      // Rotación en eje Z
} CubeState;

static CubeState cube_state = {0.0f, 0.0f, 0.0f};

// Vértices proyectados
static int16_t projected_vertices[8][2];

// ============================================================================
// MATEMÁTICAS
// ============================================================================

#define DEG_TO_RAD(deg) ((deg) * 3.14159265f / 180.0f)
#define RAD_TO_DEG(rad) ((rad) * 180.0f / 3.14159265f)

static inline float fast_sin(float rad) {
    return sinf(rad);
}

static inline float fast_cos(float rad) {
    return cosf(rad);
}

// ============================================================================
// ROTACIONES 3D
// ============================================================================

/**
 * Multiplica matriz de rotación X por vector
 */
static void RotateX(float *x, float *y, float *z, float angle) {
    float cos_a = fast_cos(angle);
    float sin_a = fast_sin(angle);
    
    float new_y = (*y) * cos_a - (*z) * sin_a;
    float new_z = (*y) * sin_a + (*z) * cos_a;
    
    *y = new_y;
    *z = new_z;
}

/**
 * Multiplica matriz de rotación Y por vector
 */
static void RotateY(float *x, float *y, float *z, float angle) {
    float cos_a = fast_cos(angle);
    float sin_a = fast_sin(angle);
    
    float new_x = (*x) * cos_a + (*z) * sin_a;
    float new_z = -(*x) * sin_a + (*z) * cos_a;
    
    *x = new_x;
    *z = new_z;
}

/**
 * Multiplica matriz de rotación Z por vector
 */
static void RotateZ(float *x, float *y, float *z, float angle) {
    float cos_a = fast_cos(angle);
    float sin_a = fast_sin(angle);
    
    float new_x = (*x) * cos_a - (*y) * sin_a;
    float new_y = (*x) * sin_a + (*y) * cos_a;
    
    *x = new_x;
    *y = new_y;
}

// ============================================================================
// PROYECCIÓN 3D A 2D
// ============================================================================

/**
 * Proyecta punto 3D a pantalla 2D
 */
static void Project3DTo2D(float x, float y, float z, int16_t *px, int16_t *py) {
    // Distancia focal simple
    float focal = 80.0f;
    float scale = focal / (z + 5.0f);  // +5 para que el cubo no salga del origen
    
    // Centro de pantalla
    int center_x = ST7735_WIDTH / 2;
    int center_y = ST7735_HEIGHT / 2;
    
    *px = center_x + (int16_t)(x * scale);
    *py = center_y + (int16_t)(y * scale);
    
    // Clamp a pantalla
    if (*px < 0) *px = 0;
    if (*px >= ST7735_WIDTH) *px = ST7735_WIDTH - 1;
    if (*py < 0) *py = 0;
    if (*py >= ST7735_HEIGHT) *py = ST7735_HEIGHT - 1;
}

// ============================================================================
// DIBUJO
// ============================================================================

/**
 * Dibuja línea de Bresenham
 */
static void DrawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int sx = (x1 > x0) ? 1 : -1;
    int sy = (y1 > y0) ? 1 : -1;
    int err = dx - dy;
    
    int x = x0, y = y0;
    
    while (1) {
        ST7735_DrawPixel(x, y, color);
        
        if (x == x1 && y == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

// ============================================================================
// API PÚBLICA
// ============================================================================

void Cube3D_Init(void) {
    cube_state.rotX = 0.0f;
    cube_state.rotY = 0.0f;
    cube_state.rotZ = 0.0f;
}

void Cube3D_Update(float deltaX, float deltaY) {
    // Actualizar rotaciones basadas en entrada (joystick)
    // deltaX y deltaY son valores normalizados [-1, 1]
    
    cube_state.rotY += deltaX * 0.05f;  // Rotación en Y con eje X del joystick
    cube_state.rotX += deltaY * 0.05f;  // Rotación en X con eje Y del joystick
    
    // Normalizar ángulos
    if (cube_state.rotX > 2 * 3.14159265f) cube_state.rotX -= 2 * 3.14159265f;
    if (cube_state.rotX < 0) cube_state.rotX += 2 * 3.14159265f;
    if (cube_state.rotY > 2 * 3.14159265f) cube_state.rotY -= 2 * 3.14159265f;
    if (cube_state.rotY < 0) cube_state.rotY += 2 * 3.14159265f;
}

void Cube3D_Render(void) {
    // Limpiar pantalla
    ST7735_FillScreen(0x0000);  // Negro
    
    // Transformar y proyectar cada vértice
    for (int i = 0; i < 8; i++) {
        float x = CUBE_VERTICES[i][0] * 2.0f;  // Escalar (muy pequeño)
        float y = CUBE_VERTICES[i][1] * 2.0f;
        float z = CUBE_VERTICES[i][2] * 2.0f;
        
        // Aplicar rotaciones
        RotateX(&x, &y, &z, cube_state.rotX);
        RotateY(&x, &y, &z, cube_state.rotY);
        RotateZ(&x, &y, &z, cube_state.rotZ);
        
        // Proyectar a 2D
        Project3DTo2D(x, y, z, &projected_vertices[i][0], &projected_vertices[i][1]);
    }
    
    // Dibujar aristas
    uint16_t edge_color = 0x07FF;  // Cyan
    for (int i = 0; i < 12; i++) {
        uint8_t v0 = CUBE_EDGES[i][0];
        uint8_t v1 = CUBE_EDGES[i][1];
        
        DrawLine(
            projected_vertices[v0][0],
            projected_vertices[v0][1],
            projected_vertices[v1][0],
            projected_vertices[v1][1],
            edge_color
        );
    }
    
    // Dibujar vértices como pequeños puntos
    uint16_t vertex_color = 0xFFFF;  // Blanco
    for (int i = 0; i < 8; i++) {
        int16_t vx = projected_vertices[i][0];
        int16_t vy = projected_vertices[i][1];
        
        // Dibujar punto de 2x2 píxeles
        ST7735_DrawPixel(vx, vy, vertex_color);
        if (vx + 1 < ST7735_WIDTH) ST7735_DrawPixel(vx + 1, vy, vertex_color);
        if (vy + 1 < ST7735_HEIGHT) ST7735_DrawPixel(vx, vy + 1, vertex_color);
        if (vx + 1 < ST7735_WIDTH && vy + 1 < ST7735_HEIGHT) 
            ST7735_DrawPixel(vx + 1, vy + 1, vertex_color);
    }
}

void Cube3D_SetRotation(float rotX, float rotY, float rotZ) {
    cube_state.rotX = rotX;
    cube_state.rotY = rotY;
    cube_state.rotZ = rotZ;
}

void Cube3D_GetRotation(float *rotX, float *rotY, float *rotZ) {
    *rotX = cube_state.rotX;
    *rotY = cube_state.rotY;
    *rotZ = cube_state.rotZ;
}
