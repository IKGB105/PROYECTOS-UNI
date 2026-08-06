/*##############################################
| Nombre del programa: Ejemplo 12.c
| Proposito: Comparar las ventas de tres vendedores y ordenamos las mismas de mayor a menor
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 08/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(){

    float v1, v2, v3;
    printf("Dame las ventas de el vendendor 1, 2 y 3");
    scanf("%f %f %f", &v1, &v2, &v3);

    if(v1 > v2){
        if(v1 > v3){
            printf("\nVendedor 1 = %f Vendedor 2 = %f Vendedor 3 = %f", v1, v2, v3);
        }
        else{
            
        }
    }

    return 0;
}