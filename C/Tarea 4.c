/*##############################################
| Nombre del programa: Act5.c
| Proposito: Calcule y escriba el número de calificaciones que hay en cada uno de los rangos con for
| Fecha Nombre 
|-----------------------------------------------
| 18/10/2023 IKGB
##############################################*/

#include <stdio.h>

// Rangos = 0 - 3.99, 4 - 5.99, 6 - 7.99, 8 - 8.99, 9 -10

int main()
{   
    float CALF;
    int ENT, count1 = 0, count2 = 0, count3 = 0, count4 = 0, count5 = 0;
    printf("Ingrese la cantidad de calificaciones que se desea evaluar: ");
    scanf("%d", &ENT);

    for(int i = 0; i < ENT; i++){
        printf("Ingrese la calificacion que se desea evaluar: ");
        scanf("%f", &CALF);
        if(CALF <= 3.99){
            count1++;
        }
        if(CALF >= 4 && CALF <= 5.99){
            count2++;
        }
        if(CALF >= 6 && CALF <= 7.99){
            count3++;
        }
        if(CALF >= 8 && CALF <= 8.99){
            count4++;
        }
        if(CALF >= 9 && CALF <= 10){
            count5++;
        }
    }
    printf("\nCalificaiones en el rango 0 - 3.99: %d", count1);
    printf("\nCalificaiones en el rango 4 - 5.99: %d", count2);
    printf("\nCalificaiones en el rango 6 - 7.99: %d", count3);
    printf("\nCalificaiones en el rango 8 - 8.99: %d", count4);
    printf("\nCalificaiones en el rango 9 - 10: %d", count5);

}