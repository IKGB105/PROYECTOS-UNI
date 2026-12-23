// Ejemplo con getch, 
// IKGB

// Librerias
#include<stdio.h>
#include<curses.h>

int main(){

    char c1, c3;
    // Uso de getch()
    puts("Presiona cualquier tecla....");
    c1 = getch();
    printf("Presionaste: %c", c1);

    // Uso de getche()
    puts("\n Presiona otra tecla....");
    //c2 = getche();
    //printf("Presionaste: %c", c2);

    // Uso de getchar()
    puts("\n Presiona otra tecla....");
    c3 = getchar();
    printf("Presionaste: %c", c3);

    return 0;
}