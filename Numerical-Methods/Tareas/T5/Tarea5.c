#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constante para el tamaño máximo de puntos
#define MAX_N 20

// Estructura para almacenar puntos de interpolación
typedef struct {
    double x[MAX_N];              // Coordenadas x
    double y[MAX_N];              // Coordenadas y
    int n;                        // Número de puntos
    double diferencias[MAX_N][MAX_N];  // Tabla de diferencias divididas
} DatosInterpolacion;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void ingresar_puntos(DatosInterpolacion *datos);
void imprimir_puntos(DatosInterpolacion *datos);

// Métodos de interpolación
void metodo_newton(DatosInterpolacion *datos, double x_eval);
void metodo_lagrange(DatosInterpolacion *datos, double x_eval);

// Funciones auxiliares para Newton
void calcular_diferencias_divididas(DatosInterpolacion *datos);
void imprimir_tabla_diferencias(DatosInterpolacion *datos);
double evaluar_polinomio_newton(DatosInterpolacion *datos, double x_eval);
void mostrar_polinomio_newton(DatosInterpolacion *datos);

// Funciones auxiliares para Lagrange
double evaluar_polinomio_lagrange(DatosInterpolacion *datos, double x_eval);
double calcular_termino_lagrange(DatosInterpolacion *datos, int i, double x);
void mostrar_polinomio_lagrange(DatosInterpolacion *datos);

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    DatosInterpolacion datos;
    int opcion_metodo, continuar = 1;
    double x_eval;

    while (continuar) {
        mostrar_encabezado();

        // Ingresar datos de interpolación
        printf("Ingrese el orden del polinomio (n): ");
        scanf("%d", &datos.n);
        datos.n++;  // Convertir a número de puntos (n+1)

        if (datos.n < 2 || datos.n > MAX_N) {
            printf("Error: El número de puntos debe estar entre 2 y %d.\n", MAX_N);
            continue;
        }

        printf("\n");
        ingresar_puntos(&datos);

        // Mostrar puntos ingresados
        printf("\n========================================\n");
        printf("PUNTOS DE INTERPOLACION INGRESADOS\n");
        printf("========================================\n");
        imprimir_puntos(&datos);

        // Menu de métodos
        printf("\n========================================\n");
        printf("SELECCIONE EL METODO DE INTERPOLACION\n");
        printf("========================================\n");
        printf("1. Metodo de Newton (diferencias divididas)\n");
        printf("2. Metodo de Lagrange\n");
        printf("3. Ambos metodos\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &opcion_metodo);

        printf("\nIngrese el punto x donde desea evaluar el polinomio: ");
        scanf("%lf", &x_eval);

        // Ejecutar métodos seleccionados
        printf("\n");
        if (opcion_metodo == 1 || opcion_metodo == 3) {
            metodo_newton(&datos, x_eval);
            printf("\n");
        }

        if (opcion_metodo == 2 || opcion_metodo == 3) {
            metodo_lagrange(&datos, x_eval);
            printf("\n");
        }

        // Menu para continuar o salir
        printf("========================================\n");
        printf("¿Desea realizar otra interpolacion?\n");
        printf("========================================\n");
        printf("1. Si, nueva interpolacion\n");
        printf("2. No, salir del programa\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &continuar);
        
        if (continuar != 1) {
            continuar = 0;
        }
        
        printf("\n\n");
    }

    printf("========================================\n");
    printf("Gracias por usar el programa.\n");
    printf("========================================\n");

    return 0;
}

// ==================== IMPLEMENTACION DE FUNCIONES ====================

void mostrar_encabezado(){
    printf("\n");
    printf("##################################################################\n");
    printf("#        TAREA METODOS NUMERICOS: INTERPOLACION POLINOMIAL     #\n");
    printf("#            Newton (Diferencias Divididas) y Lagrange          #\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("##################################################################\n");
    printf("\n");
}

// Ingresa los puntos de interpolación desde el usuario
void ingresar_puntos(DatosInterpolacion *datos){
    printf("Ingrese los %d puntos de interpolacion (xi, yi):\n", datos->n);
    for (int i = 0; i < datos->n; i++) {
        printf("\nPunto %d:\n", i + 1);
        printf("  x[%d] = ", i);
        scanf("%lf", &datos->x[i]);
        printf("  y[%d] = ", i);
        scanf("%lf", &datos->y[i]);
    }
}

// Imprime los puntos de interpolación
void imprimir_puntos(DatosInterpolacion *datos){
    printf("\n");
    printf("  i  |     x[i]     |     y[i]\n");
    printf("-----|--------------|-------------\n");
    for (int i = 0; i < datos->n; i++) {
        printf("  %d  | %12.6f | %12.6f\n", i, datos->x[i], datos->y[i]);
    }
    printf("\n");
}

// ==================== IMPLEMENTACION METODO DE NEWTON ====================

// Calcula la tabla de diferencias divididas
void calcular_diferencias_divididas(DatosInterpolacion *datos){
    // Primera columna: valores y
    for (int i = 0; i < datos->n; i++) {
        datos->diferencias[i][0] = datos->y[i];
    }

    // Calcular diferencias divididas sucesivas
    for (int j = 1; j < datos->n; j++) {
        for (int i = 0; i < datos->n - j; i++) {
            datos->diferencias[i][j] = 
                (datos->diferencias[i + 1][j - 1] - datos->diferencias[i][j - 1]) /
                (datos->x[i + j] - datos->x[i]);
        }
    }
}

// Imprime la tabla de diferencias divididas
void imprimir_tabla_diferencias(DatosInterpolacion *datos){
    printf("\nTABLA DE DIFERENCIAS DIVIDIDAS:\n");
    printf("===============================\n");
    printf("\n");
    printf("  i  |     x[i]     |    DD(0)    |    DD(1)    |    DD(2)    |    DD(3)\n");
    printf("-----|--------------|-------------|-------------|-------------|----------\n");
    
    for (int i = 0; i < datos->n; i++) {
        printf("  %d  | %12.6f | %11.6f |", i, datos->x[i], datos->diferencias[i][0]);
        
        for (int j = 1; j < datos->n - i; j++) {
            printf(" %11.6f |", datos->diferencias[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Muestra el polinomio de Newton en forma simbólica
void mostrar_polinomio_newton(DatosInterpolacion *datos){
    printf("\nFORMA DEL POLINOMIO DE NEWTON:\n");
    printf("==============================\n");
    printf("\nP(x) = ");
    
    printf("%.6f", datos->diferencias[0][0]);
    
    for (int i = 1; i < datos->n; i++) {
        if (datos->diferencias[0][i] >= 0) {
            printf(" + ");
        } else {
            printf(" - ");
        }
        printf("%.6f", fabs(datos->diferencias[0][i]));
        
        printf(" * (x");
        for (int j = 0; j < i; j++) {
            if (datos->x[j] >= 0) {
                printf(" - %.2f)(x", datos->x[j]);
            } else {
                printf(" + %.2f)(x", -datos->x[j]);
            }
        }
        if (i > 0) {
            if (datos->x[i - 1] >= 0) {
                printf(" - %.2f)", datos->x[i - 1]);
            } else {
                printf(" + %.2f)", -datos->x[i - 1]);
            }
        }
    }
    printf("\n");
}

// Evalúa el polinomio de Newton en un punto x
double evaluar_polinomio_newton(DatosInterpolacion *datos, double x_eval){
    double resultado = datos->diferencias[0][0];
    double producto = 1.0;

    for (int i = 1; i < datos->n; i++) {
        producto *= (x_eval - datos->x[i - 1]);
        resultado += datos->diferencias[0][i] * producto;
    }

    return resultado;
}

// Implementa el método de Newton completo
void metodo_newton(DatosInterpolacion *datos, double x_eval){
    printf("========================================\n");
    printf("METODO DE NEWTON\n");
    printf("(Diferencias Divididas)\n");
    printf("========================================\n");

    // Calcular diferencias divididas
    calcular_diferencias_divididas(datos);

    // Mostrar tabla de diferencias
    imprimir_tabla_diferencias(datos);

    // Mostrar forma del polinomio
    mostrar_polinomio_newton(datos);

    // Evaluar el polinomio
    double y_eval = evaluar_polinomio_newton(datos, x_eval);

    printf("\nEVALUACION DEL POLINOMIO:\n");
    printf("=========================\n");
    printf("\nP(%.6f) = %.10f\n", x_eval, y_eval);
}

// ==================== IMPLEMENTACION METODO DE LAGRANGE ====================

// Calcula un término de la fórmula de Lagrange
double calcular_termino_lagrange(DatosInterpolacion *datos, int i, double x){
    double producto = 1.0;
    for (int j = 0; j < datos->n; j++) {
        if (i != j) {
            producto *= (x - datos->x[j]) / (datos->x[i] - datos->x[j]);
        }
    }
    return producto;
}

// Muestra el polinomio de Lagrange en forma simbólica
void mostrar_polinomio_lagrange(DatosInterpolacion *datos){
    printf("\nFORMA DEL POLINOMIO DE LAGRANGE:\n");
    printf("================================\n");
    printf("\nP(x) = ");
    
    for (int i = 0; i < datos->n; i++) {
        if (i > 0) {
            printf(" + ");
        }
        printf("%.6f * L_%d(x)", datos->y[i], i);
    }
    
    printf("\n\nDonde cada termino de Lagrange es:\n");
    for (int i = 0; i < datos->n; i++) {
        printf("\nL_%d(x) = ", i);
        int primero = 1;
        for (int j = 0; j < datos->n; j++) {
            if (i != j) {
                if (!primero) printf(" * ");
                printf("(x - %.2f)/(%.2f - %.2f)", 
                       datos->x[j], datos->x[i], datos->x[j]);
                primero = 0;
            }
        }
    }
    printf("\n");
}

// Evalúa el polinomio de Lagrange en un punto x
double evaluar_polinomio_lagrange(DatosInterpolacion *datos, double x_eval){
    double resultado = 0.0;
    
    for (int i = 0; i < datos->n; i++) {
        double termino = datos->y[i] * calcular_termino_lagrange(datos, i, x_eval);
        resultado += termino;
    }
    
    return resultado;
}

// Implementa el método de Lagrange completo
void metodo_lagrange(DatosInterpolacion *datos, double x_eval){
    printf("========================================\n");
    printf("METODO DE LAGRANGE\n");
    printf("========================================\n");

    // Mostrar forma del polinomio
    mostrar_polinomio_lagrange(datos);

    printf("\n\nCALCULO DE COEFICIENTES DE LAGRANGE EN x = %.6f:\n", x_eval);
    printf("================================================\n");
    
    for (int i = 0; i < datos->n; i++) {
        double li = calcular_termino_lagrange(datos, i, x_eval);
        printf("\nL_%d(%.6f) = %.10f\n", i, x_eval, li);
    }

    // Evaluar el polinomio
    double y_eval = evaluar_polinomio_lagrange(datos, x_eval);

    printf("\n\nEVALUACION DEL POLINOMIO:\n");
    printf("=========================\n");
    printf("\nP(%.6f) = %.10f\n", x_eval, y_eval);
}
