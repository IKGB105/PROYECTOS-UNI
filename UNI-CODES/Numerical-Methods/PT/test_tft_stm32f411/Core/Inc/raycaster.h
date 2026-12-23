/**
 * @file raycaster.h
 * @brief Motor de raycasting tipo Doom para STM32F411CE
 */

#ifndef RAYCASTER_H
#define RAYCASTER_H

#include <stdint.h>
#include <math.h>

// ============================================================================
// CONFIGURACIÓN DEL MOTOR
// ============================================================================

#define MAP_WIDTH       16
#define MAP_HEIGHT      16
#define TILE_SIZE       64      // Unidades virtuales

#define SCREEN_WIDTH    160
#define FOV_DEGREES     60      // Campo de visión
#define RENDER_DISTANCE 2000    // Máxima distancia de rendering

// ============================================================================
// TIPOS
// ============================================================================

typedef struct {
    float x;
    float y;
    float angle;        // En radianes
    float vx;
    float vy;
} Player;

typedef struct {
    uint16_t ceiling_color;
    uint16_t floor_color;
    uint16_t wall_color;
    uint16_t wall_dark_color;  // Sombra en paredes lejanas
} RenderConfig;

typedef struct {
    float distance;
    uint16_t color;
    int height;
} RayHit;

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

/**
 * Inicializa el motor de raycasting
 * @param config: configuración de colores
 */
void Raycaster_Init(RenderConfig config);

/**
 * Actualiza el estado del jugador
 * @param moveY: velocidad hacia adelante/atrás (-100 a 100)
 * @param moveX: velocidad de giro (-100 a 100)
 */
void Raycaster_Update(int16_t moveY, int16_t moveX);

/**
 * Renderiza un frame completo
 * Debe llamarse a través de ST7735_DrawColumn()
 */
void Raycaster_Render(void);

/**
 * Obtiene la posición del jugador
 */
Player* Raycaster_GetPlayer(void);

/**
 * Castea un rayo y retorna la distancia al obstáculo
 * @param angle: ángulo del rayo en radianes
 * @return: distancia, 0 si no hay obstáculo
 */
float Raycaster_CastRay(float angle);

/**
 * Obtiene el tipo de muro en una posición
 * @param mapX: coordenada X del mapa
 * @param mapY: coordenada Y del mapa
 * @return: tipo de muro (0 = vacío, 1+ = pared)
 */
uint8_t Raycaster_GetMapTile(int mapX, int mapY);

#endif // RAYCASTER_H
