#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Estructura para parametros de la ecuacion diferencial
typedef struct {
    double t0;               // Tiempo inicial
    double y0;               // Condicion inicial
    double h;                // Paso de integracion
    int N;                   // Numero de pasos
    int tipo_ecuacion;       // Tipo de ecuacion diferencial
} ParametrosODE;

// Estructura para almacenar resultados
typedef struct {
    double tiempo[1000];     // Tiempos t_n
    double valor[1000];      // Valores y_n
    int pasos;               // Numero de pasos realizados
} ResultadosODE;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void mostrar_menu_principal(int *opcion);
void solicitar_parametros(ParametrosODE *params);
void mostrar_ecuaciones_disponibles();
int seleccionar_ecuacion();
void mostrar_ecuacion_seleccionada(int tipo_ecuacion);

// Evaluacion de funciones f(t, y)
double evaluar_funcion(double t, double y, int tipo_ecuacion);

// Metodos de Runge-Kutta de segundo orden
void metodo_heun(ParametrosODE params, ResultadosODE *resultados);
void metodo_punto_medio(ParametrosODE params, ResultadosODE *resultados);
void metodo_ralston(ParametrosODE params, ResultadosODE *resultados);

// Funciones auxiliares
int validar_parametros(ParametrosODE params);
void imprimir_tabla_resultados(ResultadosODE *resultados);
int verificar_nan_inf(double valor);
void pausar_programa();

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    int opcion = 0;
    ParametrosODE parametros;
    ResultadosODE resultados;

    mostrar_encabezado();

    while(1) {
        mostrar_menu_principal(&opcion);

        if(opcion == 1) {
            // Metodo de Heun
            solicitar_parametros(&parametros);
            if(validar_parametros(parametros)) {
                metodo_heun(parametros, &resultados);
                imprimir_tabla_resultados(&resultados);
            }
            pausar_programa();
        }
        else if(opcion == 2) {
            // Metodo de Punto Medio con Corrector
            solicitar_parametros(&parametros);
            if(validar_parametros(parametros)) {
                metodo_punto_medio(parametros, &resultados);
                imprimir_tabla_resultados(&resultados);
            }
            pausar_programa();
        }
        else if(opcion == 3) {
            // Metodo de Ralston
            solicitar_parametros(&parametros);
            if(validar_parametros(parametros)) {
                metodo_ralston(parametros, &resultados);
                imprimir_tabla_resultados(&resultados);
            }
            pausar_programa();
        }
        else if(opcion == 4) {
            printf("\n¡Hasta luego!\n");
            break;
        }
        else {
            printf("\nOpcion invalida. Intente de nuevo.\n");
        }
    }

    return 0;
}

// ==================== IMPLEMENTACION DE FUNCIONES ====================

void mostrar_encabezado() {
    printf("\n");
    printf("#################################################################\n");
    printf("#  TAREA METODOS NUMERICOS: ECUACIONES DIFERENCIALES          #\n");
    printf("#   RUNGE-KUTTA DE SEGUNDO ORDEN (Heun, Punto Medio, Ralston)#\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("#################################################################\n");
    printf("\n");
}

void mostrar_menu_principal(int *opcion) {
    printf("========================================\n");
    printf("MENU PRINCIPAL\n");
    printf("========================================\n");
    printf("1. Metodo de Heun\n");
    printf("2. Metodo de Punto Medio con Corrector\n");
    printf("3. Metodo de Ralston\n");
    printf("4. Salir\n");
    printf("\nSeleccione una opcion: ");
    
    if(scanf("%d", opcion) != 1) {
        while(getchar() != '\n');
        *opcion = -1;
    }
}

void solicitar_parametros(ParametrosODE *params) {
    printf("\n========================================\n");
    printf("INGRESO DE PARAMETROS\n");
    printf("========================================\n");

    // Seleccionar ecuacion
    mostrar_ecuaciones_disponibles();
    params->tipo_ecuacion = seleccionar_ecuacion();
    printf("\nEcuacion seleccionada: ");
    mostrar_ecuacion_seleccionada(params->tipo_ecuacion);

    // Condiciones iniciales
    printf("\nIngrese la condicion inicial t0: ");
    while(scanf("%lf", &params->t0) != 1) {
        printf("Error: Ingrese un numero valido: ");
        while(getchar() != '\n');
    }

    printf("Ingrese la condicion inicial y0: ");
    while(scanf("%lf", &params->y0) != 1) {
        printf("Error: Ingrese un numero valido: ");
        while(getchar() != '\n');
    }

    // Paso de integracion
    printf("Ingrese el paso de integracion (h): ");
    while(scanf("%lf", &params->h) != 1 || params->h <= 0) {
        printf("Error: Ingrese un numero positivo: ");
        while(getchar() != '\n');
    }

    // Numero de pasos
    printf("Ingrese el numero de pasos (N): ");
    while(scanf("%d", &params->N) != 1 || params->N <= 0) {
        printf("Error: Ingrese un numero entero positivo: ");
        while(getchar() != '\n');
    }
}

void mostrar_ecuaciones_disponibles() {
    printf("\nECUACIONES DISPONIBLES:\n");
    printf("1. Descarga RC: dy/dt = -(1/RC)*y  (RC=1, y0=1)\n");
    printf("2. Crecimiento logistico: dy/dt = r*y*(1 - y/K)  (r=0.1, K=100, y0=10)\n");
    printf("3. Ecuacion lineal: dy/dt = -2*y + 1\n");
}

int seleccionar_ecuacion() {
    int opcion;
    printf("Seleccione una ecuacion (1-3): ");
    while(scanf("%d", &opcion) != 1 || opcion < 1 || opcion > 3) {
        printf("Error: Seleccione una opcion valida (1-3): ");
        while(getchar() != '\n');
    }
    return opcion;
}

void mostrar_ecuacion_seleccionada(int tipo_ecuacion) {
    switch(tipo_ecuacion) {
        case 1:
            printf("Descarga RC: dy/dt = -(1/RC)*y\n");
            break;
        case 2:
            printf("Crecimiento logistico: dy/dt = r*y*(1 - y/K)\n");
            break;
        case 3:
            printf("Ecuacion lineal: dy/dt = -2*y + 1\n");
            break;
    }
}

double evaluar_funcion(double t, double y, int tipo_ecuacion) {
    double RC = 1.0;
    double r = 0.1;
    double K = 100.0;

    switch(tipo_ecuacion) {
        case 1:
            // Descarga RC: dy/dt = -(1/RC)*y
            return -(1.0 / RC) * y;
        case 2:
            // Crecimiento logistico: dy/dt = r*y*(1 - y/K)
            return r * y * (1.0 - y / K);
        case 3:
            // Ecuacion lineal: dy/dt = -2*y + 1
            return -2.0 * y + 1.0;
        default:
            return 0.0;
    }
}

void metodo_heun(ParametrosODE params, ResultadosODE *resultados) {
    resultados->pasos = params.N + 1;
    
    // Condicion inicial
    resultados->tiempo[0] = params.t0;
    resultados->valor[0] = params.y0;

    printf("\n========================================\n");
    printf("METODO DE HEUN - RUNGE-KUTTA ORDEN 2\n");
    printf("========================================\n");
    printf("Ecuacion: ");
    mostrar_ecuacion_seleccionada(params.tipo_ecuacion);
    printf("Condiciones iniciales: t0=%.6f, y0=%.6f\n", params.t0, params.y0);
    printf("Paso h=%.6f, Pasos N=%d\n", params.h, params.N);
    printf("\n");

    for(int i = 0; i < params.N; i++) {
        double t_i = resultados->tiempo[i];
        double y_i = resultados->valor[i];

        // k1 = f(t_i, y_i)
        double k1 = evaluar_funcion(t_i, y_i, params.tipo_ecuacion);

        // k2 = f(t_i + h, y_i + k1*h)
        double k2 = evaluar_funcion(t_i + params.h, y_i + k1 * params.h, params.tipo_ecuacion);

        // y_{i+1} = y_i + (1/2 * k1 + 1/2 * k2) * h
        resultados->valor[i + 1] = y_i + (0.5 * k1 + 0.5 * k2) * params.h;
        resultados->tiempo[i + 1] = t_i + params.h;

        // Verificar NaN o Inf
        if(verificar_nan_inf(resultados->valor[i + 1])) {
            printf("[ADVERTENCIA] Valor NaN o Inf detectado en iteracion %d\n", i + 1);
            resultados->pasos = i + 1;
            break;
        }
    }

    printf("\n>>> VALOR FINAL: y(t=%.6f) ≈ %.10f <<<\n", 
           resultados->tiempo[resultados->pasos - 1], 
           resultados->valor[resultados->pasos - 1]);
    printf("\n");
}

void metodo_punto_medio(ParametrosODE params, ResultadosODE *resultados) {
    resultados->pasos = params.N + 1;
    
    // Condicion inicial
    resultados->tiempo[0] = params.t0;
    resultados->valor[0] = params.y0;

    printf("\n========================================\n");
    printf("METODO DE PUNTO MEDIO - RUNGE-KUTTA ORDEN 2\n");
    printf("========================================\n");
    printf("Ecuacion: ");
    mostrar_ecuacion_seleccionada(params.tipo_ecuacion);
    printf("Condiciones iniciales: t0=%.6f, y0=%.6f\n", params.t0, params.y0);
    printf("Paso h=%.6f, Pasos N=%d\n", params.h, params.N);
    printf("\n");

    for(int i = 0; i < params.N; i++) {
        double t_i = resultados->tiempo[i];
        double y_i = resultados->valor[i];

        // k1 = f(t_i, y_i)
        double k1 = evaluar_funcion(t_i, y_i, params.tipo_ecuacion);

        // k2 = f(t_i + 1/2*h, y_i + 1/2*k1*h)
        double k2 = evaluar_funcion(t_i + 0.5 * params.h, 
                                    y_i + 0.5 * k1 * params.h, 
                                    params.tipo_ecuacion);

        // y_{i+1} = y_i + k2 * h
        resultados->valor[i + 1] = y_i + k2 * params.h;
        resultados->tiempo[i + 1] = t_i + params.h;

        // Verificar NaN o Inf
        if(verificar_nan_inf(resultados->valor[i + 1])) {
            printf("[ADVERTENCIA] Valor NaN o Inf detectado en iteracion %d\n", i + 1);
            resultados->pasos = i + 1;
            break;
        }
    }

    printf("\n>>> VALOR FINAL: y(t=%.6f) ≈ %.10f <<<\n", 
           resultados->tiempo[resultados->pasos - 1], 
           resultados->valor[resultados->pasos - 1]);
    printf("\n");
}

void metodo_ralston(ParametrosODE params, ResultadosODE *resultados) {
    resultados->pasos = params.N + 1;
    
    // Condicion inicial
    resultados->tiempo[0] = params.t0;
    resultados->valor[0] = params.y0;

    printf("\n========================================\n");
    printf("METODO DE RALSTON - RUNGE-KUTTA ORDEN 2\n");
    printf("========================================\n");
    printf("Ecuacion: ");
    mostrar_ecuacion_seleccionada(params.tipo_ecuacion);
    printf("Condiciones iniciales: t0=%.6f, y0=%.6f\n", params.t0, params.y0);
    printf("Paso h=%.6f, Pasos N=%d\n", params.h, params.N);
    printf("\n");

    for(int i = 0; i < params.N; i++) {
        double t_i = resultados->tiempo[i];
        double y_i = resultados->valor[i];

        // k1 = f(t_i, y_i)
        double k1 = evaluar_funcion(t_i, y_i, params.tipo_ecuacion);

        // k2 = f(t_i + 3/4*h, y_i + 3/4*k1*h)
        double k2 = evaluar_funcion(t_i + 0.75 * params.h, 
                                    y_i + 0.75 * k1 * params.h, 
                                    params.tipo_ecuacion);

        // y_{i+1} = y_i + (1/3 * k1 + 2/3 * k2) * h
        resultados->valor[i + 1] = y_i + (1.0/3.0 * k1 + 2.0/3.0 * k2) * params.h;
        resultados->tiempo[i + 1] = t_i + params.h;

        // Verificar NaN o Inf
        if(verificar_nan_inf(resultados->valor[i + 1])) {
            printf("[ADVERTENCIA] Valor NaN o Inf detectado en iteracion %d\n", i + 1);
            resultados->pasos = i + 1;
            break;
        }
    }

    printf("\n>>> VALOR FINAL: y(t=%.6f) ≈ %.10f <<<\n", 
           resultados->tiempo[resultados->pasos - 1], 
           resultados->valor[resultados->pasos - 1]);
    printf("\n");
}

int validar_parametros(ParametrosODE params) {
    // Validar h > 0
    if(params.h <= 0) {
        printf("\nError: El paso de integracion (h) debe ser positivo.\n");
        return 0;
    }

    // Validar N > 0
    if(params.N <= 0) {
        printf("\nError: El numero de pasos (N) debe ser positivo.\n");
        return 0;
    }

    return 1;
}

int verificar_nan_inf(double valor) {
    if(isnan(valor) || isinf(valor)) {
        return 1;
    }
    return 0;
}

void imprimir_tabla_resultados(ResultadosODE *resultados) {
    printf("\nTABLA DE RESULTADOS:\n");
    printf("=============================================================\n");
    printf("%-10s %-20s %-20s\n", "Iteracion", "t_n", "y_n");
    printf("=============================================================\n");

    for(int i = 0; i < resultados->pasos; i++) {
        printf("%-10d %-20.8f %-20.10f\n", i, resultados->tiempo[i], resultados->valor[i]);
    }

    printf("=============================================================\n\n");
}

void pausar_programa() {
    printf("Presione Enter para continuar...");
    while(getchar() != '\n');
}
