/*
 * TEST LCD I2C - STM32 Blackpill
 * ================================
 * Prueba completa de la pantalla LCD 16x2 con módulo PCF8574
 *
 * Conexiones:
 *   LCD SDA → PB7
 *   LCD SCL → PB6
 *   LCD VCC → 5V
 *   LCD GND → GND
 *
 * Dirección I2C: 0x27 (jumpers A0/A1/A2 en GND)
 *
 * USO: Reemplaza temporalmente main.c en Keil con este archivo
 *      para verificar que la LCD funciona antes de usar el proyecto completo.
 *      Compila solo este archivo (excluye main.c del build).
 */

#include <stm32f4xx.h>
#include <stdio.h>
#include <string.h>
#include "conf.h"
#include "comusart.h"
#include "lcdi2c.h"
#include "I2C.h"

int main(void) {
    // Inicializar periféricos (RCC, GPIO, USART, I2C)
    confALL();
    delay_ms(500);  // Esperar estabilización de alimentación de la LCD

    // ===== INICIALIZAR LCD =====
    Lcd_Init();
    delay_ms(100);

    // ===== TEST 1: Mensaje de bienvenida =====
    Lcd_Clear();
    Lcd_SetCursor(0, 0);
    Lcd_Send_String("Hola STM32!");
    Lcd_SetCursor(1, 0);
    Lcd_Send_String("LCD OK :)");

    // Reportar por UART también
    USART2_New_Line("=== TEST LCD I2C ===");
    USART2_New_Line("TEST 1: Hola STM32! / LCD OK :)");

    delay_ms(2000);

    // ===== TEST 2: Todos los caracteres alfanuméricos =====
    Lcd_Clear();
    Lcd_SetCursor(0, 0);
    Lcd_Send_String("ABCDEFGHIJKLMNOP");
    Lcd_SetCursor(1, 0);
    Lcd_Send_String("0123456789+-=. ");
    USART2_New_Line("TEST 2: Caracteres alfanumericos");
    delay_ms(2000);

    // ===== TEST 3: Cursor en distintas posiciones =====
    Lcd_Clear();
    Lcd_SetCursor(0, 0);
    Lcd_Send_String("Pos(0,0)");
    Lcd_SetCursor(0, 8);
    Lcd_Send_String("Pos(0,8)");
    Lcd_SetCursor(1, 0);
    Lcd_Send_String("Pos(1,0)");
    Lcd_SetCursor(1, 8);
    Lcd_Send_String("Pos(1,8)");
    USART2_New_Line("TEST 3: Posicionamiento de cursor");
    delay_ms(2000);

    // ===== TEST 4: Números con sprintf =====
    char buf[17];
    Lcd_Clear();
    Lcd_SetCursor(0, 0);
    Lcd_Send_String("R = 63.2456 Ohm");
    Lcd_SetCursor(1, 0);
    sprintf(buf, "Iter: %d  OK", 12);
    Lcd_Send_String(buf);
    USART2_New_Line("TEST 4: Numeros con sprintf");
    delay_ms(2000);

    // ===== TEST 5: Contador en tiempo real =====
    USART2_New_Line("TEST 5: Contador (10 seg)...");
    for(int i = 0; i <= 10; i++) {
        Lcd_Clear();
        Lcd_SetCursor(0, 0);
        Lcd_Send_String("Contador:");
        Lcd_SetCursor(1, 0);
        sprintf(buf, "  %d / 10", i);
        Lcd_Send_String(buf);

        char uart_buf[30];
        sprintf(uart_buf, "  Contador: %d/10", i);
        USART2_New_Line(uart_buf);
        delay_ms(1000);
    }

    // ===== TEST 6: Resultado final =====
    Lcd_Clear();
    Lcd_SetCursor(0, 0);
    Lcd_Send_String("  TEST COMPLETO ");
    Lcd_SetCursor(1, 0);
    Lcd_Send_String("   LCD = OK!    ");
    USART2_New_Line("=== TODOS LOS TESTS COMPLETADOS ===");
    USART2_New_Line("La LCD funciona correctamente.");
    USART2_New_Line("Puedes compilar main.c con USE_LCD 1");

    // Parpadeo final para confirmar
    while(1) {
        Lcd_Clear();
        delay_ms(400);
        Lcd_SetCursor(0, 0);
        Lcd_Send_String("  LCD I2C OK!   ");
        Lcd_SetCursor(1, 0);
        Lcd_Send_String(" Metodos Num.   ");
        delay_ms(600);
    }
}
