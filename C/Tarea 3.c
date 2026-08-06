/*##############################################
| Nombre del programa: Act4.c
| Proposito: N números enteros, obtenga la suma de los números pares y el promedio de los impares con while
| Fecha Nombre 
|-----------------------------------------------
| 18/10/2023 IKGB
##############################################*/

#include <stdio.h>

int main()
{
    int NE = 0, x = 0, count = 0, sumpar = 0, sumimpar = 0, z = 1;
    float promedio = 0.0;

    printf("Numeros enteros deseas poner: ");
    scanf("%d", &x);

    while(z <= x){
        printf("\nIntrodusca los numeros que quiere: ");
        scanf("%d", &NE);
        int CK = NE % 2;

        if(CK == 0){
            sumpar = sumpar + NE;
        }
        else{
            sumimpar = sumimpar + NE;
            count++;
        }
        z++;
    }
    printf("\nLa suma de los numeros pares es: %d", sumpar);
    promedio = sumimpar/count;
    printf("\nEl promedio de los numeros impares es: %d", sumimpar);
    printf("\nEl promedio de los numeros impares es: %f", promedio);

}