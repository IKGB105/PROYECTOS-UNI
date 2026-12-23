// Constatnes, Variables, Printf, Putchar, puts y scanf
// IKGB

#include<stdio.h>
// Constantes se declaran de manera global y siempre se inicializan (Se asigna un valor)
// Variables Globales (Todo el codigo completo puede hacer uso de ellas)

#define pi = 3.141592; // Esto tambien es una constatne
const float euler = 2.71828;
const float grav = 9.81;
const long veLuz = 299792458;

int numA, numB, numC; // Tambien pueden ser long o short
float numFA, numFB, numFC; // Tambien pueden ser double

char chA, chB, chC;

int main(){

    // Variables locales del main que solo se pueden usar dentro de la funcion
    int num1 = 16;
    short num2 = 45;
    long num3 = 13452;
    long dist; 

    puts("Dame la distancia de la tierra a la luna ");
    scanf("%ld" , &dist);
    
    numFA = dist/veLuz;
    
    printf("El tiempo que te llevaria ir de la tierra a la luna es: %lf", numFA);

    return 0;
}