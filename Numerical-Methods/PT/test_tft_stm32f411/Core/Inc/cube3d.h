/**
 * @file cube3d.h
 * @brief Header para cubo 3D rotativo
 */

#ifndef CUBE3D_H
#define CUBE3D_H

#include <stdint.h>

/**
 * Inicializa el cubo 3D
 */
void Cube3D_Init(void);

/**
 * Actualiza rotación basada en entrada
 * @param deltaX: movimiento eje X [-1, 1]
 * @param deltaY: movimiento eje Y [-1, 1]
 */
void Cube3D_Update(float deltaX, float deltaY);

/**
 * Renderiza el cubo 3D
 */
void Cube3D_Render(void);

/**
 * Establece rotación explícita
 */
void Cube3D_SetRotation(float rotX, float rotY, float rotZ);

/**
 * Obtiene rotación actual
 */
void Cube3D_GetRotation(float *rotX, float *rotY, float *rotZ);

#endif // CUBE3D_H
