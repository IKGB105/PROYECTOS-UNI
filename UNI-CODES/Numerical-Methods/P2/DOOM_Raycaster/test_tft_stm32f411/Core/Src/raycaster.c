/**
 * @file raycaster.c
 * @brief Implementación del motor de raycasting
 */

#include "raycaster.h"
#include "st7735.h"
#include <string.h>
#include <math.h>

// ============================================================================
// MAPA DEL LABERINTO (16x16)
// 0 = aire, 1-9 = paredes
// ============================================================================

static const uint8_t DOOM_MAP[MAP_HEIGHT][MAP_WIDTH] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,0,0,2,2,2,0,0,0,0,1},
    {1,0,1,0,1,0,3,0,2,0,2,0,1,1,0,1},
    {1,0,1,0,1,0,3,0,2,2,2,0,1,0,0,1},
    {1,0,0,0,0,0,3,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,4,4,4,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,4,0,4,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,4,4,4,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,5,5,5,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,5,0,5,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,5,5,5,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

// Colores para diferentes tipos de paredes
static const uint16_t WALL_COLORS[] = {
    0x0000,  // 0: negro (no usado)
    0xF800,  // 1: rojo
    0x07E0,  // 2: verde
    0x001F,  // 3: azul
    0xFFE0,  // 4: amarillo
    0xF81F,  // 5: magenta
    0x07FF,  // 6: cyan
    0xFFFF,  // 7: blanco
    0x8410,  // 8: gris
    0xFC00,  // 9: naranja
};

// ============================================================================
// ESTADO GLOBAL
// ============================================================================

static Player player = {
    .x = 512.0f,        // Centro del mapa (8 * 64)
    .y = 512.0f,
    .angle = 0.0f,
    .vx = 0.0f,
    .vy = 0.0f
};

static RenderConfig render_config;
static uint16_t column_buffer[ST7735_HEIGHT];  // Buffer para una columna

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
// FUNCIONES DE MAPA
// ============================================================================

uint8_t Raycaster_GetMapTile(int mapX, int mapY) {
    if (mapX < 0 || mapX >= MAP_WIDTH || mapY < 0 || mapY >= MAP_HEIGHT) {
        return 1;  // Fuera de mapa = pared
    }
    return DOOM_MAP[mapY][mapX];
}

// ============================================================================
// RAYCASTING
// ============================================================================

/**
 * Castea un rayo y retorna la distancia y color
 */
static RayHit Raycaster_CastSingleRay(float angle) {
    RayHit hit;
    hit.distance = RENDER_DISTANCE;
    hit.color = render_config.wall_color;
    
    float sin_a = fast_sin(angle);
    float cos_a = fast_cos(angle);
    
    // Casting en pasos (DDA-like)
    float step = 10.0f;  // Paso de búsqueda
    float dist = 0.0f;
    
    for (dist = 0; dist < RENDER_DISTANCE; dist += step) {
        float x = player.x + cos_a * dist;
        float y = player.y + sin_a * dist;
        
        int mapX = (int)(x / TILE_SIZE);
        int mapY = (int)(y / TILE_SIZE);
        
        uint8_t tile = Raycaster_GetMapTile(mapX, mapY);
        if (tile != 0) {
            hit.distance = dist;
            hit.color = WALL_COLORS[tile % 10];
            break;
        }
    }
    
    // Aplicar corrección de distorsión (Fish-eye correction)
    float diff = angle - player.angle;
    hit.distance *= cosf(diff);
    
    // Calcular altura de pared
    hit.height = (int)(ST7735_HEIGHT * TILE_SIZE / hit.distance);
    if (hit.height > ST7735_HEIGHT) hit.height = ST7735_HEIGHT;
    
    return hit;
}

float Raycaster_CastRay(float angle) {
    RayHit hit = Raycaster_CastSingleRay(angle);
    return hit.distance;
}

// ============================================================================
// RENDERIZADO
// ============================================================================

void Raycaster_Render(void) {
    // Renderizar en ESTILO ASCII - Mini-mapa del laberinto
    
    float fov_rad = DEG_TO_RAD(FOV_DEGREES);
    
    // Limpiar buffer
    for (int i = 0; i < ST7735_HEIGHT; i++) {
        column_buffer[i] = render_config.ceiling_color;
    }
    
    // Renderizar solo línea de horizonte y paredes como barras simples
    // Efecto tipo vista desde arriba ASCII
    
    for (int col = 0; col < SCREEN_WIDTH; col++) {
        float angle_offset = (float)(col - SCREEN_WIDTH / 2) * fov_rad / SCREEN_WIDTH;
        float ray_angle = player.angle + angle_offset;
        
        RayHit hit = Raycaster_CastSingleRay(ray_angle);
        
        int wall_height = hit.height;
        int wall_top = (ST7735_HEIGHT - wall_height) / 2;
        int wall_bottom = wall_top + wall_height;
        
        // Sombreado por distancia con estilo ASCII
        uint16_t wall_color = hit.color;
        if (hit.distance > 1000.0f) {
            wall_color = render_config.wall_dark_color;  // Verde oscuro para lejos
        }
        
        // Renderizar columna con barras simples (estilo ASCII)
        for (int row = 0; row < ST7735_HEIGHT; row++) {
            if (row < wall_top) {
                // Techo negro
                column_buffer[row] = render_config.ceiling_color;
            } else if (row >= wall_bottom) {
                // Piso negro
                column_buffer[row] = render_config.floor_color;
            } else {
                // Pared - verde con variaciones por profundidad
                if (hit.distance < 200.0f) {
                    column_buffer[row] = 0x07E0;  // Verde brillante (cerca)
                } else if (hit.distance < 500.0f) {
                    column_buffer[row] = 0x0600;  // Verde medio
                } else {
                    column_buffer[row] = 0x0400;  // Verde oscuro (lejos)
                }
            }
        }
        
        // Dibujar columna
        ST7735_DrawColumn(col, column_buffer);
    }
}

// ============================================================================
// ACTUALIZACIÓN DEL MOTOR
// ============================================================================

void Raycaster_Update(int16_t moveY, int16_t moveX) {
    // Velocidad máxima de movimiento
    float move_speed = 5.0f;
    float rotate_speed = 0.1f;
    
    // Aplicar movimiento (adelante/atrás)
    if (moveY != 0) {
        float direction = (moveY > 0) ? 1.0f : -1.0f;
        player.x += fast_cos(player.angle) * move_speed * direction;
        player.y += fast_sin(player.angle) * move_speed * direction;
    }
    
    // Aplicar rotación
    if (moveX != 0) {
        float direction = (moveX > 0) ? 1.0f : -1.0f;
        player.angle += rotate_speed * direction;
        
        // Normalizar ángulo
        while (player.angle > 2 * 3.14159265f) player.angle -= 2 * 3.14159265f;
        while (player.angle < 0) player.angle += 2 * 3.14159265f;
    }
    
    // Colisiones simples: no atravesar paredes
    int mapX = (int)(player.x / TILE_SIZE);
    int mapY = (int)(player.y / TILE_SIZE);
    
    if (Raycaster_GetMapTile(mapX, mapY) != 0) {
        // Revertir movimiento
        player.x -= fast_cos(player.angle) * move_speed;
        player.y -= fast_sin(player.angle) * move_speed;
    }
}

// ============================================================================
// INICIALIZACIÓN
// ============================================================================

void Raycaster_Init(RenderConfig config) {
    render_config = config;
    player.x = 512.0f;
    player.y = 512.0f;
    player.angle = 0.0f;
}

// ============================================================================
// GETTERS
// ============================================================================

Player* Raycaster_GetPlayer(void) {
    return &player;
}
