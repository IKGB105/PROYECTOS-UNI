/*##############################################
| Nombre del programa: Act7.c
| Proposito:  Escribe un programa en C que, al recibir 
| como dato un arreglo unidimensional desordenado de N 
| enteros, obtenga como salida ese mismo arreglo pero sin los elementos repetidos.
| Fecha Nombre 
|-----------------------------------------------
| 19/10/2023 IKGB
##############################################*/
#include <stdio.h>

int main() {
    int nV;
    int N, valVec = 0;
    printf("Ingrese cantidad de números que quiere acomodar: ");
    scanf("%d", &N);
    nV = N;
    int vecDes[nV];

    for (int i = 0; i < N; i++) {
        printf("Ingrese número que va a ir en el vector: ");
        scanf("%d", &valVec);
        vecDes[i] = valVec;
    }

    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (vecDes[j] > vecDes[j + 1]) {
                int aux1 = vecDes[j + 1];
                vecDes[j + 1] = vecDes[j];
                vecDes[j] = aux1;
            }
            else 
            {
                if(vecDes[j] == vecDes[j + 1])
                {vecDes[j] = 999;}
            }
        }
    }

    printf("\nArray ordenado:\n");
    for (int i = 0; i < N; i++) {
        if(vecDes[i] != 999){
            printf("%d ", vecDes[i]);
        }
    }

    return 0;
}
