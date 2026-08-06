/*##############################################
| Nombre del programa: Act10.c
| Proposito: al recibir como dato una cadena de caracteres formada por números y letras, en ese orden, 
| imprima en forma sucesiva cada letra tantas veces como lo indique el número que le precede. 
| Fecha Nombre 
|-----------------------------------------------
| 09/11/2023 IKGB
##############################################*/

#include <stdio.h>
#include <string.h>

int main() {
    char cadCar[100];
    int auxnum = 0;
    char auxchar = 0;

    printf("Ingresa una cadena de caracteres con números y letras: ");
    scanf("%s", cadCar);
    int longCad = strlen(cadCar);

    printf("La cadena es: ");
    for(int i = 0;i < longCad; i++){
        if (cadCar[i] >= '0' && cadCar[i] <= '9'){
            auxnum = cadCar[i] - '0';
        }

        if (cadCar[i] >= 'a' && cadCar[i] <= 'z'){
            auxchar = cadCar[i];
            for(int j = 0; j<auxnum; j++){
                printf("%c", auxchar);
            }
            auxnum = 0;
        }
    }
}