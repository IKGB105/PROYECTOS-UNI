/*##############################################
| Nombre del programa: Act8.c
| Proposito: Búsqueda secuencial en arreglos desordenados
| Fecha Nombre 
|-----------------------------------------------
| 24/10/2023 IKGB
##############################################*/
#include <stdio.h>

int main() {
    int N, valVec = 0, num, cont = 0;

    printf("Ingrese el número que desea buscar: ");
    scanf("%d", &num);

    printf("Ingrese la cantidad de números que quiere acomodar: ");
    scanf("%d", &N);

    int vecDes[N];

    for (int i = 0; i < N; i++) {
        printf("Ingrese el número que irá en el vector: ");
        scanf("%d", &valVec);
        vecDes[i] = valVec;
            if (num == vecDes[i]) 
                cont++;
    }

    for (int i = 0; i < N; i++) {
        if (num == vecDes[i])
            printf("El número %d se encontró en la posicion %d del arreglo.\n", num, i);
    }

    if (cont != 0) 
        printf("El número %d se encontró %d veces en el arreglo.\n", num, cont);
    
    else 
        printf("El número %d no se encontró en el arreglo.\n", num);

    return 0;
}
