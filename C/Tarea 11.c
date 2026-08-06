/*##############################################
| Nombre del programa: Act13.c
| Proposito:  Escribe un programa que, al recibir como datos 24 números reales 
| las temperaturas registradas en 24 horas, encuentre, la temperatura promedio 
| del día, así como la temperatura máxima y la mínima con el horario indicado.
|
| Fecha Nombre 
|-----------------------------------------------
| 26/11/2023 IKGB
##############################################*/

#include <stdio.h>
float temperatura[24] = {0.5732, 1.234, 3.567, 2.876, 9.123, 4.321, 5.678, 8.765, 0.987, 6.543, 2.345, 7.890, 4.567, 1.234, 9.876, 3.456, 8.765, 2.345, 5.678, 0.987, 1.234, 6.789, 3.456, 7.890 };
int orden[24] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24};

void temperaturaPromedio();
void temperaturaMaxima();
void temperaturaMinima();

int main() {
    //Esto es si quieres meter valores eternos pero pues ya seleccione los mios
    /*printf("Ingrese los valores de temperatura: ");
    for (int i = 0; i < 24; ++i) {
        printf("\n");
        printf("Ingrese la temperatura a las %d:00 ", i + 1);
        scanf("%s", temperatura[i]);
        printf("\n");
    }*/
    temperaturaPromedio();
    temperaturaMaxima();
    temperaturaMinima();
    return 0; 
}

void temperaturaPromedio(){
    float temprom = 0.0;
    for (int j = 0; j < 24; ++j) {
        temprom += temperatura[j];
    }
    temprom /= 24;  
    printf("La temperatura promedio del dia fue: %.2f\n", temprom);
}

void temperaturaMaxima() {
    for (int i = 0; i < 23; i++) {
        for (int j = 0; j < 23 - i; j++) {
            if (temperatura[j] < temperatura[j + 1]) {
                float tempAux = temperatura[j];
                temperatura[j] = temperatura[j + 1];
                temperatura[j + 1] = tempAux;

                int ordenAux = orden[j];
                orden[j] = orden[j + 1];
                orden[j + 1] = ordenAux;
            }
        }
    }
    printf("\nLa temperatura maxima fue de: %.2f a la hora: %d:00 \n", temperatura[0], orden[0]);
}

void temperaturaMinima() {
    printf("\nLa temperatura minima fue de: %.2f a la hora %d:00 \n", temperatura[23], orden[23]);
}