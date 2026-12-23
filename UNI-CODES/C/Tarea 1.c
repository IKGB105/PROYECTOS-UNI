/*##############################################
| Nombre del programa: Act2.c
| Proposito: Actividad #2 de taller de proramacion
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 20/09/2023 IKGB
##############################################*/

#include <stdio.h>
#include<stdlib.h>

int main(void)
{
    float FX;
    int Y;
    printf("Ingrese numero a evaluar \n");
    scanf("%d", &Y);

    if ((0 <= Y) && (Y <= 10)) {
        FX=((4/Y)-Y);
        printf("1.- %f \n", FX);
    }

    if (11 < Y && Y <= 25) {
        FX=(Y*Y*Y) - 12;
        printf("2.- %f \n", FX);
    }

    if (25 < Y && Y <= 50)  {
        FX=((Y*Y) + (Y*Y*Y) - 18);     
        printf("3.- %f \n", FX);
    }
        
    if (Y > 50 || Y < 0) {
        FX=0;
        printf("4.- %f \n", FX);
    }
    

}