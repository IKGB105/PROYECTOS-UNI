/*##############################################
| Nombre del programa: Tarea2.c
| Proposito: Realiza un código donde ejemplifiques las funciones de E/S con formato (printf y scanf) 
| y sin formato (puts, putchar, gets, getch, getche, getchar), el código es libre siempre 
| y cuando especifiques el uso de cada una de las funciones mencionadas.
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 16/09/2023 IKGB
##############################################*/

//Nota: Profe a mi no me funcionan gets, getch, getche, getchar por usar linux y me base en los apuntes de clase para hacer la tarea

#include<stdio.h>

int main(){
    //Crear variables para guardar numeros de todo tipo
    float z1, z2, z3, z4, z5, z6;

    //Imprimir un texto pidiendo dos valores de numeros reales 
    printf("Dame dos valores reales");
    
    //Escanear la input del individuo y almacenarlas en las variables z1 y z2
    scanf("%f %f", &z1, &z2);

    //Imprimir lo que tienen dentro las variables z1 y z2
    printf("\nTus vaalore son: Valor1 = %f Valor 2 = %f", z1, z2); 

    // La funcion puts es en si una funcion que pone strings 
    puts("\nHello World ");

    // La funcion puts es en si una funcion que pone caracteres o chars 
    printf("\nSe va a poner el caracter A: \n");
    putchar('A');
    printf("\n");

    //En cambio gets es una funcion que pide un string 
    z3 = gets();
    //Imprime el string z3
    printf("El valor del string que puso es: %s", z3);

    //Getch es una funcion que pide un caracter pero no muestra en pantalla el caracterer 
    z4 = getch();
    //Imprime el caracter z4
    printf("El valor del caracter que introdujo es: %c", z4);

    //Getche es una funcion que pide un caracter y muestra en pantalla el caracterer 
    z5 = getche();
    //Imprime el caracter z5
    printf("El valor del caracter que introdujo es: %c", z5);

    //Getchar es una funcion que pide un caracter y hace un barrido al detectar que ya no hay entrada 
    z6 = getchar();
    //Imprime el caracter z6
    printf("El valor del caracter que introdujo es: %c", z6);

    return 0;
}