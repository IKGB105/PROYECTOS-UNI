/*##############################################
| Nombre del programa: E16.c
| Proposito: Multipliaccion y suma de cuadrados con while
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 28/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    float n, n2, sn2 = 0;
    //NuCuad, sumaCUad
    printf("Dame un numero para obtener su cuadrado: ");
    scanf("%f", &n);

    while(n != 0){
        n2 = n * n;
        sn2 = sn2 + n2;
        printf("Dame otro numero para obtener su cuadrado (o un 0 para terminar): ");
        scanf("%f", &n);
    }
    printf("El cuadrado del numeroq ue ingresaste es: %f y la suma del cuadrado de todos los numeros que ingresate es: %f" ,n2,sn2);
    return 0;
}