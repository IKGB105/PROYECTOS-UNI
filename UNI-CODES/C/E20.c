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
    int nV;
    int aux1;
    int N, N2, valVec = 0;
    printf("Ingrese cantidad de numeros que quiere acomodar: ");
    scanf("%d", &N);
    nV = N;
    int vecDes[nV];
    N2 = nV;

    while(N2 > 0){
        for(int i = 0; i <= N-1; i++){
            printf("Ingrese numero que va ir en el vector : ");
            scanf("%d", &valVec);
            vecDes[i] = valVec;
            printf("%d \n", N2);
            printf("%d \n", i);
            N2--;
        }
        
    }
    printf("Se va a imprimir n: %d", N);

   for(int i = 0; i <= N; i++){
        printf("\n %d", vecDes[i]);
    }

    while(N){
        for(int i = 0; i <=nV; i++){
            if(vecDes[i] > vecDes[i+1]){
                aux1 = vecDes[i+1];
                vecDes[i+1] = vecDes[i];
                vecDes[i] = aux1;
                printf("\n");
                for(int i = 0; i <= 9; i++){
                    printf(" %d", vecDes[i]);
                    }
            }
        }
        N--;
    }

    printf("\n");
    for(int i = 0; i <= nV; i++){
        printf(" %d", vecDes[i]);
    }

    return 0;
}