#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Estructura para parametros de busqueda
typedef struct {
    double a;
    double b;
    double tolerancia;
    int max_iteraciones;
} ParametrosBusqueda;

void polinomio(int orden, double polinomio_salida[]);
void mostrar_polinomio(double polinomio[], int grado);
int evaluar_intervalo(double polinomio[], int grado, ParametrosBusqueda *parametros);
double funcion_evaluar(double x, double polinomio[], int grado);
void interfaz(double polinomio[], int grado, const ParametrosBusqueda *parametros);
void biseccion(double polinomio[], int grado, ParametrosBusqueda parametros);
void regla_falsa(double polinomio[], int grado, ParametrosBusqueda parametros);

int main(){
    int grado;
    ParametrosBusqueda parametros;

    printf("\n");
    printf("#################################################################\n");
    printf("#        TAREA METODOS NUMERICOS: BISECCION Y REGLA FALSA       #\n");
    printf("#                 Iker Emiliano Garcia Barrera                  #\n");
    printf("#################################################################\n");
    printf("\n");
    
    printf("Ingrese el grado del polinomio: ");
    scanf("%d", &grado);

    if (grado < 1) {
        printf("Error: Grado invalido.\n");
        return 1;
    }

    double polinomio_datos[grado + 1];
    polinomio(grado, polinomio_datos);
    mostrar_polinomio(polinomio_datos, grado);

    printf("Ingrese el intervalo de busqueda [a, b]:\n");
    printf("a = ");
    scanf("%lf", &parametros.a);
    printf("b = ");
    scanf("%lf", &parametros.b);
    
    if (!evaluar_intervalo(polinomio_datos, grado, &parametros)) {
        return 1;
    }
    
    printf("Ingrese la tolerancia para el criterio de parada (ej: 0.0001): ");
    scanf("%lf", &parametros.tolerancia);

    printf("Maximo numero de iteraciones: ");
    scanf("%d", &parametros.max_iteraciones);

    interfaz(polinomio_datos, grado, &parametros);

    return 0;
}

void polinomio(int orden, double polinomio_salida[]){
    printf("Ingrese los coeficientes del polinomio:\n");
    for (int i = 0; i <= orden; i++) {
        if (i == 0) {
            printf("  a_%d (termino independiente): ", i);
        } else if (i == 1) {
            printf("  a_%d (coeficiente de x): ", i);
        } else {
            printf("  a_%d (coeficiente de x^%d): ", i, i);
        }
        scanf("%lf", &polinomio_salida[i]);
    }
}

void mostrar_polinomio(double polinomio[], int grado) {
    printf("\nEl polinomio que ha ingresado es:\n");
    printf("f(x) = ");
    int primer_termino = 1; 
    
    for (int i = grado; i >= 0; i--) {
        if (fabs(polinomio[i]) < 1e-10) {
            continue;
        }
        
        if (!primer_termino) {
            if (polinomio[i] > 0) {
                printf(" + ");
            } else {
                printf(" - ");
            }
        } else {
            if (polinomio[i] < 0) {
                printf("-");
            }
            primer_termino = 0;
        }
        
        double coef = fabs(polinomio[i]);
        
        if (i == 0) {
            printf("%.4lf", coef);
        } else if (i == 1) {
            if (coef > 0.9999 && coef < 1.0001) {
                printf("x");
            } else {
                printf("%.4lfx", coef);
            }
        } else {
            if (coef > 0.9999 && coef < 1.0001) {
                printf("x^%d", i);
            } else {
                printf("%.4lfx^%d", coef, i);
            }
        }
    }
    printf("\n\n");
}

int evaluar_intervalo(double polinomio[], int grado, ParametrosBusqueda *parametros){
    double fa = funcion_evaluar(parametros->a, polinomio, grado);
    double fb = funcion_evaluar(parametros->b, polinomio, grado);
    
    printf("\nVerificacion del intervalo:\n");
    printf("f(%.6lf) = %.6lf\n", parametros->a, fa);
    printf("f(%.6lf) = %.6lf\n", parametros->b, fb);
    printf("f(a) * f(b) = %.6lf\n\n", fa * fb);
    
    if (fa * fb >= 0) {
        printf("ERROR: El intervalo [%.6lf, %.6lf] no cumple con el Teorema del Valor Intermedio.\n", 
               parametros->a, parametros->b);
        printf("Se requiere que f(a) * f(b) < 0 para garantizar una raiz en el intervalo.\n");
        printf("Por favor, intente con otro intervalo.\n");
        return 0;
    }
    
    printf("El intervalo [%.6lf, %.6lf] es valido (f(a) * f(b) < 0).\n", 
           parametros->a, parametros->b);
    return 1;
}

double funcion_evaluar(double x, double polinomio[], int grado){
    double resultado = polinomio[grado];
    for (int i = grado - 1; i >= 0; i--) {
        resultado = resultado * x + polinomio[i];
    }
    return resultado;
}

void interfaz(double polinomio[], int grado, const ParametrosBusqueda *parametros){
    int opcion;
    do{
        printf("\n");
        printf("################################################################\n");
        printf("#                      MENU PRINCIPAL                          #\n");
        printf("################################################################\n");
        printf("#  1. Ejecutar Metodo de la Biseccion                          #\n");
        printf("#  2. Ejecutar Metodo de la Regla Falsa                        #\n");
        printf("#  3. Salir                                                    #\n");
        printf("################################################################\n");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
            case 1:
                biseccion(polinomio, grado, *parametros);
                break;
            case 2:
                regla_falsa(polinomio, grado, *parametros);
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

void biseccion(double polinomio[], int grado, ParametrosBusqueda parametros){
    printf("\n================================================================\n");
    printf("           METODO DE LA BISECCION\n");
    printf("================================================================\n");
    
    double a = parametros.a;
    double b = parametros.b;
    
    for(int i = 0; i < parametros.max_iteraciones; i++){
        double c = (a + b) / 2.0;
        double fa = funcion_evaluar(a, polinomio, grado);
        double fc = funcion_evaluar(c, polinomio, grado);
        double error = fabs(b - a) / 2.0;

        printf("Iteracion %3d: a = %12.8lf, b = %12.8lf, c = %12.8lf, f(c) = %12.8lf, error = %.8lf\n", 
               i + 1, a, b, c, fc, error);

        if (fabs(fc) < parametros.tolerancia || error < parametros.tolerancia) {
            printf("\n=== RAIZ ENCONTRADA ===\n");
            printf("Raiz: x = %.10lf\n", c);
            printf("f(%.10lf) = %.10lf\n", c, fc);
            printf("Iteraciones: %d\n", i + 1);
            printf("Tolerancia utilizada: %.2e\n", parametros.tolerancia);
            printf("Error final: %.2e\n", fabs(fc));
            return;
        }

        if (fc * fa < 0) {
            b = c;
        } else {
            a = c;
        }
    }
    
    printf("\nSe alcanz el maximo de iteraciones (%d) sin converger.\n", parametros.max_iteraciones);
    printf("  Ultima aproximacion: x = %.10lf\n", (a + b) / 2.0);
}

void regla_falsa(double polinomio[], int grado, ParametrosBusqueda parametros){
    printf("\n================================================================\n");
    printf("           METODO DE LA REGLA FALSA\n");
    printf("================================================================\n");
    
    double a = parametros.a;
    double b = parametros.b;
    
    for(int i = 0; i < parametros.max_iteraciones; i++){
        double fa = funcion_evaluar(a, polinomio, grado);
        double fb = funcion_evaluar(b, polinomio, grado);
        double c = (a * fb - b * fa) / (fb - fa);
        double fc = funcion_evaluar(c, polinomio, grado);
        double error = fabs(fc);

        printf("Iteracion %3d: a = %12.8lf, b = %12.8lf, c = %12.8lf, f(c) = %12.8lf, error = %.8lf\n", 
               i + 1, a, b, c, fc, error);

        if (fabs(fc) < parametros.tolerancia) {
            printf("\nRaiz encontrada: x = %.10lf\n", c);
            printf("  f(%.10lf) = %.10lf\n", c, fc);
            printf("  Iteraciones: %d\n", i + 1);
            return;
        }

        if (fc * fa < 0) {
            b = c;
        } else {
            a = c;
        }
    }
    
    printf("\nSe alcanzo el maximo de iteraciones (%d) sin converger.\n", parametros.max_iteraciones);
    double fa = funcion_evaluar(a, polinomio, grado);
    double fb = funcion_evaluar(b, polinomio, grado);
    double c = (a * fb - b * fa) / (fb - fa);
    printf("  Ultima aproximacion: x = %.10lf\n", c);
}