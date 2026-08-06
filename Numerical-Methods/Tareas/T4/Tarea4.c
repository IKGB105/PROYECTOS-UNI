#include <stdio.h>
#include <math.h>

// Constante para el tamaño maximo del sistema
#define MAX_N 20
#define MAX_ITER 1000

// Estructura para almacenar el sistema de ecuaciones
typedef struct {
    double matriz[MAX_N][MAX_N];     // Matriz de coeficientes A
    double terminos[MAX_N];          // Vector de terminos independientes b
    double solucion[MAX_N];          // Vector solucion actual
    double solucion_anterior[MAX_N]; // Vector solucion de iteracion anterior
    int n;                           // Dimension del sistema (n x n)
    double tolerancia;               // Tolerancia para convergencia
    int max_iteraciones;             // Maximo numero de iteraciones
} SistemaEcuaciones;

// Estructura para resultados del metodo
typedef struct {
    int iteraciones;
    double error_final;
    int convergencia;
    double tiempo_ejecucion;
} ResultadoMetodo;

// ==================== DECLARACION DE FUNCIONES ====================

// Funciones principales
void mostrar_encabezado();
void ejemplo_circuito_explicacion();
void menu_principal();
void ingresar_matriz(SistemaEcuaciones *sistema);
void matriz_ejemplo_circuito(SistemaEcuaciones *sistema);
void imprimir_matriz(SistemaEcuaciones *sistema);
void imprimir_solucion(SistemaEcuaciones *sistema, const char *metodo);

// Metodos iterativos
ResultadoMetodo metodo_jacobi(SistemaEcuaciones *sistema, int mostrar_pasos);
ResultadoMetodo metodo_gauss_seidel(SistemaEcuaciones *sistema, int mostrar_pasos);

// Funciones auxiliares
int verificar_diagonal_dominante(SistemaEcuaciones *sistema);
double calcular_error(SistemaEcuaciones *sistema);
void inicializar_solucion(SistemaEcuaciones *sistema);
void copiar_solucion(SistemaEcuaciones *sistema);
void comparar_metodos(ResultadoMetodo jacobi, ResultadoMetodo gauss_seidel);

// ==================== PROGRAMA PRINCIPAL ====================

int main(){
    mostrar_encabezado();
    ejemplo_circuito_explicacion();
    menu_principal();
    return 0;
}

// ==================== IMPLEMENTACION DE FUNCIONES ====================

// Muestra el encabezado del programa
void mostrar_encabezado(){
    printf("\n");
    printf("##################################################################\n");
    printf("#    TAREA METODOS NUMERICOS: METODOS ITERATIVOS PARA SISTEMAS  #\n");
    printf("#           JACOBI Y GAUSS-SEIDEL (n x n)                       #\n");
    printf("#                 Iker Emiliano Garcia Barrera                   #\n");
    printf("##################################################################\n");
    printf("\n");
}

// Explica el ejemplo del circuito
void ejemplo_circuito_explicacion(){
    printf("########################################\n");
    printf("EJEMPLO: ANALISIS NODAL DE CIRCUITO\n");
    printf("########################################\n");
    printf("\n");
    printf("Circuito propuesto:\n");
    printf("###################\n");
    printf("\n");
    printf("Donde:\n");
    printf("  - V1 = 20V (fuente de voltaje)\n");
    printf("  - R1 = 10Ω, R2 = 5Ω, R3 = 8Ω, R4 = 6Ω\n");
    printf("  - Nodos: N1, N2, N3 (incognitas)\n");
    printf("  - GND = 0V (referencia)\n");
    printf("\n");
    printf("Aplicando la Ley de Corrientes de Kirchhoff (LCK):\n");
    printf("###################################################\n");
    printf("\n");
    printf("Nodo N1:\n");
    printf("  (V1-N1)/R1 = N1/R3 + (N1-N2)/R2 + (N1-N3)/R4\n");
    printf("  Simplificando: 10*N1 - 2*N2 - 1*N3 = 27\n");
    printf("\n");
    printf("Nodo N2:\n");
    printf("  (N1-N2)/R2 = N2/R5 + (N2-N3)/R6\n");
    printf("  Simplificando: -2*N1 + 10*N2 - 1*N3 = -24\n");
    printf("\n");
    printf("Nodo N3:\n");
    printf("  (N1-N3)/R4 + (N2-N3)/R6 = N3/R7\n");
    printf("  Simplificando: -1*N1 - 2*N2 + 10*N3 = -6\n");
    printf("\n");
    printf("Sistema de ecuaciones (diagonalmente dominante):\n");
    printf("  10*N1 - 2*N2 - 1*N3 = 27\n");
    printf("  -2*N1 + 10*N2 - 1*N3 = -24\n");
    printf("  -1*N1 - 2*N2 + 10*N3 = -6\n");
    printf("\n");
}

// Menu principal del programa
void menu_principal(){
    SistemaEcuaciones sistema;
    int opcion, metodo_opcion, mostrar_pasos;
    ResultadoMetodo resultado_jacobi, resultado_gauss_seidel;
    
    printf("\n########################################\n");
    printf("OPCIONES DE SISTEMA:\n");
    printf("########################################\n");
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
            return;
        }

        ingresar_matriz(&sistema);
    } else {
        printf("Opcion invalida.\n");
        return;
    }

    // Configurar parametros de convergencia
    printf("\nIngrese la tolerancia para convergencia (ej: 1e-6): ");
    scanf("%lf", &sistema.tolerancia);
    
    printf("Maximo numero de iteraciones (ej: 100): ");
    scanf("%d", &sistema.max_iteraciones);

    // Verificar diagonal dominante
    if (!verificar_diagonal_dominante(&sistema)) {
        printf("\n[ADVERTENCIA] El sistema NO es diagonalmente dominante.\n");
        printf("Los metodos iterativos pueden NO converger.\n");
        printf("¿Desea continuar de todos modos? (1 = Si, 0 = No): ");
        int continuar;
        scanf("%d", &continuar);
        if (!continuar) {
            return;
        }
    } else {
        printf("\n[OK] El sistema es diagonalmente dominante.\n");
        printf("Los metodos iterativos deberan converger.\n");
    }

    // Mostrar sistema
    imprimir_matriz(&sistema);

    // Menu de metodos
    do {
        printf("\n########################################\n");
        printf("MENU DE METODOS ITERATIVOS\n");
        printf("########################################\n");
        printf("1. Metodo de Jacobi\n");
        printf("2. Metodo de Gauss-Seidel\n");
        printf("3. Comparar ambos metodos\n");
        printf("4. Salir\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &metodo_opcion);

        if (metodo_opcion == 4) {
            printf("\nSaliendo del programa...\n");
            break;
        }

        printf("\n¿Desea ver el proceso iteracion por iteracion? (1 = Si, 0 = No): ");
        scanf("%d", &mostrar_pasos);

        switch (metodo_opcion) {
            case 1:
                printf("\n########################################\n");
                printf("APLICANDO METODO DE JACOBI\n");
                printf("########################################\n");
                resultado_jacobi = metodo_jacobi(&sistema, mostrar_pasos);
                
                if (resultado_jacobi.convergencia) {
                    imprimir_solucion(&sistema, "JACOBI");
                    printf("\n[EXITO] El metodo convergio en %d iteraciones.\n", resultado_jacobi.iteraciones);
                    printf("Error final: %.10e\n", resultado_jacobi.error_final);
                } else {
                    printf("\n[ERROR] El metodo NO convergio en %d iteraciones.\n", sistema.max_iteraciones);
                    printf("Error final: %.10e\n", resultado_jacobi.error_final);
                }
                break;

            case 2:
                printf("\n########################################\n");
                printf("APLICANDO METODO DE GAUSS-SEIDEL\n");
                printf("########################################\n");
                resultado_gauss_seidel = metodo_gauss_seidel(&sistema, mostrar_pasos);
                
                if (resultado_gauss_seidel.convergencia) {
                    imprimir_solucion(&sistema, "GAUSS-SEIDEL");
                    printf("\n[EXITO] El metodo convergio en %d iteraciones.\n", resultado_gauss_seidel.iteraciones);
                    printf("Error final: %.10e\n", resultado_gauss_seidel.error_final);
                } else {
                    printf("\n[ERROR] El metodo NO convergio en %d iteraciones.\n", sistema.max_iteraciones);
                    printf("Error final: %.10e\n", resultado_gauss_seidel.error_final);
                }
                break;

            case 3:
                printf("\n########################################\n");
                printf("COMPARACION DE METODOS\n");
                printf("########################################\n");
                
                printf("\nEjecutando metodo de Jacobi...\n");
                resultado_jacobi = metodo_jacobi(&sistema, 0);
                
                printf("Ejecutando metodo de Gauss-Seidel...\n");
                resultado_gauss_seidel = metodo_gauss_seidel(&sistema, 0);
                
                comparar_metodos(resultado_jacobi, resultado_gauss_seidel);
                break;

            default:
                printf("\nOpcion invalida. Intente de nuevo.\n");
                break;
        }

    } while (metodo_opcion != 4);

    printf("\n########################################\n");
    printf("PROGRAMA FINALIZADO\n");
    printf("########################################\n");
}

// Permite al usuario ingresar la matriz y terminos independientes
void ingresar_matriz(SistemaEcuaciones *sistema){
    printf("\n########################################\n");
    printf("INGRESO DE MATRIZ Y TERMINOS\n");
    printf("########################################\n");
    printf("\n");
    printf("Ingrese los coeficientes de la matriz A (%dx%d):\n", sistema->n, sistema->n);

    for (int i = 0; i < sistema->n; i++) {
        printf("\nFila %d:\n", i + 1);
        for (int j = 0; j < sistema->n; j++) {
            printf("  a[%d][%d]: ", i + 1, j + 1);
            scanf("%lf", &sistema->matriz[i][j]);
        }
    }

    printf("\nIngrese los terminos independientes (vector b):\n");
    for (int i = 0; i < sistema->n; i++) {
        printf("  b[%d]: ", i + 1);
        scanf("%lf", &sistema->terminos[i]);
    }
}

// Define la matriz del ejemplo del circuito (sistema 3x3)
void matriz_ejemplo_circuito(SistemaEcuaciones *sistema){
    // Sistema basado en el analisis nodal del circuito (diagonalmente dominante)
    // Ecuacion 1: 10*N1 - 2*N2 - 1*N3 = 27
    // Ecuacion 2: -2*N1 + 10*N2 - 1*N3 = -24
    // Ecuacion 3: -1*N1 - 2*N2 + 10*N3 = -6
    
    sistema->matriz[0][0] = 10.0;
    sistema->matriz[0][1] = -2.0;
    sistema->matriz[0][2] = -1.0;
    sistema->terminos[0] = 27.0;

    sistema->matriz[1][0] = -2.0;
    sistema->matriz[1][1] = 10.0;
    sistema->matriz[1][2] = -1.0;
    sistema->terminos[1] = -24.0;

    sistema->matriz[2][0] = -1.0;
    sistema->matriz[2][1] = -2.0;
    sistema->matriz[2][2] = 10.0;
    sistema->terminos[2] = -6.0;
}

// Imprime la matriz del sistema
void imprimir_matriz(SistemaEcuaciones *sistema){
    printf("\n########################################\n");
    printf("SISTEMA DE ECUACIONES\n");
    printf("########################################\n\n");

    int ancho = 10;

    printf("Matriz A:\n");
    for (int i = 0; i < sistema->n; i++) {
        printf("  ");
        for (int j = 0; j < sistema->n; j++) {
            printf("%*.4lf  ", ancho, sistema->matriz[i][j]);
        }
        printf("\n");
    }

    printf("\nVector b:\n");
    for (int i = 0; i < sistema->n; i++) {
        printf("  %*.4lf\n", ancho, sistema->terminos[i]);
    }
    printf("\n");
}

// Verifica si el sistema es diagonalmente dominante
int verificar_diagonal_dominante(SistemaEcuaciones *sistema){
    int n = sistema->n;
    
    for (int i = 0; i < n; i++) {
        double diagonal = fabs(sistema->matriz[i][i]);
        double suma_fila = 0.0;
        
        for (int j = 0; j < n; j++) {
            if (i != j) {
                suma_fila += fabs(sistema->matriz[i][j]);
            }
        }
        
        // Verificar diagonal dominante estricta
        if (diagonal <= suma_fila) {
            return 0;
        }
    }
    
    return 1;
}

// Inicializa la solucion con ceros
void inicializar_solucion(SistemaEcuaciones *sistema){
    for (int i = 0; i < sistema->n; i++) {
        sistema->solucion[i] = 0.0;
        sistema->solucion_anterior[i] = 0.0;
    }
}

// Copia la solucion actual a solucion_anterior
void copiar_solucion(SistemaEcuaciones *sistema){
    for (int i = 0; i < sistema->n; i++) {
        sistema->solucion_anterior[i] = sistema->solucion[i];
    }
}

// Calcula el error relativo maximo entre iteraciones
double calcular_error(SistemaEcuaciones *sistema){
    double error_max = 0.0;
    
    for (int i = 0; i < sistema->n; i++) {
        double error = fabs(sistema->solucion[i] - sistema->solucion_anterior[i]);
        
        // Error relativo si la solucion actual es diferente de cero
        if (fabs(sistema->solucion[i]) > 1e-10) {
            error = error / fabs(sistema->solucion[i]);
        }
        
        if (error > error_max) {
            error_max = error;
        }
    }
    
    return error_max;
}

// Implementacion del Metodo de Jacobi
ResultadoMetodo metodo_jacobi(SistemaEcuaciones *sistema, int mostrar_pasos){
    ResultadoMetodo resultado = {0, 0.0, 0, 0.0};
    int n = sistema->n;
    double error;
    
    // Inicializar solucion
    inicializar_solucion(sistema);
    
    if (mostrar_pasos) {
        printf("\nIteracion 0 (inicial):\n");
        for (int i = 0; i < n; i++) {
            printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
        }
    }
    
    // Iteraciones
    for (int iter = 1; iter <= sistema->max_iteraciones; iter++) {
        copiar_solucion(sistema);
        
        // Actualizar cada variable usando valores de la iteracion anterior
        for (int i = 0; i < n; i++) {
            double suma = sistema->terminos[i];
            
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    suma -= sistema->matriz[i][j] * sistema->solucion_anterior[j];
                }
            }
            
            sistema->solucion[i] = suma / sistema->matriz[i][i];
        }
        
        // Calcular error
        error = calcular_error(sistema);
        resultado.iteraciones = iter;
        resultado.error_final = error;
        
        if (mostrar_pasos) {
            printf("\nIteracion %d:\n", iter);
            for (int i = 0; i < n; i++) {
                printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
            }
            printf("  Error = %.10e\n", error);
        }
        
        // Verificar convergencia
        if (error < sistema->tolerancia) {
            resultado.convergencia = 1;
            break;
        }
    }
    
    return resultado;
}

// Implementacion del Metodo de Gauss-Seidel
ResultadoMetodo metodo_gauss_seidel(SistemaEcuaciones *sistema, int mostrar_pasos){
    ResultadoMetodo resultado = {0, 0.0, 0, 0.0};
    int n = sistema->n;
    double error;
    
    // Inicializar solucion
    inicializar_solucion(sistema);
    
    if (mostrar_pasos) {
        printf("\nIteracion 0 (inicial):\n");
        for (int i = 0; i < n; i++) {
            printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
        }
    }
    
    // Iteraciones
    for (int iter = 1; iter <= sistema->max_iteraciones; iter++) {
        copiar_solucion(sistema);
        
        // Actualizar cada variable usando valores mas recientes
        for (int i = 0; i < n; i++) {
            double suma = sistema->terminos[i];
            
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    // Usar valores ya actualizados en esta iteracion
                    suma -= sistema->matriz[i][j] * sistema->solucion[j];
                }
            }
            
            sistema->solucion[i] = suma / sistema->matriz[i][i];
        }
        
        // Calcular error
        error = calcular_error(sistema);
        resultado.iteraciones = iter;
        resultado.error_final = error;
        
        if (mostrar_pasos) {
            printf("\nIteracion %d:\n", iter);
            for (int i = 0; i < n; i++) {
                printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
            }
            printf("  Error = %.10e\n", error);
        }
        
        // Verificar convergencia
        if (error < sistema->tolerancia) {
            resultado.convergencia = 1;
            break;
        }
    }
    
    return resultado;
}

// Imprime el vector solucion
void imprimir_solucion(SistemaEcuaciones *sistema, const char *metodo){
    printf("\n########################################\n");
    printf("SOLUCION - METODO %s\n", metodo);
    printf("########################################\n\n");

    for (int i = 0; i < sistema->n; i++) {
        printf("  x[%d] = %.10lf\n", i + 1, sistema->solucion[i]);
    }

    // Si es el ejemplo del circuito (3x3), dar interpretacion
    if (sistema->n == 3) {
        printf("\n--- Interpretacion para el circuito ---\n");
        printf("  Voltaje en Nodo N1 = %.6lf V\n", sistema->solucion[0]);
        printf("  Voltaje en Nodo N2 = %.6lf V\n", sistema->solucion[1]);
        printf("  Voltaje en Nodo N3 = %.6lf V\n", sistema->solucion[2]);
    }
    printf("\n");
}

// Compara los resultados de ambos metodos
void comparar_metodos(ResultadoMetodo jacobi, ResultadoMetodo gauss_seidel){
    printf("\n########################################\n");
    printf("TABLA COMPARATIVA DE METODOS\n");
    printf("########################################\n\n");

    printf("%-20s | %-15s | %-15s\n", "Metodo", "Jacobi", "Gauss-Seidel");
    printf("###-------------------------------------------------------\n");
    
    printf("%-20s | %-15d | %-15d\n", "Iteraciones", 
           jacobi.iteraciones, gauss_seidel.iteraciones);
    
    printf("%-20s | %-15.6e | %-15.6e\n", "Error final", 
           jacobi.error_final, gauss_seidel.error_final);
    
    printf("%-20s | %-15s | %-15s\n", "Convergencia", 
           jacobi.convergencia ? "SI" : "NO", 
           gauss_seidel.convergencia ? "SI" : "NO");
    
    printf("\n");
    
    // Analisis de resultados
    printf("########################################\n");
    printf("ANALISIS COMPARATIVO\n");
    printf("########################################\n\n");
    
    if (jacobi.convergencia && gauss_seidel.convergencia) {
        printf("Ambos metodos convergieron exitosamente.\n\n");
        
        if (gauss_seidel.iteraciones < jacobi.iteraciones) {
            int diferencia = jacobi.iteraciones - gauss_seidel.iteraciones;
            double porcentaje = (diferencia * 100.0) / jacobi.iteraciones;
            printf("-> Gauss-Seidel fue mas rapido por %d iteraciones (%.1f%% menos).\n", 
                   diferencia, porcentaje);
        } else if (jacobi.iteraciones < gauss_seidel.iteraciones) {
            int diferencia = gauss_seidel.iteraciones - jacobi.iteraciones;
            double porcentaje = (diferencia * 100.0) / gauss_seidel.iteraciones;
            printf("-> Jacobi fue mas rapido por %d iteraciones (%.1f%% menos).\n", 
                   diferencia, porcentaje);
        } else {
            printf("-> Ambos metodos convergieron en el mismo numero de iteraciones.\n");
        }
        
        printf("\nEn general, Gauss-Seidel suele converger mas rapido porque utiliza\n");
        printf("los valores mas recientes en cada iteracion.\n");
        
    } else if (!jacobi.convergencia && !gauss_seidel.convergencia) {
        printf("Ninguno de los metodos convergio.\n");
        printf("Posibles causas:\n");
        printf("  - El sistema no es diagonalmente dominante\n");
        printf("  - Se necesitan mas iteraciones\n");
        printf("  - La tolerancia es muy estricta\n");
    } else {
        printf("Solo %s convergio.\n", 
               jacobi.convergencia ? "Jacobi" : "Gauss-Seidel");
    }
    
    printf("\n");
}
