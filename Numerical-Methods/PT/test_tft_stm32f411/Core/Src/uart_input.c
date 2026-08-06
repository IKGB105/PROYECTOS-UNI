/**
 * @file uart_input.c
 * @brief Implementación de entrada UART con soporte para gráficas RLC
 */

#include "uart_input.h"
#include <stdint.h>
#include <stdlib.h>

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================

static GraphicCommand graphic_cmd = {0, 0.0f, 0, 20, 0};  // tiempo, sampling_points=20, flags
static uint8_t key_state = 0;  // Mantiene estado persistente de tecla
static uint8_t mode = 0;  // 0=WASD, 1=Gráfica
static char number_buffer[20] = {0};
static uint8_t number_index = 0;
static uint8_t command_type = 0;  // 0=tiempo, 'P'=puntos de muestreo

// ============================================================================
// FUNCIONES PÚBLICAS
// ============================================================================

void UART_Input_Init(void) {
    // Placeholder - UART será manejado por callbacks
}

InputCommand UART_Input_GetCommand(void) {
    InputCommand cmd = {0, 0};
    
    // Usar key_state en lugar de key_pressed para mantener persistencia
    // Solo procesar si hay una tecla activa
    if (key_state == 0) {
        return cmd;  // Sin comando
    }
    
    // Mapeo de teclas a comandos
    switch (key_state) {
        case 'W':
        case 'w':
            cmd.moveY = 50;  // Adelante rápido
            break;
        case 'S':
        case 's':
            cmd.moveY = -50;  // Atrás
            break;
        case 'A':
        case 'a':
            cmd.moveX = -60;  // Girar izquierda
            break;
        case 'D':
        case 'd':
            cmd.moveX = 60;   // Girar derecha
            break;
        case ' ':
            // Space = sin movimiento (pausa)
            cmd.moveY = 0;
            cmd.moveX = 0;
            break;
    }
    
    // Teclas numéricas para movimiento combo
    switch (key_state) {
        case '1':
            cmd.moveY = 30;   // Adelante lento
            cmd.moveX = -40;  // Girar izquierda
            break;
        case '2':
            cmd.moveY = 30;   // Adelante
            break;
        case '3':
            cmd.moveY = 30;   // Adelante
            cmd.moveX = 40;   // Girar derecha
            break;
        case '4':
            cmd.moveX = -80;  // Giro agresivo izquierda
            break;
        case '5':
            cmd.moveY = 0;    // Pausa
            cmd.moveX = 0;
            break;
        case '6':
            cmd.moveX = 80;   // Giro agresivo derecha
            break;
    }
    
    // Retornar comando sin limpiar - clave_state persiste hasta próximo comando
    return cmd;
}

GraphicCommand UART_Input_GetGraphicCommand(void) {
    GraphicCommand cmd = {0, 0.0f, 0, 20, 0};
    
    if (graphic_cmd.is_new || graphic_cmd.points_changed) {
        cmd = graphic_cmd;
        graphic_cmd.is_new = 0;
        graphic_cmd.points_changed = 0;
    }
    
    return cmd;
}

uint8_t UART_Input_GetMode(void) {
    return mode;
}

void UART_Input_ProcessChar(uint8_t c) {
    if (mode == 0) {
        // Modo WASD/Menú principal
        switch (c) {
            case 'W':
            case 'w':
                key_state = 'W';  // Mantiene estado
                break;
            case 'A':
            case 'a':
                key_state = 'A';  // Mantiene estado
                break;
            case 'S':
            case 's':
                key_state = 'S';  // Mantiene estado
                break;
            case 'D':
            case 'd':
                key_state = 'D';  // Mantiene estado
                break;
            case 'G':
            case 'g':
                // Cambiar a modo gráfica
                mode = 1;
                key_state = 0;  // Limpiar estado al cambiar modo
                number_index = 0;
                command_type = 0;
                graphic_cmd.time_value = 0.0005f;
                graphic_cmd.is_new = 1;
                return;
            default:
                // Ignorar otros caracteres en modo WASD
                break;
        }
    } else {
        // Modo gráfica RLC
        switch (c) {
            case 'A'...'Y':
                // Comandos de puntos: A=1, B=2, ..., Y=25
                int points = (c - 'A' + 1);  // A→1, B→2, ..., Y→25
                if (points >= 1 && points <= 25) {
                    graphic_cmd.sampling_points = (uint8_t)points;
                    graphic_cmd.points_changed = 1;
                }
                break;
                
            case 'a'...'y':
                // Igual pero minúsculas
                points = (c - 'a' + 1);
                if (points >= 1 && points <= 25) {
                    graphic_cmd.sampling_points = (uint8_t)points;
                    graphic_cmd.points_changed = 1;
                }
                break;
            
            case '+':
                // Incrementar tiempo en 0.5 ms (solo si no estamos acumulando número)
                if (number_index == 0) {
                    graphic_cmd.time_value += 0.0005f;
                    if (graphic_cmd.time_value > 0.010f) graphic_cmd.time_value = 0.010f;
                    graphic_cmd.is_new = 1;
                }
                break;
            
            case '-':
                // Decrementar tiempo en 0.5 ms (solo si no estamos acumulando número)
                // Si number_index > 0, es parte de un número decimal
                if (number_index == 0) {
                    graphic_cmd.time_value -= 0.0005f;
                    if (graphic_cmd.time_value < 0.00005f) graphic_cmd.time_value = 0.00005f;
                    graphic_cmd.is_new = 1;
                } else {
                    // Es parte de número decimal (acumular)
                    if (number_index < 19) {
                        number_buffer[number_index++] = c;
                    }
                }
                break;
                
            case '0'...'9':
            case '.':
                // Acumular en buffer para número decimal
                if (number_index < 19) {
                    number_buffer[number_index++] = c;
                }
                break;
                
            case '\r':
                // Enter/Return: finalizar número
                if (number_index > 0) {
                    number_buffer[number_index] = '\0';
                    graphic_cmd.time_value = atof(number_buffer);
                    graphic_cmd.is_new = 1;
                    number_index = 0;
                }
                break;
                
            case '\n':
                // Newline: también finaliza (algunos protocolos usan \r\n)
                if (number_index > 0) {
                    number_buffer[number_index] = '\0';
                    graphic_cmd.time_value = atof(number_buffer);
                    graphic_cmd.is_new = 1;
                    number_index = 0;
                }
                break;
                
            case 'Z':
            case 'z':
                // Volver a modo WASD
                mode = 0;
                number_index = 0;
                break;
            
            case ' ':
                // Ignorar espacios (pueden venir en el tiempo)
                break;
                
            default:
                // Ignorar otros caracteres
                break;
        }
    }
}

// ============================================================================
// CALLBACK DE UART
// ============================================================================

/**
 * Esta función será llamada desde stm32f4xx_it.c en USART2_IRQHandler
 * cuando se reciba un byte por UART
 */
void UART_ProcessByte(uint8_t byte) {
    UART_Input_ProcessChar(byte);
}
