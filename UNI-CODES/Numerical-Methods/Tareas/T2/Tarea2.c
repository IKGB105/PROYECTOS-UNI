#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Estructura para parametros de busqueda
typedef struct {
    double x0;          // Valor inicial para Newton-Raphson, primer valor para Secante
    double x1;          // Segundo valor inicial para Secante (no usado en Newton-Raphson)
    double tolerancia;
    int max_iteraciones;
} ParametrosBusqueda;

// Declaracion de funciones principales
double funcion_evaluar(double x);
double derivada_evaluar(double x);
void mostrar_funcion();
void interfaz(ParametrosBusqueda *parametros);
void newton_raphson(ParametrosBusqueda parametros);
void secante(ParametrosBusqueda parametros);

// Funciones auxiliares para Newton-Raphson
double calcular_siguiente_newton(double x_actual, double fx, double dfx);
int verificar_derivada_cero(double dfx, double x);
void imprimir_cabecera_newton();
void imprimir_resultado_newton(double x_final, int iteraciones, double tolerancia, double error);

// Funciones auxiliares para Secante
double calcular_siguiente_secante(double x_anterior, double x_actual, double f_anterior, double f_actual);
int verificar_division_secante(double f_actual, double f_anterior);
void imprimir_cabecera_secante();
void imprimir_resultado_secante(double x_final, int iteraciones, double tolerancia, double error);

int main(){
    ParametrosBusqueda parametros;

    printf("\n");
    printf("#################################################################\n");
    printf("#     TAREA METODOS NUMERICOS: NEWTON-RAPHSON Y SECANTE        #\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("#################################################################\n");
    printf("\n");
    
    // Mostrar la funcion que se va a evaluar
    mostrar_funcion();
    
    printf("\nIngrese la tolerancia para el criterio de parada (ej: 1e-6): ");
    scanf("%lf", &parametros.tolerancia);

    printf("Maximo numero de iteraciones: ");
    scanf("%d", &parametros.max_iteraciones);

    interfaz(&parametros);

    return 0;
}

// Funcion a evaluar: f(x) = cos(x) - x
// Puede modificar esta funcion segun sea necesario
// Puede usar funciones de math.h como: sin, cos, tan, exp, log, sqrt, pow, etc.
// Ejemplos:
//   - f(x) = x^3 - 2x - 5           -->  return pow(x, 3) - 2*x - 5;
//   - f(x) = e^x - 3x               -->  return exp(x) - 3*x;
//   - f(x) = x*sin(x) - 1           -->  return x*sin(x) - 1;
//   - f(x) = ln(x) + x^2 - 3        -->  return log(x) + pow(x, 2) - 3;
//   - f(x) = sqrt(x) - cos(x)       -->  return sqrt(x) - cos(x);
double funcion_evaluar(double x){
    return cos(x) - x;
}

// Derivada de la funcion: f'(x) = -sin(x) - 1
// Debe corresponder a la derivada de la funcion anterior
// Ejemplos de derivadas:
//   - f(x) = x^3 - 2x - 5           -->  f'(x) = 3x^2 - 2
//   - f(x) = e^x - 3x               -->  f'(x) = e^x - 3
//   - f(x) = x*sin(x) - 1           -->  f'(x) = sin(x) + x*cos(x)
//   - f(x) = ln(x) + x^2 - 3        -->  f'(x) = 1/x + 2x
//   - f(x) = sqrt(x) - cos(x)       -->  f'(x) = 1/(2*sqrt(x)) + sin(x)
double derivada_evaluar(double x){
    return -sin(x) - 1;
}

// Muestra la funcion que se va a evaluar
void mostrar_funcion(){
    printf("================================================================\n");
    printf("Funcion a evaluar:\n");
    printf("  f(x)  = cos(x) - x\n");
    printf("  f'(x) = -sin(x) - 1\n");
    printf("\n");
    printf("NOTA: Puede modificar las funciones 'funcion_evaluar' y\n");
    printf("      'derivada_evaluar' en el codigo para usar cualquier\n");
    printf("      funcion matematica (trigonometricas, exponenciales,\n");
    printf("      logaritmicas, raices, polinomiales, etc.)\n");
    printf("================================================================\n");
}

// ==================== FUNCIONES AUXILIARES NEWTON-RAPHSON ====================

// Calcula la siguiente aproximacion usando la formula de Newton-Raphson
double calcular_siguiente_newton(double x_actual, double fx, double dfx){
    return x_actual - fx / dfx;
}

// Verifica si la derivada es muy cercana a cero
// Retorna 1 si hay error (derivada cercana a cero), 0 si esta bien
int verificar_derivada_cero(double dfx, double x){
    if (fabs(dfx) < 1e-12) {
        printf("\nERROR: La derivada es muy cercana a cero (f'(%.10lf) = %.2e).\n", x, dfx);
        printf("El metodo no puede continuar. Intente con otro valor inicial.\n");
        return 1;
    }
    return 0;
}

// Imprime la cabecera de la tabla de iteraciones de Newton-Raphson
void imprimir_cabecera_newton(){
    printf("\nTabla de iteraciones:\n");
    printf("----------------------------------------------------------------\n");
    printf(" Iter |      x_i       |     f(x_i)     |    f'(x_i)     |    Error\n");
    printf("----------------------------------------------------------------\n");
}

// Imprime el resultado final de Newton-Raphson
void imprimir_resultado_newton(double x_final, int iteraciones, double tolerancia, double error){
    printf("----------------------------------------------------------------\n");
    printf("\n=== RAIZ ENCONTRADA ===\n");
    printf("Raiz aproximada: x = %.10lf\n", x_final);
    printf("f(%.10lf) = %.10lf\n", x_final, funcion_evaluar(x_final));
    printf("Iteraciones: %d\n", iteraciones);
    printf("Tolerancia utilizada: %.2e\n", tolerancia);
    printf("Error final: %.2e\n", error);
}

// ==================== FUNCIONES AUXILIARES SECANTE ====================

// Calcula la siguiente aproximacion usando la formula de la Secante
double calcular_siguiente_secante(double x_anterior, double x_actual, double f_anterior, double f_actual){
    return x_actual - f_actual * (x_actual - x_anterior) / (f_actual - f_anterior);
}

// Verifica si hay division por cero en el metodo de la Secante
// Retorna 1 si hay error, 0 si esta bien
int verificar_division_secante(double f_actual, double f_anterior){
    if (fabs(f_actual - f_anterior) < 1e-12) {
        printf("\nERROR: f(x_i) - f(x_{i-1}) es muy cercano a cero.\n");
        printf("El metodo no puede continuar. Intente con otros valores iniciales.\n");
        return 1;
    }
    return 0;
}

// Imprime la cabecera de la tabla de iteraciones de la Secante
void imprimir_cabecera_secante(){
    printf("\nTabla de iteraciones:\n");
    printf("----------------------------------------------------------------\n");
    printf(" Iter |      x_i       |     f(x_i)     |    Error\n");
    printf("----------------------------------------------------------------\n");
}

// Imprime el resultado final del metodo de la Secante
void imprimir_resultado_secante(double x_final, int iteraciones, double tolerancia, double error){
    printf("----------------------------------------------------------------\n");
    printf("\n=== RAIZ ENCONTRADA ===\n");
    printf("Raiz aproximada: x = %.10lf\n", x_final);
    printf("f(%.10lf) = %.10lf\n", x_final, funcion_evaluar(x_final));
    printf("Iteraciones: %d\n", iteraciones);
    printf("Tolerancia utilizada: %.2e\n", tolerancia);
    printf("Error final: %.2e\n", error);
}

// ==================== MENU E INTERFAZ ====================

void interfaz(ParametrosBusqueda *parametros){
    int opcion;
    do{
        printf("\n");
        printf("################################################################\n");
        printf("#                      MENU PRINCIPAL                          #\n");
        printf("################################################################\n");
        printf("#  1. Ejecutar Metodo de Newton-Raphson                        #\n");
        printf("#  2. Ejecutar Metodo de la Secante                            #\n");
        printf("#  3. Salir                                                    #\n");
        printf("################################################################\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
            case 1:
                printf("\nIngrese el valor inicial x0 para Newton-Raphson: ");
                scanf("%lf", &parametros->x0);
                newton_raphson(*parametros);
                break;
            case 2:
                printf("\nIngrese el primer valor inicial x0 para el Metodo de la Secante: ");
                scanf("%lf", &parametros->x0);
                printf("Ingrese el segundo valor inicial x1 para el Metodo de la Secante: ");
                scanf("%lf", &parametros->x1);
                secante(*parametros);
                break;
            case 3:
                printf("\nHasta la proxima!\n\n");
                break;
            default:
                printf("Opcion no valida. Intente de nuevo.\n");
                break;
        }
    } while (opcion != 3);
}

void newton_raphson(ParametrosBusqueda parametros){
    printf("\n================================================================\n");
    printf("           METODO DE NEWTON-RAPHSON\n");
    printf("================================================================\n");
    printf("Valor inicial: x0 = %.10lf\n", parametros.x0);
    printf("Tolerancia: %.2e\n", parametros.tolerancia);
    
    imprimir_cabecera_newton();
    
    double x = parametros.x0;
    
    for(int i = 0; i < parametros.max_iteraciones; i++){
        double fx = funcion_evaluar(x);
        double dfx = derivada_evaluar(x);
        
        // Verificar que la derivada no sea cero
        if (verificar_derivada_cero(dfx, x)) {
            return;
        }
        
        // Calcular siguiente aproximacion
        double x_nuevo = calcular_siguiente_newton(x, fx, dfx);
        double error = fabs(x_nuevo - x);
        
        // Imprimir fila de la tabla
        printf("%5d | %14.10lf | %14.10lf | %14.10lf | %.2e\n", 
               i + 1, x, fx, dfx, error);
        
        // Verificar convergencia
        if (fabs(fx) < parametros.tolerancia || error < parametros.tolerancia) {
            imprimir_resultado_newton(x_nuevo, i + 1, parametros.tolerancia, error);
            return;
        }
        
        x = x_nuevo;
    }
    
    // No convergio
    printf("----------------------------------------------------------------\n");
    printf("\nSe alcanzo el maximo de iteraciones (%d) sin converger.\n", parametros.max_iteraciones);
    printf("Ultima aproximacion: x = %.10lf\n", x);
    printf("f(%.10lf) = %.10lf\n", x, funcion_evaluar(x));
}

void secante(ParametrosBusqueda parametros){
    printf("\n================================================================\n");
    printf("           METODO DE LA SECANTE\n");
    printf("================================================================\n");
    printf("Valores iniciales: x0 = %.10lf, x1 = %.10lf\n", parametros.x0, parametros.x1);
    printf("Tolerancia: %.2e\n", parametros.tolerancia);
    
    imprimir_cabecera_secante();
    
    double x_anterior = parametros.x0;
    double x_actual = parametros.x1;
    
    for(int i = 0; i < parametros.max_iteraciones; i++){
        double f_anterior = funcion_evaluar(x_anterior);
        double f_actual = funcion_evaluar(x_actual);
        
        // Verificar que no haya division por cero
        if (verificar_division_secante(f_actual, f_anterior)) {
            return;
        }
        
        // Calcular siguiente aproximacion
        double x_nuevo = calcular_siguiente_secante(x_anterior, x_actual, f_anterior, f_actual);
        double error = fabs(x_nuevo - x_actual);
        
        // Imprimir fila de la tabla
        printf("%5d | %14.10lf | %14.10lf | %.2e\n", 
               i + 1, x_actual, f_actual, error);
        
        // Verificar convergencia
        if (fabs(f_actual) < parametros.tolerancia || error < parametros.tolerancia) {
            imprimir_resultado_secante(x_nuevo, i + 1, parametros.tolerancia, error);
            return;
        }
        
        // Actualizar valores para la siguiente iteracion
        x_anterior = x_actual;
        x_actual = x_nuevo;
    }
    
    // No convergio
    printf("----------------------------------------------------------------\n");
    printf("\nSe alcanzo el maximo de iteraciones (%d) sin converger.\n", parametros.max_iteraciones);
    printf("Ultima aproximacion: x = %.10lf\n", x_actual);
    printf("f(%.10lf) = %.10lf\n", x_actual, funcion_evaluar(x_actual));
}