/*##############################################
| Nombre del programa:GarciaB.c
| Proposito: Examen #2
| Fecha Nombre 
|-----------------------------------------------
| 25/10/2023 IKGB
##############################################*/
int valVec, n = 20, x = 0, j = 0;
int Array[20];

int main(){
    printf("Bienvenido a el programa de ordenamiento, porfavor introdusca 20 numeros que quiere acomodar: ");

    for (int i = 0; i < n; i++) {
        printf("\nIngrese número que va a ir en la posicion %d en el vector: ", i);
        scanf("%d", &valVec);
        Array[i] = valVec;
        }
    int i = 1;
    while(i < n){
        x = Array[i];
        j = i -  1;
        while (j >= 0 && Array[j] > x){
            Array[j+1] = Array[j];
            j = j-1;
            for (int i = 0; i < n; i++) {
                printf("%d ", Array[i]);
                }
            printf("\n");
        }
        Array[j+1] = x;
        i = i + 1;
    }

    printf("\nArray ordenado:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", Array[i]);
    }
    return 0;
}
/*   i ← 1
while i < length(A)
    x ← A[i]
    j ← i - 1
    while j >= 0 and A[j] > x
        A[j+1] ← A[j]
        j ← j - 1
    end while
    A[j+1] ← x
    i ← i + 1
end while*/