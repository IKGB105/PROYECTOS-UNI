#include <stdio.h>

int main() {
    int nV;
    int N, valVec = 0;
    printf("Ingrese cantidad de números que quiere acomodar: ");
    scanf("%d", &N);
    nV = N;
    int vecDes[nV];
    int vec2[nV];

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
        }
    }

    printf("\nArray ordenado:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", vecDes[i]);
        vec2[i] = vecDes[i];
    }
    return 0;
}
