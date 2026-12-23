// Operadores logicos
// IKGB
// Librerias
#include <stdio.h>

// int suma(int a, int b);

// Funcion Principal
int main (void) // Void main | Tipo (De retorno de la funcion) Main (Tipo de argumentos que recibe)
{
    int x,y,z;
    char a,b;

    //Conjuncion (AND &&)
    x = (40 > 5) && (6 >1); // Si 40 es mayor que 5 y 6 es mayor que 5     
    printf("El valor de x es %d" ,x);
    printf("\n");

    // Disyuncion (OR ||) 
    y = (79 < 1) || (10 > 3); // Si 79 es menor que 1 o 10 es mayor que 3 entonces y = 1 si no lo es y = 0
    printf("El valor de y es %d" ,y);
    printf("\n");

    //Negacion (NOT !)
    z = (!(25>10)); // Si 25 es mayor que 10 entonces es 1 pero se hace una negación

    //Operador ==
    a = ('A' == 'B'); // Si el caracter A es igual al caracter B entonces a 
    b = ('b' != 98); // Si caracter b es igual al numero 98 b = 0

    return 0;
}

int suma(int a, int b){
    
    return a + b;
}
