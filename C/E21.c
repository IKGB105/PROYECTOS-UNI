/*##############################################
| Nombre del programa: Ejemplo21.c
| Proposito:  Hacer revision del uso del fflush
| Fecha Nombre 
|-----------------------------------------------
| 19/10/2023 IKGB
##############################################*/

#include<stdio.h>
int fflush(FILE *stream);

int main(void){

    /*char a,b;

    printf("Introduzca el primer caracter: ");
    scanf("%c", &a);
    printf("\n");
    printf("Introduzca el segundo caracter: ");
    scanf("%c", &b);

    printf("Los valores que capturaste son: %d y %d \n", a, b);*/

    /*Esto es un incoveniente ya que la usar scanf esta es un enter 
    para saber que ya capturo al caracter por lo que guarda el salto 
    de linea en el siguiente caracter leido lo que ocaciona un error 
    en el llenado del buffer, hay que usar fflush.*/
    char a,b,c;

    printf("Introduzca el primer caracter: ");
    sscanf("%c", &a);
    printf("\n");

    printf("Introduzca el segundo caracter: ");
    sscanf("%c", &b);
    printf("\n");

    printf("Introduzca el tercer caracter: ");
    sscanf("%c", &c);
    printf("\n");

    return 0;
}