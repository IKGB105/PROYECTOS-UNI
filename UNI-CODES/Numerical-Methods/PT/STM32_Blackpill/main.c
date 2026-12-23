/*
 * Métodos Numéricos con UART y LCD I2C para STM32 Blackpill
 * PROYECTO FINAL: Bisección + Gauss-Jordan
 * 
 * PARTE 1: Análisis de circuito RLC transitorio (Bisección)
 * Ecuación: f(R) = e^(-(R/2L)t) * cos[√(1/LC-(R/2L)²)t] - q/q0
 * Criterio: εs = (0.5 × 10^(2-n))%
 * 
 * PARTE 2: Análisis de mallas (Gauss-Jordan)
 * Sistema: [R][I] = [V] para 6 mallas
 * 
 * Autor: Iker Emiliano Garcia Barrera
 */

#include <stm32f4xx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "conf.h"
#include "comusart.h"
#include "lcdi2c.h"
#include "I2C.h"

// ===== CONFIGURACIÓN =====
#define USE_LCD 1  // 0 = Sin LCD, 1 = Con LCD
#define MAX_ITER 50
#define N_MALLAS 6

// Estructura para los parámetros de bisección
typedef struct {
    double a;
    double b;
    double tolerancia;
    int max_iteraciones;
    int cifras_significativas;
} ParametrosBiseccion;

// Estructura para sistema de ecuaciones (Gauss-Jordan)
typedef struct {
    int n;                          // Número de ecuaciones (6)
    double matriz[N_MALLAS][N_MALLAS+1];  // Matriz aumentada 6x7
    double corrientes[N_MALLAS];    // Vector solución I1...I6
} SistemaGaussJordan;

// Variables globales PARTE 1: Bisección RLC
// NOTA: tiempo y q_q0 son constantes fijas que deben coincidir con
// T_FIXED y QQ0_FIXED del ESP8266 (ESP32_Bridge_Arduino.ino).
double L_inductor = 0.001;      // Inductancia en Henrios
double C_capacitor = 0.000001;  // Capacitancia en Faradios
double q_q0 = 0.5;              // Relación de carga q/q0  (= QQ0_FIXED en ESP)
double tiempo = 0.00002;        // Tiempo en segundos      (= T_FIXED en ESP)
ParametrosBiseccion parametros = {0.0, 100.0, 0.0001, MAX_ITER, 4};

// Variables globales PARTE 2: Gauss-Jordan
SistemaGaussJordan sistema_mallas;
int modo_actual = 1;  // 1=Bisección, 2=Gauss-Jordan

// Buffer para recepción UART
char uart_buffer[100];
uint8_t buffer_index = 0;

// Prototipos de funciones - PARTE 1: Bisección
double funcion_RLC(double R);
void ejecutar_biseccion(void);

// Prototipos de funciones - PARTE 2: Gauss-Jordan
int gauss_jordan_resolver(SistemaGaussJordan *sistema);
int encontrar_pivote(SistemaGaussJordan *sistema, int fila);
void intercambiar_filas(SistemaGaussJordan *sistema, int fila1, int fila2);
void normalizar_fila(SistemaGaussJordan *sistema, int fila);
void eliminar_columna(SistemaGaussJordan *sistema, int fila_pivote);
void ejecutar_gauss_jordan(void);
void inicializar_matriz(void);

// Prototipos generales
void procesar_comando_uart(char* comando);
void mostrar_menu(void);
void limpiar_buffer(void);

int main(void) {
    // Inicializar periféricos
    confALL();
    delay_ms(100);
    
    #if USE_LCD
    // Inicializar LCD I2C (solo si está conectada)
#if USE_LCD
    Lcd_Init();
#endif // USE_LCD
    delay_ms(100);
    #endif
    
    // Inicializar matriz para Gauss-Jordan
    inicializar_matriz();
    
    #if USE_LCD
    // Mensaje de bienvenida en LCD
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Metodos Num.");
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("RLC + Mallas");
#endif // USE_LCD
    #endif
    
    // Mensaje de bienvenida por UART
    USART2_New_Line("");
    USART2_New_Line("=============================================");
    USART2_New_Line("   PROYECTO FINAL - METODOS NUMERICOS");
    USART2_New_Line("   BISECCION + GAUSS-JORDAN");
    USART2_New_Line("   STM32 Blackpill + ESP32 + LCD");
    USART2_New_Line("=============================================");
    USART2_New_Line("");
    
    mostrar_menu();

    while(1) {
        // Revisar si hay datos en UART
        if(USART2_Available()) {
            uint8_t received = USART2_Receivechar();
            
            // Echo del caracter
            USART2_Sendchar(received);
            
            // Si es Enter, procesar comando
            if(received == '\r' || received == '\n') {
                if(buffer_index > 0) {
                    uart_buffer[buffer_index] = '\0';
                    USART2_New_Line("");
                    procesar_comando_uart(uart_buffer);
                    limpiar_buffer();
                }
            }
            // Si es backspace
            else if(received == 8 || received == 127) {
                if(buffer_index > 0) {
                    buffer_index--;
                    USART2_SendString("\b \b");
                }
            }
            // Agregar al buffer
            else if(buffer_index < 99) {
                uart_buffer[buffer_index++] = received;
            }
        }
    }
}

void limpiar_buffer(void) {
    buffer_index = 0;
    memset(uart_buffer, 0, 100);
}

void mostrar_menu(void) {
    USART2_New_Line("=================================================");
    USART2_New_Line("              MENU DE COMANDOS");
    USART2_New_Line("=================================================");
    USART2_New_Line("");
    USART2_New_Line("--- PARTE 1: BISECCION (RLC Transitorio) ---");
    USART2_New_Line("  MODO 1              - Activar modo Biseccion");
    USART2_New_Line("  L <valor>           - Inductancia (Henry, ej: 0.001)");
    USART2_New_Line("  C <valor>           - Capacitancia (Farad, ej: 1e-6)");
    USART2_New_Line("  QQ0 <valor>         - Relacion q/q0 (ej: 0.5)");
    USART2_New_Line("  T <valor>           - Tiempo t (segundos, ej: 0.01)");
    USART2_New_Line("  INTERVALO <a> <b>   - Intervalo [a,b] Ohms");
    USART2_New_Line("  CIFRAS <n>          - Cifras significativas (calcula εs)");
    USART2_New_Line("  EJECUTAR            - Calcular R por biseccion");
    USART2_New_Line("");
    USART2_New_Line("--- PARTE 2: GAUSS-JORDAN (Analisis 6 Mallas) ---");
    USART2_New_Line("  MODO 2              - Activar modo Gauss-Jordan");
    USART2_New_Line("  M <f> <c> <valor>   - Matriz[fila][col]=valor (0-5)");
    USART2_New_Line("  V <f> <valor>       - Vector[fila]=valor (0-5)");
    USART2_New_Line("  RESET               - Limpiar matriz 6x6");
    USART2_New_Line("  MOSTRAR             - Ver matriz actual");
    USART2_New_Line("  RESOLVER            - Calcular I1...I6");
    USART2_New_Line("");
    USART2_New_Line("  MENU                - Mostrar este menu");
    USART2_New_Line("=================================================");
    USART2_New_Line("");
    USART2_New_Line("  f(R) = e^(-(R/2L)t)*cos[√(1/LC-(R/2L)²)t] - q/q0");
    USART2_New_Line("CRITERIO: εa ≤ εs = (0.5 × 10^(2-n))%");
    USART2_New_Line("");
}

void procesar_comando_uart(char* comando) {
    char cmd_type[20];
    char *token;
    
    // Obtener el primer token (comando)
    token = strtok(comando, " ");
    if(token == NULL) return;
    
    strcpy(cmd_type, token);
    
    // Convertir a mayúsculas
    for(int i = 0; cmd_type[i]; i++) {
        if(cmd_type[i] >= 'a' && cmd_type[i] <= 'z') {
            cmd_type[i] = cmd_type[i] - 32;
        }
    }
    
    // Procesar comando L (Inductancia)
    if(strcmp(cmd_type, "L") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            L_inductor = atof(token);
            char buffer[50];
            sprintf(buffer, "Inductancia L = %.6f H", L_inductor);
            USART2_New_Line(buffer);
            
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("L=");
#endif // USE_LCD
            char lcd_buf[15];
            sprintf(lcd_buf, "%.4fH", L_inductor);
#if USE_LCD
    Lcd_Send_String(lcd_buf);
#endif // USE_LCD
        }
    }
    // Procesar comando C (Capacitancia)
    else if(strcmp(cmd_type, "C") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            C_capacitor = atof(token);
            char buffer[50];
            sprintf(buffer, "Capacitancia C = %.9f F", C_capacitor);
            USART2_New_Line(buffer);
            
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("C=");
#endif // USE_LCD
            char lcd_buf[15];
            sprintf(lcd_buf, "%.6fF", C_capacitor);
#if USE_LCD
    Lcd_Send_String(lcd_buf);
#endif // USE_LCD
        }
    }
    // Procesar comando QQ0 (Relación q/q0)
    else if(strcmp(cmd_type, "QQ0") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            q_q0 = atof(token);
            char buffer[50];
            sprintf(buffer, "Relacion q/q0 = %.6f", q_q0);
            USART2_New_Line(buffer);
            
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("q/q0=");
#endif // USE_LCD
            char lcd_buf[10];
            sprintf(lcd_buf, "%.2f", q_q0);
#if USE_LCD
    Lcd_Send_String(lcd_buf);
#endif // USE_LCD
        }
    }
    // Procesar comando T (Tiempo)
    else if(strcmp(cmd_type, "T") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            tiempo = atof(token);
            char buffer[50];
            sprintf(buffer, "Tiempo t = %.6f s", tiempo);
            USART2_New_Line(buffer);
            
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("t=");
#endif // USE_LCD
            char lcd_buf[12];
            sprintf(lcd_buf, "%.4fs", tiempo);
#if USE_LCD
    Lcd_Send_String(lcd_buf);
#endif // USE_LCD
        }
    }
    // Procesar comando INTERVALO
    else if(strcmp(cmd_type, "INTERVALO") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            parametros.a = atof(token);
            token = strtok(NULL, " ");
            if(token != NULL) {
                parametros.b = atof(token);
                
                char buffer[50];
                sprintf(buffer, "Intervalo: [%.4f, %.4f]", parametros.a, parametros.b);
                USART2_New_Line(buffer);
                
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
                sprintf(buffer, "[%.1f,%.1f]", parametros.a, parametros.b);
#if USE_LCD
    Lcd_Send_String(buffer);
#endif // USE_LCD
            }
        }
    }
    // Procesar comando CIFRAS (Cifras significativas)
    else if(strcmp(cmd_type, "CIFRAS") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            parametros.cifras_significativas = atoi(token);
            // Calcular tolerancia: εs = (0.5 × 10^(2-n))%
            parametros.tolerancia = 0.5 * pow(10.0, 2.0 - parametros.cifras_significativas);
            
            char buffer[60];
            sprintf(buffer, "Cifras significativas n = %d", parametros.cifras_significativas);
            USART2_New_Line(buffer);
            sprintf(buffer, "Tolerancia εs = %.6f%%", parametros.tolerancia);
            USART2_New_Line(buffer);
            
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
            sprintf(buffer, "n=%d εs=%.2f%%", parametros.cifras_significativas, parametros.tolerancia);
#if USE_LCD
    Lcd_Send_String(buffer);
#endif // USE_LCD
        }
    }
    // Procesar comando EJECUTAR
    else if(strcmp(cmd_type, "EJECUTAR") == 0) {
        if(modo_actual == 1) {
            ejecutar_biseccion();
        } else {
            USART2_New_Line("Modo incorrecto. Use MODO 1 para Biseccion");
        }
    }
    // Procesar comando MODO
    else if(strcmp(cmd_type, "MODO") == 0) {
        token = strtok(NULL, " ");
        if(token != NULL) {
            int modo = atoi(token);
            if(modo == 1) {
                modo_actual = 1;
                USART2_New_Line(">>> MODO 1: BISECCION (RLC Transitorio)");
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("MODO: Bisec.");
#endif // USE_LCD
            } else if(modo == 2) {
                modo_actual = 2;
                USART2_New_Line(">>> MODO 2: GAUSS-JORDAN (6 Mallas)");
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("MODO: Mallas");
#endif // USE_LCD
            } else {
                USART2_New_Line("Modo invalido. Use 1 o 2");
            }
        }
    }
    // Procesar comando M (Matriz)
    else if(strcmp(cmd_type, "M") == 0) {
        if(modo_actual != 2) {
            USART2_New_Line("Use MODO 2 primero");
            return;
        }
        token = strtok(NULL, " ");
        int fila = atoi(token);
        token = strtok(NULL, " ");
        int col = atoi(token);
        token = strtok(NULL, " ");
        double valor = atof(token);
        
        if(fila >= 0 && fila < N_MALLAS && col >= 0 && col < N_MALLAS) {
            sistema_mallas.matriz[fila][col] = valor;
            char buffer[60];
            sprintf(buffer, "Matriz[%d][%d] = %.4f", fila, col, valor);
            USART2_New_Line(buffer);
        } else {
            USART2_New_Line("Indices fuera de rango (0-5)");
        }
    }
    // Procesar comando V (Vector de voltajes)
    else if(strcmp(cmd_type, "V") == 0) {
        if(modo_actual != 2) {
            USART2_New_Line("Use MODO 2 primero");
            return;
        }
        token = strtok(NULL, " ");
        int fila = atoi(token);
        token = strtok(NULL, " ");
        double valor = atof(token);
        
        if(fila >= 0 && fila < N_MALLAS) {
            sistema_mallas.matriz[fila][N_MALLAS] = valor;
            char buffer[60];
            sprintf(buffer, "Vector[%d] = %.4f V", fila, valor);
            USART2_New_Line(buffer);
        } else {
            USART2_New_Line("Indice fuera de rango (0-5)");
        }
    }
    // Procesar comando RESET
    else if(strcmp(cmd_type, "RESET") == 0) {
        if(modo_actual != 2) {
            USART2_New_Line("Use MODO 2 primero");
            return;
        }
        inicializar_matriz();
        USART2_New_Line("Matriz 6x6 reiniciada a ceros");
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Matriz Reset");
#endif // USE_LCD
    }
    // Procesar comando MOSTRAR
    else if(strcmp(cmd_type, "MOSTRAR") == 0) {
        if(modo_actual != 2) {
            USART2_New_Line("Use MODO 2 primero");
            return;
        }
        USART2_New_Line("");
        USART2_New_Line("=== MATRIZ AUMENTADA 6x7 ===");
        for(int i = 0; i < N_MALLAS; i++) {
            char linea[120];
            sprintf(linea, "[%6.2f %6.2f %6.2f %6.2f %6.2f %6.2f | %6.2f]",
                sistema_mallas.matriz[i][0], sistema_mallas.matriz[i][1],
                sistema_mallas.matriz[i][2], sistema_mallas.matriz[i][3],
                sistema_mallas.matriz[i][4], sistema_mallas.matriz[i][5],
                sistema_mallas.matriz[i][6]);
            USART2_New_Line(linea);
        }
        USART2_New_Line("");
    }
    // Procesar comando RESOLVER
    else if(strcmp(cmd_type, "RESOLVER") == 0) {
        if(modo_actual != 2) {
            USART2_New_Line("Use MODO 2 primero");
            return;
        }
        ejecutar_gauss_jordan();
    }
    // Procesar comando MENU
    else if(strcmp(cmd_type, "MENU") == 0) {
        mostrar_menu();
    }
    else {
        USART2_New_Line("Comando no reconocido. Escriba MENU para ver comandos.");
    }
}

// Función para circuito RLC transitorio
// f(R) = e^(-(R/2L)t) * cos[√(1/LC-(R/2L)²)t] - q/q0
double funcion_RLC(double R) {
    double exponente, termino_raiz, cos_argumento;
    
    // Exponente: -(R/2L)t
    exponente = -(R / (2.0 * L_inductor)) * tiempo;
    
    // Término dentro de la raíz: 1/LC - (R/2L)²
    termino_raiz = (1.0 / (L_inductor * C_capacitor)) - pow(R / (2.0 * L_inductor), 2.0);
    
    // Verificar subamortiguado (término de raíz debe ser positivo)
    if(termino_raiz < 0) {
        // Caso sobreamortiguado: simplificar sin coseno
        return exp(exponente) - q_q0;
    }
    
    // Argumento del coseno: √(1/LC - (R/2L)²) * t
    cos_argumento = sqrt(termino_raiz) * tiempo;
    
    // Función completa
    return exp(exponente) * cos(cos_argumento) - q_q0;
}

void ejecutar_biseccion(void) {
    // Verificar que L y C estén establecidos
    if(L_inductor <= 0 || C_capacitor <= 0) {
        USART2_New_Line("ERROR: Debe establecer L, C, q/q0 y t primero");
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Error: Params");
#endif // USE_LCD
        return;
    }
    
    USART2_New_Line("");
    USART2_New_Line("=== CALCULANDO RESISTENCIA RLC TRANSITORIO ===");
    char buffer[80];
    sprintf(buffer, "L = %.6e H", L_inductor);
    USART2_New_Line(buffer);
    sprintf(buffer, "C = %.6e F", C_capacitor);
    USART2_New_Line(buffer);
    sprintf(buffer, "q/q0 = %.6f", q_q0);
    USART2_New_Line(buffer);
    sprintf(buffer, "t = %.6f s", tiempo);
    USART2_New_Line(buffer);
    sprintf(buffer, "Intervalo: [%.4f, %.4f] Ohms", parametros.a, parametros.b);
    USART2_New_Line(buffer);
    sprintf(buffer, "Cifras significativas: %d", parametros.cifras_significativas);
    USART2_New_Line(buffer);
    sprintf(buffer, "Tolerancia εs = %.6f%%", parametros.tolerancia);
    USART2_New_Line(buffer);
    
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Calculando R");
#endif // USE_LCD
    
    // Algoritmo de bisección
    double a = parametros.a;
    double b = parametros.b;
    
    // Verificar que el intervalo sea válido (Teorema del Valor Intermedio)
    double fa = funcion_RLC(a);
    double fb = funcion_RLC(b);
    
    if(fa * fb >= 0) {
        USART2_New_Line("ERROR: El intervalo no es valido");
        USART2_New_Line("f(a) y f(b) deben tener signos opuestos");
        sprintf(buffer, "f(R=%.4f) = %.6e", a, fa);
        USART2_New_Line(buffer);
        sprintf(buffer, "f(R=%.4f) = %.6e", b, fb);
        USART2_New_Line(buffer);
        USART2_New_Line("Intente con otro intervalo");
        
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("ERROR:");
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("No valido");
#endif // USE_LCD
        return;
    }
    
    USART2_New_Line("Intervalo valido. Iniciando iteraciones...");
    USART2_New_Line("");
    sprintf(buffer, "Iter | %-12s | %-12s | %-12s | %-12s | εa(%%))", 
            "R_a", "R_b", "R_c", "f(R_c)");
    USART2_New_Line(buffer);
    USART2_New_Line("------------------------------------------------------------------------");
    
    // Algoritmo de bisección
    int convergio = 0;
    double c = 0.0;
    double fc = 0.0;
    double error_aproximado = 100.0;
    
    for(int i = 0; i < MAX_ITER; i++) {
        c = (a + b) / 2.0;
        fa = funcion_RLC(a);
        fc = funcion_RLC(c);
        
        // Calcular error aproximado: εa = |(b-a)/c| * 100%
        if(i > 0 && c != 0) {
            error_aproximado = fabs((b - a) / c) * 100.0;
        } else {
            error_aproximado = 100.0;
        }
        
        // Mostrar iteración por UART
        sprintf(buffer, "%3d  | %12.8f | %12.8f | %12.8f | %12.6e | %.6f", 
                i + 1, a, b, c, fc, error_aproximado);
        USART2_New_Line(buffer);
        
        // Actualizar LCD con la iteración actual
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
        sprintf(buffer, "Iter: %d", i + 1);
#if USE_LCD
    Lcd_Send_String(buffer);
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
        sprintf(buffer, "R=%.3f Ohm", c);
#if USE_LCD
    Lcd_Send_String(buffer);
#endif // USE_LCD
        
        // Verificar convergencia: εa ≤ εs
        if(error_aproximado <= parametros.tolerancia || fabs(fc) < 1e-10) {
            convergio = 1;
            USART2_New_Line("");
            USART2_New_Line("=== RESISTENCIA ENCONTRADA ===");
            sprintf(buffer, "R = %.10f Ohms", c);
            USART2_New_Line(buffer);
            sprintf(buffer, "f(R) = %.6e", fc);
            USART2_New_Line(buffer);
            sprintf(buffer, "Iteraciones: %d", i + 1);
            USART2_New_Line(buffer);
            sprintf(buffer, "Error aproximado εa = %.6f%%", error_aproximado);
            USART2_New_Line(buffer);
            sprintf(buffer, "Tolerancia εs = %.6f%%", parametros.tolerancia);
            USART2_New_Line(buffer);
            USART2_New_Line("ESTADO: ✓ CONVERGENCIA EXITOSA");
            USART2_New_Line("");
            
            // Calcular y mostrar valores teóricos
            double R_critica = 2.0 * sqrt(L_inductor / C_capacitor);
            sprintf(buffer, "R_critica teorica = %.6f Ohms", R_critica);
            USART2_New_Line(buffer);
            
            // Ciclar R+Iter <-> Ea+OK hasta que llegue nuevo comando UART
#if USE_LCD
            {
                char ln1[17], ln2[17];
                int pag = 0;
                while(!USART2_Available()) {
                    Lcd_Clear();
                    if(pag == 0) {
                        sprintf(ln1, "R=%.8f", c);
                        sprintf(ln2, "Iter: %d", i + 1);
                    } else {
                        sprintf(ln1, "Ea=%.5f%%", error_aproximado);
                        strcpy(ln2, "CONVERGIO OK");
                    }
                    Lcd_Send_String(ln1);
                    Lcd_SetCursor(1, 0);
                    Lcd_Send_String(ln2);
                    for(int d = 0; d < 20 && !USART2_Available(); d++) delay_ms(100);
                    pag ^= 1;
                }
            }
#endif // USE_LCD
            
            break;
        }
        
        // Actualizar intervalo
        if(fc * fa < 0) {
            b = c;
        } else {
            a = c;
        }
    }
    
    // Si salió del bucle sin converger
    if(!convergio) {
        USART2_New_Line("");
        USART2_New_Line("ADVERTENCIA: No convergio en 50 iteraciones");
        sprintf(buffer, "Mejor aproximacion: R = %.6f Ohms", c);
        USART2_New_Line(buffer);
        sprintf(buffer, "Error aproximado: %.6f%%", error_aproximado);
        USART2_New_Line(buffer);
        USART2_New_Line("ESTADO: ✗ NO CONVERGENCIA");
        USART2_New_Line("");
        
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("NO CONVERG");
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
        sprintf(buffer, "R~%.3f Ohm", c);
#if USE_LCD
    Lcd_Send_String(buffer);
#endif // USE_LCD
    }
}

// ============================================================
// PARTE 2: FUNCIONES GAUSS-JORDAN (6x6 MALLAS)
// ============================================================

void inicializar_matriz(void) {
    sistema_mallas.n = N_MALLAS;
    for(int i = 0; i < N_MALLAS; i++) {
        for(int j = 0; j <= N_MALLAS; j++) {
            sistema_mallas.matriz[i][j] = 0.0;
        }
        sistema_mallas.corrientes[i] = 0.0;
    }
}

int encontrar_pivote(SistemaGaussJordan *sistema, int fila) {
    int max_fila = fila;
    double max_val = fabs(sistema->matriz[fila][fila]);
    
    for(int i = fila + 1; i < sistema->n; i++) {
        if(fabs(sistema->matriz[i][fila]) > max_val) {
            max_val = fabs(sistema->matriz[i][fila]);
            max_fila = i;
        }
    }
    
    if(max_val < 1e-10) {
        return -1;  // Pivote cero (sistema singular)
    }
    
    return max_fila;
}

void intercambiar_filas(SistemaGaussJordan *sistema, int fila1, int fila2) {
    double temp;
    for(int j = 0; j <= sistema->n; j++) {
        temp = sistema->matriz[fila1][j];
        sistema->matriz[fila1][j] = sistema->matriz[fila2][j];
        sistema->matriz[fila2][j] = temp;
    }
}

void normalizar_fila(SistemaGaussJordan *sistema, int fila) {
    double pivote = sistema->matriz[fila][fila];
    
    if(fabs(pivote) < 1e-10) {
        return;  // Evitar division por cero
    }
    
    for(int j = 0; j <= sistema->n; j++) {
        sistema->matriz[fila][j] /= pivote;
    }
}

void eliminar_columna(SistemaGaussJordan *sistema, int fila_pivote) {
    for(int i = 0; i < sistema->n; i++) {
        if(i != fila_pivote) {
            double factor = sistema->matriz[i][fila_pivote];
            for(int j = 0; j <= sistema->n; j++) {
                sistema->matriz[i][j] -= factor * sistema->matriz[fila_pivote][j];
            }
        }
    }
}

int gauss_jordan_resolver(SistemaGaussJordan *sistema) {
    int fila_pivote;
    
    for(int col = 0; col < sistema->n; col++) {
        // Encontrar pivote
        fila_pivote = encontrar_pivote(sistema, col);
        
        if(fila_pivote == -1) {
            return 0;  // Sistema singular
        }
        
        // Intercambiar filas si es necesario
        if(fila_pivote != col) {
            intercambiar_filas(sistema, col, fila_pivote);
        }
        
        // Normalizar fila pivote
        normalizar_fila(sistema, col);
        
        // Eliminar columna
        eliminar_columna(sistema, col);
    }
    
    // Extraer soluciones
    for(int i = 0; i < sistema->n; i++) {
        sistema->corrientes[i] = sistema->matriz[i][sistema->n];
    }
    
    return 1;  // Exito
}

void ejecutar_gauss_jordan(void) {
    char buffer[100];
    
    USART2_New_Line("");
    USART2_New_Line("=== RESOLVIENDO SISTEMA 6x6 (GAUSS-JORDAN) ===");
    USART2_New_Line("");
    USART2_New_Line("Matriz Inicial:");
    
    // Mostrar matriz inicial
    for(int i = 0; i < N_MALLAS; i++) {
        sprintf(buffer, "[%6.2f %6.2f %6.2f %6.2f %6.2f %6.2f | %6.2f]",
            sistema_mallas.matriz[i][0], sistema_mallas.matriz[i][1],
            sistema_mallas.matriz[i][2], sistema_mallas.matriz[i][3],
            sistema_mallas.matriz[i][4], sistema_mallas.matriz[i][5],
            sistema_mallas.matriz[i][6]);
        USART2_New_Line(buffer);
    }
    
    // Actualizar LCD
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Calculando...");
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Gauss-Jordan");
#endif // USE_LCD
    
    // Resolver sistema
    int resultado = gauss_jordan_resolver(&sistema_mallas);
    
    if(resultado == 0) {
        USART2_New_Line("");
        USART2_New_Line("ERROR: Sistema singular (sin solucion unica)");
        USART2_New_Line("");
        
#if USE_LCD
    Lcd_Clear();
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("ERROR:");
#endif // USE_LCD
#if USE_LCD
    Lcd_SetCursor(1, 0);
#endif // USE_LCD
#if USE_LCD
    Lcd_Send_String("Singular");
#endif // USE_LCD
        return;
    }
    
    // Mostrar resultados
    USART2_New_Line("");
    USART2_New_Line("=== CORRIENTES DE MALLA ===");
    
    for(int i = 0; i < N_MALLAS; i++) {
        sprintf(buffer, "  I%d = %10.6f A", i+1, sistema_mallas.corrientes[i]);
        USART2_New_Line(buffer);
    }
    
    USART2_New_Line("");
    USART2_New_Line("ESTADO: ✓ SOLUCION ENCONTRADA");
    USART2_New_Line("");
    
    // Ciclar I1-I2 -> I3-I4 -> I5-I6 indefinidamente hasta nuevo comando UART
#if USE_LCD
    {
        int par = 0;
        while(!USART2_Available()) {
            int idx = par * 2;
            char lin1[17], lin2[17];
            sprintf(lin1, "I%d=%7.4fA", idx + 1, sistema_mallas.corrientes[idx]);
            sprintf(lin2, "I%d=%7.4fA", idx + 2, sistema_mallas.corrientes[idx + 1]);
            Lcd_Clear();
            Lcd_Send_String(lin1);
            Lcd_SetCursor(1, 0);
            Lcd_Send_String(lin2);
            for(int d = 0; d < 20 && !USART2_Available(); d++) delay_ms(100);
            par = (par + 1) % 3;
        }
    }
#endif // USE_LCD
}
