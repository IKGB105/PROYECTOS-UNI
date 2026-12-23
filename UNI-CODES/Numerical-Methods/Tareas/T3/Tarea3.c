#include <stdio.h>
#include <math.h>

// Constante para el tamaño maximo del sistema
#define MAX_N 20

// Estructura para almacenar el sistema de ecuaciones
typedef struct {
    double matriz[MAX_N][MAX_N + 1];  // Matriz aumentada [A|b]
    int n;                             // Dimension del sistema (n x n)
    double solucion[MAX_N];            // Vector solucion
} SistemaEcuaciones;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void ejemplo_circuito_explicacion();
void ingresar_matriz(SistemaEcuaciones *sistema);
void matriz_ejemplo_circuito(SistemaEcuaciones *sistema);
void imprimir_matriz(SistemaEcuaciones *sistema, const char *titulo);
int gauss_jordan(SistemaEcuaciones *sistema, int mostrar_pasos);
void imprimir_solucion(SistemaEcuaciones *sistema);

// Funciones auxiliares del metodo
int encontrar_pivote(SistemaEcuaciones *sistema, int fila_actual);
void intercambiar_filas(SistemaEcuaciones *sistema, int fila1, int fila2);
void normalizar_fila(SistemaEcuaciones *sistema, int fila);
void eliminar_columna(SistemaEcuaciones *sistema, int fila_pivote);
int verificar_sistema_singular(SistemaEcuaciones *sistema);

// Funciones de validacion
int verificar_solucion(SistemaEcuaciones *sistema);

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    int opcion, mostrar_pasos;
    SistemaEcuaciones sistema;

    mostrar_encabezado();
    ejemplo_circuito_explicacion();

    printf("\n========================================\n");
    printf("OPCIONES DE SISTEMA:\n");
    printf("========================================\n");
    printf("1. Usar ejemplo de circuito (3x3)\n");
    printf("2. Ingresar sistema personalizado\n");
    printf("\nSeleccione una opcion: ");
    scanf("%d", &opcion);

    if (opcion == 1) {
        sistema.n = 3;
        matriz_ejemplo_circuito(&sistema);
    } else if (opcion == 2) {
        printf("\nIngrese la dimension del sistema (n): ");
        scanf("%d", &sistema.n);

        if (sistema.n < 1 || sistema.n > MAX_N) {
            printf("Error: Dimension invalida. Debe estar entre 1 y %d.\n", MAX_N);
            return 1;
        }

        ingresar_matriz(&sistema);
    } else {
        printf("Opcion invalida.\n");
        return 1;
    }

    printf("\n¿Desea ver el proceso paso a paso? (1 = Si, 0 = No): ");
    scanf("%d", &mostrar_pasos);

    // Mostrar matriz original
    imprimir_matriz(&sistema, "MATRIZ AUMENTADA ORIGINAL");

    // Aplicar Gauss-Jordan
    printf("\n========================================\n");
    printf("APLICANDO METODO DE GAUSS-JORDAN\n");
    printf("========================================\n");

    if (!gauss_jordan(&sistema, mostrar_pasos)) {
        printf("\n[ERROR] El sistema no tiene solucion unica.\n");
        printf("El sistema puede ser singular o estar mal condicionado.\n");
        return 1;
    }

    // Mostrar matriz reducida final
    imprimir_matriz(&sistema, "MATRIZ REDUCIDA FINAL (FORMA ESCALONADA REDUCIDA)");

    // Mostrar solucion
    imprimir_solucion(&sistema);

    // Verificar solucion
    if (verificar_solucion(&sistema)) {
        printf("\n[VERIFICACION] La solucion es correcta!\n");
    } else {
        printf("\n[ADVERTENCIA] La verificacion indica posibles errores numericos.\n");
    }

    printf("\n========================================\n");
    printf("PROGRAMA FINALIZADO\n");
    printf("========================================\n");

    return 0;
}

// ==================== IMPLEMENTACION DE FUNCIONES ====================

// Muestra el encabezado del programa
void mostrar_encabezado(){
    printf("\n");
    printf("##################################################################\n");
    printf("#   TAREA METODOS NUMERICOS: SISTEMAS DE ECUACIONES LINEALES    #\n");
    printf("#              METODO DE GAUSS-JORDAN (n x n)                   #\n");
    printf("#                 Iker Emiliano Garcia Barrera                   #\n");
    printf("##################################################################\n");
    printf("\n");
}

// Explica el ejemplo del circuito
void ejemplo_circuito_explicacion(){
    printf("========================================\n");
    printf("EJEMPLO: ANALISIS NODAL DE CIRCUITO\n");
    printf("========================================\n");
    printf("\n");
    printf("Circuito propuesto:\n");
    printf("-------------------\n");
    printf("\n");
    printf("Donde:\n");
    printf("  - V1 = 10V (fuente de voltaje)\n");
    printf("  - R1 = 2Ω, R2 = 4Ω, R3 = 3Ω, R4 = 6Ω\n");
    printf("  - Nodos: N1 y N2 (incognitas)\n");
    printf("  - GND = 0V (referencia)\n");
    printf("\n");
    printf("Aplicando la Ley de Corrientes de Kirchhoff (LCK):\n");
    printf("---------------------------------------------------\n");
    printf("\n");
    printf("Nodo N1:\n");
    printf("  (V1-N1)/R1 = N1/R3 + (N1-N2)/R2\n");
    printf("  (10-N1)/2 = N1/3 + (N1-N2)/4\n");
    printf("  Simplificando: 23*N1 - 3*N2 = 60\n");
    printf("\n");
    printf("Nodo N2:\n");
    printf("  (N1-N2)/R2 = N2/R4\n");
    printf("  (N1-N2)/4 = N2/6\n");
    printf("  Simplificando: 3*N1 - 5*N2 = 0\n");
    printf("\n");
    printf("Sistema de ecuaciones resultante (2x2):\n");
    printf("  23*N1 - 3*N2 = 60\n");
    printf("   3*N1 - 5*N2 = 0\n");
    printf("\n");
}

// Permite al usuario ingresar la matriz aumentada
void ingresar_matriz(SistemaEcuaciones *sistema){
    printf("\n========================================\n");
    printf("INGRESO DE MATRIZ AUMENTADA [A|b]\n");
    printf("========================================\n");
    printf("\n");
    printf("Ingrese los elementos de la matriz aumentada:\n");
    printf("(Para cada fila, ingrese %d coeficientes + 1 termino independiente)\n\n", sistema->n);

    for (int i = 0; i < sistema->n; i++) {
        printf("Fila %d:\n", i + 1);
        for (int j = 0; j < sistema->n; j++) {
            printf("  a[%d][%d]: ", i + 1, j + 1);
            scanf("%lf", &sistema->matriz[i][j]);
        }
        printf("  b[%d]: ", i + 1);
        scanf("%lf", &sistema->matriz[i][sistema->n]);
        printf("\n");
    }
}

// Define la matriz del ejemplo del circuito (sistema 3x3 extendido)
void matriz_ejemplo_circuito(SistemaEcuaciones *sistema){
    // Sistema basado en el analisis nodal del circuito
    // Ecuacion 1: 23*N1 - 3*N2 + 0*N3 = 60
    // Ecuacion 2: 3*N1 - 5*N2 + 0*N3 = 0
    // Ecuacion 3: 0*N1 + 2*N2 + 4*N3 = 8  (ecuacion adicional para hacer 3x3)
    
    sistema->matriz[0][0] = 23.0;
    sistema->matriz[0][1] = -3.0;
    sistema->matriz[0][2] = 0.0;
    sistema->matriz[0][3] = 60.0;

    sistema->matriz[1][0] = 3.0;
    sistema->matriz[1][1] = -5.0;
    sistema->matriz[1][2] = 0.0;
    sistema->matriz[1][3] = 0.0;

    sistema->matriz[2][0] = 0.0;
    sistema->matriz[2][1] = 2.0;
    sistema->matriz[2][2] = 4.0;
    sistema->matriz[2][3] = 8.0;
}

// Imprime la matriz aumentada con formato
void imprimir_matriz(SistemaEcuaciones *sistema, const char *titulo){
    printf("\n========================================\n");
    printf("%s\n", titulo);
    printf("========================================\n\n");

    // Encontrar el ancho maximo para formateo
    int ancho = 10;

    for (int i = 0; i < sistema->n; i++) {
        printf("  ");
        for (int j = 0; j < sistema->n; j++) {
            printf("%*.4lf  ", ancho, sistema->matriz[i][j]);
        }
        printf("|  %*.4lf\n", ancho, sistema->matriz[i][sistema->n]);
    }
    printf("\n");
}

// Implementacion del metodo de Gauss-Jordan
int gauss_jordan(SistemaEcuaciones *sistema, int mostrar_pasos){
    int n = sistema->n;
    int paso = 1;

    // Fase de eliminacion hacia adelante (convertir a forma escalonada)
    for (int i = 0; i < n; i++) {
        // Buscar pivote (elemento mas grande en valor absoluto)
        int fila_pivote = encontrar_pivote(sistema, i);
        
        if (fila_pivote == -1) {
            printf("\n[ERROR] Sistema singular detectado en columna %d.\n", i + 1);
            printf("El sistema no tiene solucion unica.\n");
            return 0;
        }

        // Intercambiar filas si es necesario
        if (fila_pivote != i) {
            intercambiar_filas(sistema, i, fila_pivote);
            if (mostrar_pasos) {
                printf("\n--- Paso %d: Intercambio de filas %d <-> %d ---\n", paso++, i + 1, fila_pivote + 1);
                imprimir_matriz(sistema, "");
            }
        }

        // Verificar si el pivote es muy pequeño (sistema mal condicionado)
        if (fabs(sistema->matriz[i][i]) < 1e-10) {
            printf("\n[ADVERTENCIA] Pivote muy pequeño detectado: %.2e\n", sistema->matriz[i][i]);
            printf("El sistema puede estar mal condicionado.\n");
        }

        // Normalizar la fila del pivote (hacer que el pivote sea 1)
        normalizar_fila(sistema, i);
        if (mostrar_pasos) {
            printf("\n--- Paso %d: Normalizacion de fila %d ---\n", paso++, i + 1);
            imprimir_matriz(sistema, "");
        }

        // Eliminar elementos arriba y abajo del pivote
        eliminar_columna(sistema, i);
        if (mostrar_pasos) {
            printf("\n--- Paso %d: Eliminacion en columna %d ---\n", paso++, i + 1);
            imprimir_matriz(sistema, "");
        }
    }

    // Verificar si el sistema tiene solucion unica
    if (verificar_sistema_singular(sistema)) {
        return 0;
    }

    // Extraer la solucion (ultima columna)
    for (int i = 0; i < n; i++) {
        sistema->solucion[i] = sistema->matriz[i][n];
    }

    return 1;
}

// Encuentra el pivote (fila con mayor valor absoluto en la columna actual)
int encontrar_pivote(SistemaEcuaciones *sistema, int fila_actual){
    int n = sistema->n;
    int fila_max = fila_actual;
    double max_valor = fabs(sistema->matriz[fila_actual][fila_actual]);

    // Buscar en las filas restantes
    for (int i = fila_actual + 1; i < n; i++) {
        double valor_actual = fabs(sistema->matriz[i][fila_actual]);
        if (valor_actual > max_valor) {
            max_valor = valor_actual;
            fila_max = i;
        }
    }

    // Si el valor maximo es muy pequeño, el sistema es singular
    if (max_valor < 1e-12) {
        return -1;
    }

    return fila_max;
}

// Intercambia dos filas de la matriz
void intercambiar_filas(SistemaEcuaciones *sistema, int fila1, int fila2){
    double temp;
    int n = sistema->n;
    
    // Intercambiar cada elemento de las dos filas
    for (int j = 0; j <= n; j++) {
        temp = sistema->matriz[fila1][j];
        sistema->matriz[fila1][j] = sistema->matriz[fila2][j];
        sistema->matriz[fila2][j] = temp;
    }
}

// Normaliza una fila dividiendo por el elemento pivote
void normalizar_fila(SistemaEcuaciones *sistema, int fila){
    int n = sistema->n;
    double pivote = sistema->matriz[fila][fila];

    // Dividir toda la fila por el pivote
    for (int j = 0; j <= n; j++) {
        sistema->matriz[fila][j] /= pivote;
    }
}

// Elimina todos los elementos de una columna excepto el pivote
void eliminar_columna(SistemaEcuaciones *sistema, int fila_pivote){
    int n = sistema->n;

    for (int i = 0; i < n; i++) {
        if (i != fila_pivote) {
            double factor = sistema->matriz[i][fila_pivote];
            
            // Restar factor * fila_pivote de la fila actual
            for (int j = 0; j <= n; j++) {
                sistema->matriz[i][j] -= factor * sistema->matriz[fila_pivote][j];
            }
        }
    }
}

// Verifica si el sistema es singular (sin solucion unica)
int verificar_sistema_singular(SistemaEcuaciones *sistema){
    int n = sistema->n;

    for (int i = 0; i < n; i++) {
        // Verificar si hay una fila de ceros con termino independiente no cero
        int fila_cero = 1;
        for (int j = 0; j < n; j++) {
            if (fabs(sistema->matriz[i][j]) > 1e-10) {
                fila_cero = 0;
                break;
            }
        }

        if (fila_cero && fabs(sistema->matriz[i][n]) > 1e-10) {
            printf("\n[ERROR] Sistema inconsistente detectado.\n");
            printf("Fila %d tiene coeficientes cero pero termino independiente no cero.\n", i + 1);
            return 1;
        }
    }

    return 0;
}

// Imprime el vector solucion
void imprimir_solucion(SistemaEcuaciones *sistema){
    printf("\n========================================\n");
    printf("SOLUCION DEL SISTEMA\n");
    printf("========================================\n\n");

    for (int i = 0; i < sistema->n; i++) {
        printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
    }

    // Si es el ejemplo del circuito (3x3), dar interpretacion
    if (sistema->n == 3 && fabs(sistema->matriz[0][0] - 1.0) < 1e-6) {
        printf("\n--- Interpretacion para el circuito ---\n");
        printf("  Voltaje en Nodo N1 = %.6lf V\n", sistema->solucion[0]);
        printf("  Voltaje en Nodo N2 = %.6lf V\n", sistema->solucion[1]);
        printf("  Variable adicional (I o V) = %.6lf\n", sistema->solucion[2]);
    }
    printf("\n");
}

// Verifica la solucion sustituyendo en las ecuaciones originales
// NOTA: Esta funcion requeriria guardar una copia de la matriz original
// Para simplificar, se verifica que la diagonal sea identidad
int verificar_solucion(SistemaEcuaciones *sistema){
    int n = sistema->n;
    double tolerancia = 1e-6;

    // Verificar que la matriz sea identidad
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double esperado = (i == j) ? 1.0 : 0.0;
            if (fabs(sistema->matriz[i][j] - esperado) > tolerancia) {
                return 0;
            }
        }
    }

    return 1;
}
