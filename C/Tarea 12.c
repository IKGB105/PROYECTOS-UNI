/*##############################################
| Nombre del programa: Act14.c
| Proposito:  Hacer el ejercicio 12 con funciones
|
| Fecha Nombre 
|-----------------------------------------------
| 26/11/2023 IKGB
##############################################*/

#include <stdio.h>

void ingresarDatos(int num_alumnos, char nombres[num_alumnos][50], float calificaciones[num_alumnos][4]);
void imprimirCalificaciones(int num_alumnos, char nombres[num_alumnos][50], float calificaciones[num_alumnos][4]);
void calcularPromedioAlumnos(int num_alumnos, float promediosexa[4], float calificaciones[num_alumnos][4]);
void encontrarMejorExamen(float promediosexa[4], int orden[4]);

int main() {
    int num_alumnos;
    int orden[4] = {1, 2, 3, 4};
    float promediosexa[4];

    printf("Ingrese la cantidad de alumnos: ");
    scanf("%d", &num_alumnos);

    char nombres[num_alumnos][50];
    float calificaciones[num_alumnos][4];

    ingresarDatos(num_alumnos, nombres, calificaciones);
    imprimirCalificaciones(num_alumnos, nombres, calificaciones);
    calcularPromedioAlumnos(num_alumnos, promediosexa, calificaciones);
    encontrarMejorExamen(promediosexa, orden);

    return 0;
}

void ingresarDatos(int num_alumnos, char nombres[num_alumnos][50], float calificaciones[num_alumnos][4]) {
    for (int i = 0; i < num_alumnos; ++i) {
        printf("\nIngrese el nombre del alumno %d: ", i + 1);
        scanf("%s", nombres[i]);
        printf("Ingrese las cuatro calificaciones del alumno %d:\n", i + 1);

        for (int j = 0; j < 4; ++j) {
            printf("Calificación %d: ", j + 1);
            scanf("%f", &calificaciones[i][j]);
        }
    }
}

void imprimirCalificaciones(int num_alumnos, char nombres[num_alumnos][50], float calificaciones[num_alumnos][4]) {
    printf("\nLa calificación y promedio de cada alumno es:\n\n");

    for (int i = 0; i < num_alumnos; ++i) {
        printf("Alumno #%d  Nombre: %s", i + 1, nombres[i]);
        float promedio = 0.0;

        for (int j = 0; j < 4; ++j) {
            promedio += calificaciones[i][j];
        }

        promedio /= 4;
        printf("\nPromedio: %.2f\n\n", promedio);
    }
}

void calcularPromedioAlumnos(int num_alumnos, float promediosexa[4], float calificaciones[num_alumnos][4]) {
    for (int j = 0; j < 4; ++j) {
        printf("El promedio del examen #%d es: ", j + 1);
        float promedioexa = 0.0;

        for (int i = 0; i < num_alumnos; ++i) {
            promedioexa += calificaciones[i][j];
        }

        promedioexa /= num_alumnos;
        printf("%.2f\n", promedioexa);
        promediosexa[j] = promedioexa;
    }
}

void encontrarMejorExamen(float promediosexa[4], int orden[4]) {
    for (int i = 0; i < 3; i++) {
        if (promediosexa[i] <= promediosexa[i + 1]) {
            float aux1 = 0;
            int aux2;

            aux1 = promediosexa[i];
            aux2 = orden[i];

            promediosexa[i] = promediosexa[i + 1];
            orden[i] = orden[i + 1];

            promediosexa[i + 1] = aux1;
            orden[i + 1] = aux2;
        }
    }
    printf("\nEl examen #%d tuvo el mayor promedio: %.2f\n", orden[0], promediosexa[0]);
}
