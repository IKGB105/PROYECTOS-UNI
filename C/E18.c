/*##############################################
| Nombre del programa: E18.c
| Proposito: Programa de arreglo de suma del cuadrado de los numeros  
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 05/10/2023 IKGB
##############################################*/

#include <stdio.h>

int main()
{
    int NumMax;

    printf ("\n dame el numero de numeros reales que quieres calcular: ");
    scanf("%d", &NumMax);

    float vecnum[NumMax];

    for ( int i = 0; i < NumMax; i++)
    {
        printf("\n Dame el numero %d real: ", (i + 1));
        scanf("%f", &vecnum[i]);
    }
    
    float suma = 0;

    for ( int i = 0; i <= NumMax; i++)
    {
        suma = suma + (vecnum[i] * vecnum[i]);
    }
    
    printf("La suma del cuadrado de cada numero del vector es: %0.2f", suma);
    return 0;

}

