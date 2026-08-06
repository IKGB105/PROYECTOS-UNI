// Ejemplo con gets
// IKGB

// Librerias
#include<stdio.h>

int main(){

    char cadena[20]; //Declaramos una cadena de 20 caracteres 

    printf("\n Ingresa cadena de no mas de 20 caracteres: ");
    gets(cadena); // Guardamos la cadena de caracteres en cadena
    printf("\n");
    printf("La cadena que ingresaste es: ");
    puts(cadena); // La cadena la mostramos en pantalla
    printf("\n");
    printf("La cadena que ingresaste es %s", cadena);

    return 0;
}