/*##############################################
| Nombre del programa: Ejemplo22.c
| Proposito:  Realizar un codigo que compare una cadena de caracteres con un caracter
| Fecha Nombre 
|-----------------------------------------------
| 19/10/2023 IKGB
##############################################*/

#include<stdio.h>

//Cuenta caracteres

int main(void){

    char car, cad[50];
    int contCarac;

    puts("Ingresa la cadena de caracteres: ");
    gets(cad);

    puts("Ingresa el caracter que quieres buscar en la cadena: ");
    getc(car);

    int i = 0;
    while(cad[i] != '\0'){
        if(cad[i] == car){
            contCarac++;
        }
        i++;
    }
    printf("\nEl caracter %c se encuentra %d en la cadena", car, contCarac);

    return 0;
}