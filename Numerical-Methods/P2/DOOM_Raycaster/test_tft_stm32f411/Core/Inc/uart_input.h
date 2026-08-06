/**
 * @file uart_input.h
 * @brief Manejo de entrada UART para controlar el raycaster
 * Protocolo simple: W/A/S/D=Movimiento, G=Gráfica RLC, T=Tiempo
 */

#ifndef UART_INPUT_H
#define UART_INPUT_H

#include <stdint.h>

// ============================================================================
// ESTRUCTURA DE ENTRADA
// ============================================================================

typedef struct {
    int16_t moveY;   // Movimiento adelante/atrás
    int16_t moveX;   // Rotación izquierda/derecha
} InputCommand;

typedef struct {
    uint8_t mode;      // 0=WASD, 1=Gráfica RLC
    float time_value;  // Valor de tiempo para evaluar
    uint8_t is_new;    // Flag si hay nuevo valor
    uint8_t sampling_points; // Número de puntos de muestreo (1-25)
    uint8_t points_changed;  // Flag si cambió el número de puntos
} GraphicCommand;

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

/**
 * Inicializa el sistema de entrada UART
 */
void UART_Input_Init(void);

/**
 * Procesa los comandos UART recibidos
 * @return: estructura con comandos de movimiento
 */
InputCommand UART_Input_GetCommand(void);

/**
 * Obtiene comando de gráfica RLC
 * @return: comando de gráfica
 */
GraphicCommand UART_Input_GetGraphicCommand(void);

/**
 * Obtiene modo actual (0=WASD, 1=Gráfica)
 */
uint8_t UART_Input_GetMode(void);

/**
 * Procesa un carácter recibido por UART
 * @param c: carácter recibido
 */
void UART_Input_ProcessChar(uint8_t c);

#endif // UART_INPUT_H
