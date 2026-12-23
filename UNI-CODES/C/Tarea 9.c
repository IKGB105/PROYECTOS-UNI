/*##############################################
| Nombre del programa: Act11.c
| Proposito: Escribe un programa que, al recibir como dato una línea de texto, escriba esa línea en forma inversa.
| Fecha Nombre 
|-----------------------------------------------
| 09/11/2023 IKGB
##############################################*/

#include <stdio.h>
#include <string.h>

int main() {
    printf("Ingrese la linea/oracion que desea invertir: ");
    
    char linText[500];
    gets(linText); 
    
    int longitudText = strlen(linText); 

    printf("Esta es la linea/oracion invertida: ");

    for (int i = longitudText - 1; i >= 0; i--) 
        printf("%c", linText[i]); 

    printf("\n");

    return 0;
}
