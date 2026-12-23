#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constantes
#define MAX_N 100  // Máximo número de puntos de datos
#define MAX_ORDEN 20  // Máximo orden del polinomio

// Estructura para almacenar datos de regresión
typedef struct {
    double x[MAX_N];      // Coordenadas x
    double y[MAX_N];      // Coordenadas y
    int n;                // Número de puntos
    int orden;            // Orden del polinomio (para regresión polinomial)
} DatosRegresion;

// Estructura para almacenar matriz aumentada (para resolver sistema)
typedef struct {
    double matriz[MAX_ORDEN + 1][MAX_ORDEN + 2];  // Matriz aumentada
    int dimension;                                  // Dimensión del sistema
    double coeficientes[MAX_ORDEN + 1];            // Coeficientes del polinomio
} SistemaEcuaciones;

// Estructura para resultados de regresión
typedef struct {
    double coeficientes[MAX_ORDEN + 1];  // Coeficientes del polinomio
    int grado;                           // Grado del polinomio
    double r_squared;                    // Coeficiente de determinación
    double error_cuadratico;             // Error cuadrático total
} ResultadoRegresion;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void ingresar_datos(DatosRegresion *datos);
void imprimir_datos(DatosRegresion *datos);

// Funciones de regresión lineal
void regresion_lineal(DatosRegresion *datos);
void mostrar_resultado_lineal(double m, double b, double r_squared, double error);

// Funciones de regresión polinomial
void regresion_polinomial(DatosRegresion *datos);
void construir_sistema_normal(DatosRegresion *datos, SistemaEcuaciones *sistema);
void mostrar_tabla_sumas(DatosRegresion *datos, SistemaEcuaciones *sistema);

// Funciones de resolución de sistemas (Gauss-Jordan)
int gauss_jordan_regresion(SistemaEcuaciones *sistema);
int encontrar_pivote_reg(SistemaEcuaciones *sistema, int fila_actual);
void intercambiar_filas_reg(SistemaEcuaciones *sistema, int fila1, int fila2);
void normalizar_fila_reg(SistemaEcuaciones *sistema, int fila);
void eliminar_columna_reg(SistemaEcuaciones *sistema, int fila_pivote);

// Funciones de evaluación
double evaluar_lineal(double x, double m, double b);
double evaluar_polinomio_reg(double x, ResultadoRegresion *resultado);

// Funciones de cálculo de bondad de ajuste
void calcular_bondad_ajuste_lineal(DatosRegresion *datos, double m, double b, 
                                   double *r_squared, double *error_cuadratico);
void calcular_bondad_ajuste_polinomial(DatosRegresion *datos, ResultadoRegresion *resultado);

// Funciones auxiliares
double calcular_promedio(double *valores, int n);
double calcular_suma_potencias(double *valores, int n, int potencia);
void mostrar_menu_evaluacion(DatosRegresion *datos, int tipo_regresion, 
                             void *resultado);

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    DatosRegresion datos;
    int opcion_metodo, continuar = 1;

    while (continuar) {
        mostrar_encabezado();

        // Ingresar datos
        ingresar_datos(&datos);

        // Mostrar datos ingresados
        printf("\n========================================\n");
        printf("DATOS INGRESADOS\n");
        printf("========================================\n");
        imprimir_datos(&datos);

        // Menú de métodos de regresión
        printf("\n========================================\n");
        printf("SELECCIONE EL METODO DE REGRESION\n");
        printf("========================================\n");
        printf("1. Regresion Lineal (y = mx + b)\n");
        printf("2. Regresion Polinomial (y = a0 + a1*x + a2*x^2 + ...)\n");
        printf("3. Ambas regresiones\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &opcion_metodo);

        printf("\n");

        // Ejecutar métodos seleccionados
        if (opcion_metodo == 1 || opcion_metodo == 3) {
            regresion_lineal(&datos);
            printf("\n");
        }

        if (opcion_metodo == 2 || opcion_metodo == 3) {
            regresion_polinomial(&datos);
            printf("\n");
        }

        // Menú para continuar o salir
        printf("========================================\n");
        printf("¿Desea realizar otra regresion?\n");
        printf("========================================\n");
        printf("1. Si, nuevos datos\n");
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
    printf("#     TAREA 6 METODOS NUMERICOS: REGRESION LINEAL Y POLINOMIAL  #\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("##################################################################\n");
    printf("\n");
}

// Ingresa los datos experimentales
void ingresar_datos(DatosRegresion *datos){
    printf("Ingrese el numero de puntos de datos (n): ");
    scanf("%d", &datos->n);

    if (datos->n < 2 || datos->n > MAX_N) {
        printf("Error: El numero de puntos debe estar entre 2 y %d.\n", MAX_N);
        datos->n = 0;
        return;
    }

    printf("\nIngrese los puntos de datos (xi, yi):\n");
    for (int i = 0; i < datos->n; i++) {
        printf("\nPunto %d:\n", i + 1);
        printf("  x[%d] = ", i);
        scanf("%lf", &datos->x[i]);
        printf("  y[%d] = ", i);
        scanf("%lf", &datos->y[i]);
    }
}

// Imprime los datos ingresados
void imprimir_datos(DatosRegresion *datos){
    printf("\n");
    printf("  i  |     x[i]     |     y[i]\n");
    printf("-----|--------------|-------------\n");
    for (int i = 0; i < datos->n; i++) {
        printf("  %d  | %12.6f | %12.6f\n", i, datos->x[i], datos->y[i]);
    }
    printf("\n");
}

// ==================== REGRESION LINEAL ====================

void regresion_lineal(DatosRegresion *datos){
    printf("========================================\n");
    printf("REGRESION LINEAL\n");
    printf("(Modelo: y = mx + b)\n");
    printf("========================================\n");

    int n = datos->n;
    
    // Calcular sumas necesarias
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0, sum_y2 = 0;
    
    for (int i = 0; i < n; i++) {
        sum_x += datos->x[i];
        sum_y += datos->y[i];
        sum_xy += datos->x[i] * datos->y[i];
        sum_x2 += datos->x[i] * datos->x[i];
        sum_y2 += datos->y[i] * datos->y[i];
    }

    double promedio_x = sum_x / n;
    double promedio_y = sum_y / n;

    // Calcular pendiente m y ordenada b
    double numerador = n * sum_xy - sum_x * sum_y;
    double denominador = n * sum_x2 - sum_x * sum_x;
    
    if (fabs(denominador) < 1e-12) {
        printf("\nError: No se puede calcular la pendiente (denominador muy pequeño).\n");
        return;
    }

    double m = numerador / denominador;
    double b = promedio_y - m * promedio_x;

    // Calcular bondad de ajuste
    double r_squared, error_cuadratico;
    calcular_bondad_ajuste_lineal(datos, m, b, &r_squared, &error_cuadratico);

    // Mostrar tabla de cálculos
    printf("\nTABLA DE CALCULOS:\n");
    printf("==================\n");
    printf("Sumatoria x = %.10lf\n", sum_x);
    printf("Sumatoria y = %.10lf\n", sum_y);
    printf("Sumatoria xy = %.10lf\n", sum_xy);
    printf("Sumatoria x² = %.10lf\n", sum_x2);
    printf("Sumatoria y² = %.10lf\n", sum_y2);
    printf("\nPromedio x = %.10lf\n", promedio_x);
    printf("Promedio y = %.10lf\n", promedio_y);
    printf("\nNumerador (para m) = n*Σxy - Σx*Σy = %.10lf\n", numerador);
    printf("Denominador (para m) = n*Σx² - (Σx)² = %.10lf\n", denominador);

    // Mostrar resultado
    mostrar_resultado_lineal(m, b, r_squared, error_cuadratico);

    // Tabla de residuos
    printf("\nTABLA DE RESIDUOS:\n");
    printf("==================\n");
    printf("  i  |     x[i]     |     y[i]     |  y_estimado  |   residuo\n");
    printf("-----|--------------|--------------|--------------|----------\n");
    
    for (int i = 0; i < n; i++) {
        double y_est = evaluar_lineal(datos->x[i], m, b);
        double residuo = datos->y[i] - y_est;
        printf("  %d  | %12.6f | %12.6f | %12.6f | %10.6f\n", 
               i, datos->x[i], datos->y[i], y_est, residuo);
    }
    printf("\n");

    // Opción para evaluar en un punto
    int evaluar;
    printf("¿Desea evaluar el modelo en un punto específico? (1=Si, 0=No): ");
    scanf("%d", &evaluar);
    
    if (evaluar) {
        double x_eval;
        printf("Ingrese el valor de x: ");
        scanf("%lf", &x_eval);
        
        double y_eval = evaluar_lineal(x_eval, m, b);
        
        printf("\nEvaluacion del modelo:\n");
        printf("======================\n");
        printf("y(%.6f) = %.10f\n", x_eval, y_eval);
    }
}

void mostrar_resultado_lineal(double m, double b, double r_squared, double error){
    printf("\nRESULTADOS FINALES:\n");
    printf("==================\n");
    printf("Pendiente (m) = %.10lf\n", m);
    printf("Ordenada (b) = %.10lf\n", b);
    printf("\nRecta de mejor ajuste:\n");
    printf("  y = %.6f*x + %.6f\n", m, b);
    printf("\nBondad del ajuste:\n");
    printf("  R² = %.10lf\n", r_squared);
    printf("  Error cuadrático total = %.10lf\n", error);
    
    if (r_squared > 0.95) {
        printf("  Interpretación: Ajuste EXCELENTE (R² > 0.95)\n");
    } else if (r_squared > 0.80) {
        printf("  Interpretación: Ajuste BUENO (0.80 < R² ≤ 0.95)\n");
    } else if (r_squared > 0.60) {
        printf("  Interpretación: Ajuste MODERADO (0.60 < R² ≤ 0.80)\n");
    } else {
        printf("  Interpretación: Ajuste POBRE (R² ≤ 0.60)\n");
    }
    printf("\n");
}

void calcular_bondad_ajuste_lineal(DatosRegresion *datos, double m, double b, 
                                   double *r_squared, double *error_cuadratico){
    int n = datos->n;
    double sum_residuos2 = 0, sum_y = 0, promedio_y = 0;

    // Calcular promedio de y
    for (int i = 0; i < n; i++) {
        sum_y += datos->y[i];
    }
    promedio_y = sum_y / n;

    // Calcular suma de residuos al cuadrado y suma de cuadrados totales
    double sum_cuadrados_totales = 0;
    for (int i = 0; i < n; i++) {
        double y_est = evaluar_lineal(datos->x[i], m, b);
        double residuo = datos->y[i] - y_est;
        sum_residuos2 += residuo * residuo;
        
        double desviacion = datos->y[i] - promedio_y;
        sum_cuadrados_totales += desviacion * desviacion;
    }

    *error_cuadratico = sum_residuos2;
    
    if (sum_cuadrados_totales > 1e-12) {
        *r_squared = 1.0 - (sum_residuos2 / sum_cuadrados_totales);
    } else {
        *r_squared = 0.0;
    }
}

double evaluar_lineal(double x, double m, double b){
    return m * x + b;
}

// ==================== REGRESION POLINOMIAL ====================

void regresion_polinomial(DatosRegresion *datos){
    printf("========================================\n");
    printf("REGRESION POLINOMIAL\n");
    printf("========================================\n");

    printf("\nIngrese el orden del polinomio (1 a %d): ", MAX_ORDEN);
    scanf("%d", &datos->orden);

    if (datos->orden < 1 || datos->orden > MAX_ORDEN) {
        printf("Error: El orden debe estar entre 1 y %d.\n", MAX_ORDEN);
        return;
    }

    if (datos->orden >= datos->n) {
        printf("Error: El orden del polinomio debe ser menor que el número de puntos.\n");
        printf("(Tiene %d puntos, pero necesita al menos %d puntos para orden %d)\n",
               datos->n, datos->orden + 1, datos->orden);
        return;
    }

    // Construir sistema de ecuaciones normales
    SistemaEcuaciones sistema;
    construir_sistema_normal(datos, &sistema);

    printf("\nModelo: y = a0 + a1*x + a2*x² + ... + a%d*x^%d\n\n", 
           datos->orden, datos->orden);

    // Mostrar tabla de sumas
    mostrar_tabla_sumas(datos, &sistema);

    printf("\nSISTEMA DE ECUACIONES NORMALES:\n");
    printf("================================\n");
    printf("Matriz aumentada [sistema normal | vector b]:\n\n");

    int ancho = 12;
    for (int i = 0; i <= datos->orden; i++) {
        printf("  ");
        for (int j = 0; j <= datos->orden; j++) {
            printf("%*.4lf  ", ancho, sistema.matriz[i][j]);
        }
        printf("|  %*.4lf\n", ancho, sistema.matriz[i][datos->orden + 1]);
    }
    printf("\n");

    // Resolver el sistema usando Gauss-Jordan
    if (!gauss_jordan_regresion(&sistema)) {
        printf("[ERROR] No se pudo resolver el sistema.\n");
        return;
    }

    // Guardar coeficientes
    ResultadoRegresion resultado;
    resultado.grado = datos->orden;
    for (int i = 0; i <= datos->orden; i++) {
        resultado.coeficientes[i] = sistema.coeficientes[i];
    }

    // Calcular bondad de ajuste
    calcular_bondad_ajuste_polinomial(datos, &resultado);

    // Mostrar resultados
    printf("\nRESULTADOS FINALES:\n");
    printf("==================\n");
    printf("Coeficientes del polinomio:\n");
    for (int i = 0; i <= datos->orden; i++) {
        printf("  a[%d] = %.10lf\n", i, resultado.coeficientes[i]);
    }

    printf("\nPolinomio ajustado:\n");
    printf("  y = ");
    for (int i = 0; i <= datos->orden; i++) {
        if (i > 0 && resultado.coeficientes[i] >= 0) {
            printf(" + ");
        } else if (i > 0) {
            printf(" - ");
        }
        if (i == 0) {
            printf("%.6f", resultado.coeficientes[i]);
        } else if (i == 1) {
            printf("%.6f*x", fabs(resultado.coeficientes[i]));
        } else {
            printf("%.6f*x^%d", fabs(resultado.coeficientes[i]), i);
        }
    }
    printf("\n");

    printf("\nBondad del ajuste:\n");
    printf("  R² = %.10lf\n", resultado.r_squared);
    printf("  Error cuadrático total = %.10lf\n", resultado.error_cuadratico);

    if (resultado.r_squared > 0.95) {
        printf("  Interpretación: Ajuste EXCELENTE (R² > 0.95)\n");
    } else if (resultado.r_squared > 0.80) {
        printf("  Interpretación: Ajuste BUENO (0.80 < R² ≤ 0.95)\n");
    } else if (resultado.r_squared > 0.60) {
        printf("  Interpretación: Ajuste MODERADO (0.60 < R² ≤ 0.80)\n");
    } else {
        printf("  Interpretación: Ajuste POBRE (R² ≤ 0.60)\n");
    }
    printf("\n");

    // Tabla de residuos
    printf("TABLA DE RESIDUOS:\n");
    printf("==================\n");
    printf("  i  |     x[i]     |     y[i]     |  y_estimado  |   residuo\n");
    printf("-----|--------------|--------------|--------------|----------\n");
    
    for (int i = 0; i < datos->n; i++) {
        double y_est = evaluar_polinomio_reg(datos->x[i], &resultado);
        double residuo = datos->y[i] - y_est;
        printf("  %d  | %12.6f | %12.6f | %12.6f | %10.6f\n", 
               i, datos->x[i], datos->y[i], y_est, residuo);
    }
    printf("\n");

    // Opción para evaluar en un punto
    int evaluar;
    printf("¿Desea evaluar el modelo en un punto específico? (1=Si, 0=No): ");
    scanf("%d", &evaluar);
    
    if (evaluar) {
        double x_eval;
        printf("Ingrese el valor de x: ");
        scanf("%lf", &x_eval);
        
        double y_eval = evaluar_polinomio_reg(x_eval, &resultado);
        
        printf("\nEvaluacion del modelo:\n");
        printf("======================\n");
        printf("y(%.6f) = %.10f\n", x_eval, y_eval);
    }
}

// Construye el sistema de ecuaciones normales para regresión polinomial
void construir_sistema_normal(DatosRegresion *datos, SistemaEcuaciones *sistema){
    int n = datos->n;
    int orden = datos->orden;
    
    sistema->dimension = orden + 1;

    // Llenar la matriz de coeficientes (parte simétrica de la matriz normal)
    for (int i = 0; i <= orden; i++) {
        for (int j = 0; j <= orden; j++) {
            double suma = 0.0;
            for (int k = 0; k < n; k++) {
                suma += pow(datos->x[k], i + j);
            }
            sistema->matriz[i][j] = suma;
        }
    }

    // Llenar el vector de términos independientes
    for (int i = 0; i <= orden; i++) {
        double suma = 0.0;
        for (int k = 0; k < n; k++) {
            suma += datos->y[k] * pow(datos->x[k], i);
        }
        sistema->matriz[i][orden + 1] = suma;
    }
}

// Muestra la tabla de sumas para el sistema normal
void mostrar_tabla_sumas(DatosRegresion *datos, SistemaEcuaciones *sistema){
    int orden = datos->orden;

    printf("TABLA DE SUMAS:\n");
    printf("===============\n");
    
    for (int i = 0; i <= orden; i++) {
        printf("Σ(x^%d) = %.10lf\n", i, sistema->matriz[i][0]);
    }
    
    printf("\n");
    
    for (int i = 0; i <= orden; i++) {
        printf("Σ(y*x^%d) = %.10lf\n", i, sistema->matriz[i][orden + 1]);
    }
    printf("\n");
}

// Resuelve el sistema usando Gauss-Jordan
int gauss_jordan_regresion(SistemaEcuaciones *sistema){
    int n = sistema->dimension;

    // Fase de eliminación
    for (int i = 0; i < n; i++) {
        // Buscar pivote
        int fila_pivote = encontrar_pivote_reg(sistema, i);
        
        if (fila_pivote == -1) {
            printf("\n[ERROR] Sistema singular detectado en columna %d.\n", i + 1);
            return 0;
        }

        // Intercambiar filas
        if (fila_pivote != i) {
            intercambiar_filas_reg(sistema, i, fila_pivote);
        }

        // Normalizar fila
        normalizar_fila_reg(sistema, i);

        // Eliminar columna
        eliminar_columna_reg(sistema, i);
    }

    // Extraer solución
    for (int i = 0; i < n; i++) {
        sistema->coeficientes[i] = sistema->matriz[i][n];
    }

    return 1;
}

int encontrar_pivote_reg(SistemaEcuaciones *sistema, int fila_actual){
    int n = sistema->dimension;
    int fila_max = fila_actual;
    double max_valor = fabs(sistema->matriz[fila_actual][fila_actual]);

    for (int i = fila_actual + 1; i < n; i++) {
        double valor_actual = fabs(sistema->matriz[i][fila_actual]);
        if (valor_actual > max_valor) {
            max_valor = valor_actual;
            fila_max = i;
        }
    }

    if (max_valor < 1e-12) {
        return -1;
    }

    return fila_max;
}

void intercambiar_filas_reg(SistemaEcuaciones *sistema, int fila1, int fila2){
    double temp;
    int n = sistema->dimension;
    
    for (int j = 0; j <= n; j++) {
        temp = sistema->matriz[fila1][j];
        sistema->matriz[fila1][j] = sistema->matriz[fila2][j];
        sistema->matriz[fila2][j] = temp;
    }
}

void normalizar_fila_reg(SistemaEcuaciones *sistema, int fila){
    int n = sistema->dimension;
    double pivote = sistema->matriz[fila][fila];

    for (int j = 0; j <= n; j++) {
        sistema->matriz[fila][j] /= pivote;
    }
}

void eliminar_columna_reg(SistemaEcuaciones *sistema, int fila_pivote){
    int n = sistema->dimension;

    for (int i = 0; i < n; i++) {
        if (i != fila_pivote) {
            double factor = sistema->matriz[i][fila_pivote];
            
            for (int j = 0; j <= n; j++) {
                sistema->matriz[i][j] -= factor * sistema->matriz[fila_pivote][j];
            }
        }
    }
}

// Evalúa un polinomio en un punto x
double evaluar_polinomio_reg(double x, ResultadoRegresion *resultado){
    double y = 0.0;
    
    for (int i = 0; i <= resultado->grado; i++) {
        y += resultado->coeficientes[i] * pow(x, i);
    }
    
    return y;
}

// Calcula la bondad de ajuste para regresión polinomial
void calcular_bondad_ajuste_polinomial(DatosRegresion *datos, ResultadoRegresion *resultado){
    int n = datos->n;
    double sum_residuos2 = 0, sum_y = 0, promedio_y = 0;

    // Calcular promedio de y
    for (int i = 0; i < n; i++) {
        sum_y += datos->y[i];
    }
    promedio_y = sum_y / n;

    // Calcular suma de residuos al cuadrado y suma de cuadrados totales
    double sum_cuadrados_totales = 0;
    for (int i = 0; i < n; i++) {
        double y_est = evaluar_polinomio_reg(datos->x[i], resultado);
        double residuo = datos->y[i] - y_est;
        sum_residuos2 += residuo * residuo;
        
        double desviacion = datos->y[i] - promedio_y;
        sum_cuadrados_totales += desviacion * desviacion;
    }

    resultado->error_cuadratico = sum_residuos2;
    
    if (sum_cuadrados_totales > 1e-12) {
        resultado->r_squared = 1.0 - (sum_residuos2 / sum_cuadrados_totales);
    } else {
        resultado->r_squared = 0.0;
    }
}
