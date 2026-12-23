/*##############################################
| Nombre del programa: Act9.c
| Proposito: Determine si el caracter correspondiente a la posición dada es una letra minúscula
| Fecha Nombre 
|-----------------------------------------------
| 09/11/2023 IKGB
##############################################*/

#include <stdio.h>

int main() {
    char CAD[50];
    printf("Introdusca una cadena de caracteres: ");
    scanf("%s", CAD);

    int pos;
    printf("Ingresa cual caracter que desea comprobar: ");
    scanf("%d", &pos);

    if (pos < 100 && pos >= 0) {
        char car = CAD[pos];

        if ( car <= 'z' && car >= 'a' ) 
            printf("El caracter en la posición %d es una letra minúscula.\n", pos);
        
        else 
            printf("El caracter en la posición %d no es una letra minúscula.\n", pos);
    }

    return 0;
}
