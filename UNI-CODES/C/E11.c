/*##############################################
| Nombre del programa: Ejemplo 11
| Proposito: Comparar tres valores y verificar si se satisface una condicion
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 08/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(){
    float R, T, Q;
    printf("Dame los valores para R, T y Q: ");
    scanf("%f %f %f", &R, &T, &Q);

    if((R*R*R*R)-(T*T*T)+(4*(Q*Q)) < 820){
        printf("\nEl valor de R = %f, el volr de T = %f y el valor de Q = %f ", R, T, Q);
    }
    else {
        printf("\nLa condicion no se cumple ");
        //printf("%f", (R*R*R*R)-(T*T*T)+(4*(Q*Q)));
    }

    return 0;
}