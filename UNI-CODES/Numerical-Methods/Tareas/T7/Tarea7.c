#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Estructura para parametros de integracion
typedef struct {
    double a;                    // Limite inferior
    double b;                    // Limite superior
    int n;                       // Numero de subintervalos
    int tipo_funcion;            // Tipo de funcion a integrar
} ParametrosIntegracion;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void mostrar_menu_principal(int *opcion);
void solicitar_parametros(ParametrosIntegracion *params);
void mostrar_funciones_disponibles();
int seleccionar_funcion();

// Funciones de evaluacion
double evaluar_funcion(double x, int tipo_funcion);
void mostrar_funcion_seleccionada(int tipo_funcion);

// Metodos de integracion
void trapecio_compuesto(ParametrosIntegracion params);
void simpson_compuesto(ParametrosIntegracion params);

// Funciones auxiliares
void imprimir_tabla_puntos(ParametrosIntegracion params);
void imprimir_tabla_puntos_simpson(ParametrosIntegracion params);
int validar_parametros(ParametrosIntegracion params, int es_simpson);
void pausar_programa();

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    int opcion = 0;
    ParametrosIntegracion parametros;

    mostrar_encabezado();

    while(1) {
        mostrar_menu_principal(&opcion);

        if(opcion == 1) {
            // Trapecio Compuesto
            solicitar_parametros(&parametros);
            if(validar_parametros(parametros, 0)) {
                trapecio_compuesto(parametros);
            }
            pausar_programa();
        }
        else if(opcion == 2) {
            // Simpson Compuesto
            solicitar_parametros(&parametros);
            if(validar_parametros(parametros, 1)) {
                simpson_compuesto(parametros);
            }
            pausar_programa();
        }
        else if(opcion == 3) {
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
    printf("#  TAREA METODOS NUMERICOS: INTEGRACION NUMERICA (TRAPECIO Y   #\n");
    printf("#                          SIMPSON)                            #\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("#################################################################\n");
    printf("\n");
}

void mostrar_menu_principal(int *opcion) {
    printf("========================================\n");
    printf("MENU PRINCIPAL\n");
    printf("========================================\n");
    printf("1. Regla Compuesta del Trapecio\n");
    printf("2. Regla Compuesta de Simpson\n");
    printf("3. Salir\n");
    printf("\nSeleccione una opcion: ");
    
    if(scanf("%d", opcion) != 1) {
        while(getchar() != '\n');
        *opcion = -1;
    }
}

void solicitar_parametros(ParametrosIntegracion *params) {
    printf("\n========================================\n");
    printf("INGRESO DE PARAMETROS\n");
    printf("========================================\n");

    // Seleccionar funcion
    mostrar_funciones_disponibles();
    params->tipo_funcion = seleccionar_funcion();
    printf("\nFuncion seleccionada: ");
    mostrar_funcion_seleccionada(params->tipo_funcion);

    // Limites de integracion
    printf("\nIngrese el limite inferior (a): ");
    while(scanf("%lf", &params->a) != 1) {
        printf("Error: Ingrese un numero valido: ");
        while(getchar() != '\n');
    }

    printf("Ingrese el limite superior (b): ");
    while(scanf("%lf", &params->b) != 1) {
        printf("Error: Ingrese un numero valido: ");
        while(getchar() != '\n');
    }

    // Numero de subintervalos
    printf("Ingrese el numero de subintervalos (n): ");
    while(scanf("%d", &params->n) != 1 || params->n <= 0) {
        printf("Error: Ingrese un numero entero positivo: ");
        while(getchar() != '\n');
    }
}

void mostrar_funciones_disponibles() {
    printf("\nFUNCIONES DISPONIBLES:\n");
    printf("1. f(x) = sin(x)\n");
    printf("2. f(x) = exp(-x^2)\n");
    printf("3. f(x) = x^3 + 2x^2 - x + 1\n");
}

int seleccionar_funcion() {
    int opcion;
    printf("Seleccione una funcion (1-3): ");
    while(scanf("%d", &opcion) != 1 || opcion < 1 || opcion > 3) {
        printf("Error: Seleccione una opcion valida (1-3): ");
        while(getchar() != '\n');
    }
    return opcion;
}

double evaluar_funcion(double x, int tipo_funcion) {
    switch(tipo_funcion) {
        case 1:
            return sin(x);
        case 2:
            return exp(-x * x);
        case 3:
            return x*x*x + 2*x*x - x + 1;
        default:
            return 0.0;
    }
}

void mostrar_funcion_seleccionada(int tipo_funcion) {
    switch(tipo_funcion) {
        case 1:
            printf("f(x) = sin(x)\n");
            break;
        case 2:
            printf("f(x) = exp(-x^2)\n");
            break;
        case 3:
            printf("f(x) = x^3 + 2x^2 - x + 1\n");
            break;
    }
}

int validar_parametros(ParametrosIntegracion params, int es_simpson) {
    // Validar b > a
    if(params.b <= params.a) {
        printf("\nError: El limite superior (b) debe ser mayor que el limite inferior (a).\n");
        return 0;
    }

    // Validar n > 0
    if(params.n <= 0) {
        printf("\nError: El numero de subintervalos (n) debe ser positivo.\n");
        return 0;
    }

    // Para Simpson, validar que n sea par
    if(es_simpson && params.n % 2 != 0) {
        printf("\nError: Para Simpson, el numero de subintervalos (n) debe ser par.\n");
        int n_corregido;
        printf("Desea usar n = %d (par)? (1=si, 0=no): ", params.n + 1);
        if(scanf("%d", &n_corregido) == 1 && n_corregido == 1) {
            return 0; // Retornar al menu para reintentar
        }
        return 0;
    }

    return 1;
}

void trapecio_compuesto(ParametrosIntegracion params) {
    double h = (params.b - params.a) / params.n;
    double suma_interior = 0.0;
    
    // Calcular suma de los terminos interiores
    for(int i = 1; i < params.n; i++) {
        double xi = params.a + i * h;
        suma_interior += evaluar_funcion(xi, params.tipo_funcion);
    }

    // Calcular la integral
    double integral = (h / 2.0) * (evaluar_funcion(params.a, params.tipo_funcion) + 
                                   2.0 * suma_interior + 
                                   evaluar_funcion(params.b, params.tipo_funcion));

    // Mostrar resultados
    printf("\n========================================\n");
    printf("RESULTADOS - REGLA DEL TRAPECIO\n");
    printf("========================================\n");
    printf("Funcion: ");
    mostrar_funcion_seleccionada(params.tipo_funcion);
    printf("Intervalo [a, b]: [%.6f, %.6f]\n", params.a, params.b);
    printf("Numero de subintervalos (n): %d\n", params.n);
    printf("Ancho de cada subintervalo (h): %.6f\n", h);
    printf("\n>>> VALOR APROXIMADO DE LA INTEGRAL: %.10f <<<\n", integral);
    printf("\n");

    imprimir_tabla_puntos(params);
}

void simpson_compuesto(ParametrosIntegracion params) {
    // Verificar que n sea par
    if(params.n % 2 != 0) {
        printf("\nError: Para Simpson, n debe ser par. Intente nuevamente.\n");
        return;
    }

    double h = (params.b - params.a) / params.n;
    double suma_impares = 0.0;
    double suma_pares = 0.0;

    // Calcular suma de terminos en indices impares (i = 1, 3, 5, ..., n-1)
    for(int i = 1; i < params.n; i += 2) {
        double xi = params.a + i * h;
        suma_impares += evaluar_funcion(xi, params.tipo_funcion);
    }

    // Calcular suma de terminos en indices pares (i = 2, 4, 6, ..., n-2)
    for(int i = 2; i < params.n; i += 2) {
        double xi = params.a + i * h;
        suma_pares += evaluar_funcion(xi, params.tipo_funcion);
    }

    // Calcular la integral
    double integral = (h / 3.0) * (evaluar_funcion(params.a, params.tipo_funcion) + 
                                   4.0 * suma_impares + 
                                   2.0 * suma_pares + 
                                   evaluar_funcion(params.b, params.tipo_funcion));

    // Mostrar resultados
    printf("\n========================================\n");
    printf("RESULTADOS - REGLA DE SIMPSON\n");
    printf("========================================\n");
    printf("Funcion: ");
    mostrar_funcion_seleccionada(params.tipo_funcion);
    printf("Intervalo [a, b]: [%.6f, %.6f]\n", params.a, params.b);
    printf("Numero de subintervalos (n): %d\n", params.n);
    printf("Ancho de cada subintervalo (h): %.6f\n", h);
    printf("\n>>> VALOR APROXIMADO DE LA INTEGRAL: %.10f <<<\n", integral);
    printf("\n");

    imprimir_tabla_puntos_simpson(params);
}

void imprimir_tabla_puntos(ParametrosIntegracion params) {
    double h = (params.b - params.a) / params.n;

    printf("TABLA DE PUNTOS UTILIZADOS:\n");
    printf("========================================\n");
    printf("%-10s %-15s %-10s\n", "Indice", "x_i", "f(x_i)");
    printf("========================================\n");

    for(int i = 0; i <= params.n; i++) {
        double xi = params.a + i * h;
        double fxi = evaluar_funcion(xi, params.tipo_funcion);
        printf("%-10d %-15.8f %-10.8f\n", i, xi, fxi);
    }

    printf("========================================\n\n");
}

void imprimir_tabla_puntos_simpson(ParametrosIntegracion params) {
    double h = (params.b - params.a) / params.n;

    printf("TABLA DE PUNTOS UTILIZADOS:\n");
    printf("=================================================\n");
    printf("%-10s %-15s %-15s %-10s\n", "Indice", "x_i", "f(x_i)", "Peso");
    printf("=================================================\n");

    for(int i = 0; i <= params.n; i++) {
        double xi = params.a + i * h;
        double fxi = evaluar_funcion(xi, params.tipo_funcion);
        char peso[20];

        if(i == 0 || i == params.n) {
            strcpy(peso, "1");
        } else if(i % 2 == 1) {
            strcpy(peso, "4");
        } else {
            strcpy(peso, "2");
        }

        printf("%-10d %-15.8f %-15.8f %-10s\n", i, xi, fxi, peso);
    }

    printf("=================================================\n\n");
}

void pausar_programa() {
    printf("Presione Enter para continuar...");
    while(getchar() != '\n');
}
