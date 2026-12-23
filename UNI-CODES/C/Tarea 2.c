/*##############################################
| Nombre del programa: Act4.c
| Proposito: Calcular e imprimir el costo total de una llamada telefónica, considerando tanto la zona como la duración de la llamada.
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 05/10/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    // Scanear la region y tiempo
    int region = 0;
    float tiempo = 0, valor = 0;

    printf("PTarifa: ");
    printf("Clave                 Zona         Precio");
    printf("\n1                 Estados Unidos   0.13");
    printf("\n2                 Canada           0.11");
    printf("\n5                 America del Sur  0.22");
    printf("\n6                 America Central  0.19");
    printf("\n7                 Mexico           0.17");
    printf("\n9                 Europa           0.17");
    printf("\n10                Asia             0.20");
    printf("\n15                Africa           0.39");
    printf("\n20                Oceania          0.28\n");
    printf("Porfavor ingrese la region a la que pertence la llamada: ");
    scanf("%d", &region);

    printf("\nPorfavor ingrese el tiempo que duro la llamada: ");
    scanf("%f", &tiempo);

    switch (region)
    {
        case 1: // USA
            printf("\nHa seleccionado a: Estados Unidos\n");
            valor = (0.13 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 2: // Canada
            printf("\nHa seleccionado a: Canada\n");
            valor = (0.11 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 5: // America del Sur
            printf("\nHa seleccionado a: America del Sur\n");
            valor = (0.22 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;

        case 6: // America Central
            printf("\nHa seleccionado a: America Central\n");
            valor = (0.19 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 7: // Mexico
            printf("\nHa seleccionado a: Mexico\n");
            valor = (0.17 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 9: // Europa
            printf("\nHa seleccionado a: Europa\n");
            valor = (0.17 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 10: // Asia
            printf("\nHa seleccionado a: Asia\n");
            valor = (0.20 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;

        case 15: // Africa
        printf("\nHa seleccionado a: Africa\n");
            valor = (0.39 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
        
        case 20: // Oceania
            printf("\nHa seleccionado a: Oceania\n");
            valor = (0.28 * tiempo);
            printf("\nEl valor es: %6.4f", valor);
            break;
    }
}