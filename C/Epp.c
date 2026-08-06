/*##############################################
| Nombre del programa: E19.c
| Proposito: Burbuja
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 11/10/2023 IKGB
##############################################*/

#include <stdio.h>

int main()
{   
    int vecDes[10] ={97, 80, 15, 22000, 1500, 23, 700, 0 , 10, 5};
    int aux1, N = 10;

    while(N){
        for(int i = 0; i <=9; i++){
            if(vecDes[i] > vecDes[i+1]){
                aux1 = vecDes[i+1];
                vecDes[i+1] = vecDes[i];
                vecDes[i] = aux1;
                for(int i = 0; i <= 9; i++){
                    printf(" %d", vecDes[i]);
                    }
                printf("\n");
            }
        }
        N--;
    }

    for(int i = 0; i <= 9; i++){
        printf(" %d", vecDes[i]);
    }

    return 0;
}