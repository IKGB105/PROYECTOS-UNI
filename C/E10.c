/*##############################################
| 1 Nombre del programa
| Proposito: Comparar un precio y decidir se aumenta o no
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 06/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(){
    
    float precioProd, nuevoPrec;
    puts("Dame el precio del producto indicado");
    scanf("%f", &precioProd);
    
    if(precioProd <= 1500){
        nuevoPrec = precioProd * 1.11; // 11%
        // nuevoPrec = precioProd + (precioProd * .11);
    }
    else{
        nuevoPrec = precioProd * 1.08; // 8%
    }

    printf("El precio del producto importado original es: %10.2f y despues del impuesto el precio es: %10.2f", precioProd, nuevoPrec);
    return 0;
}