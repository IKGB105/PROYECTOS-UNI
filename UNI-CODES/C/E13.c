/*##############################################
| Nombre del programa: E13.c
| Proposito: Casos 
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 20/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    unsigned int matAl, carrAl, semAl;
    float promAl;

    printf("\nIngresa la matricula del alumno: ");
    scanf("%d",& matAl);

    printf("\nIngresa el semestre del alumno: ");
    scanf("%d",& semAl);

    printf("\nIngresa el promedio del alumno: ");
    scanf("%f",& promAl);

    printf("\nIngresa la carrera (1.Industrial, 2.Telematica, 3.Computacion, 4. Mecanica) ");
    scanf("%d",& carrAl);


    switch(carrAl)
    {
        case 1:
            if((semAl>= 6) && (promAl >= 8.5))
            {
                printf("\n %d, %d, %5.2f", matAl, semAl, promAl);
            }else{
                printf("\n El alumno no cumple con los requisitos");
            }
        break;

        case 2:
            if(semAl>= 5 && (promAl >= 9))
            {
                printf("\n %d, %d, %5.2f", matAl, semAl, promAl);
            }else{
                printf("\n El alumno no cumple con los requisitos");
            }
        break;

        case 3:
            if((semAl>= 6) && (promAl >= 8.8))
            {
                printf("\n %d, %d, %5.2f", matAl, semAl, promAl);
            }else{
                printf("\n El alumno no cumple con los requisitos");
            }
        break;

        case 4:
            if((semAl>= 7) && (promAl >= 9))
            {
                printf("\n %d, %d, %5.2f", matAl, semAl, promAl);
            }else{
                printf("\n El alumno no cumple con los requisitos");
            }
        break;

        default: 
        printf("\n Error al ingresar la carrera");

    }

}