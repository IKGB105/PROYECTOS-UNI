/*##############################################
| Nombre del programa: Act12.c
| Proposito:  Escribe un programa en C que resuelva lo siguiente:
| 1.- El promedio de calificaciones de cada alumno.
| 2.- El promedio del grupo en cada examen.
| 3.- El examen que tuvo el mayor promedio de calificación.
|
| Fecha Nombre 
|-----------------------------------------------
| 26/11/2023 IKGB
##############################################*/

#include <stdio.h>

int main() {
    int num_alumnos;
    int orden[4] = {1,2,3,4};
    float promediosexa[4];
    printf("Ingrese la cantidad de alumnos: ");
    scanf("%d", &num_alumnos);
    char nombres[num_alumnos][50];
    float calificaciones[num_alumnos][4];

    for (int i = 0; i < num_alumnos; ++i) {
        printf("\n");
        printf("Ingrese el nombre del alumno %d: ", i + 1);
        scanf("%s", nombres[i]);
        printf("\n");
        printf("Ingrese las cuatro calificaciones del alumno %d:\n", i + 1);

        for (int j = 0; j < 4; ++j) {
            printf("Calificación %d: ", j + 1);
            scanf("%f", &calificaciones[i][j]);
        }
    }

    printf("\nLa calificación y promedio de cada alumno es:\n\n");

    for (int i = 0; i < num_alumnos; ++i) {
        printf("Alumno #%d  Nombre: %s", i+1, nombres[i]);
        //printf("Calificación: ");
        float promedio = 0.0;
        for (int j = 0; j < 4; ++j) {
            //printf("%.2f ", calificaciones[i][j]);
            promedio += calificaciones[i][j];
        }
        promedio /= 4; 
        printf("\nPromedio: %.2f", promedio);
        printf("\n\n");
    }

    for (int j = 0; j < 4; ++j) {
        printf("El promedio del examen #%d es: ", j + 1);
        float promedioexa = 0.0;

        for (int i = 0; i < num_alumnos; ++i) {
            promedioexa += calificaciones[i][j];
        }
        
        promedioexa /= num_alumnos;  
        printf("%.2f", promedioexa);
        printf("\n");
        promediosexa[j] = promedioexa;
    }

    for(int i =0; i < 3; i++){
        if(promediosexa[i] <= promediosexa[i+1]){
            int aux1 = 0, aux2;
            aux1 = promediosexa[i];
            aux2 = orden[i];
            promediosexa[i] = promediosexa[i+1];
            orden[i] = orden[i+1];
            promediosexa[i+1] = aux1;
            orden[i+1] = aux2;
        }
    }
    printf("\nEl examen #%d tuvo el mayor promedio: %.2f", orden[0], promediosexa[0]);
    return 0; 
}