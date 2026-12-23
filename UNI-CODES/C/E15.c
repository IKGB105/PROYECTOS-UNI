/*##############################################
| Nombre del programa: E15.c
| Proposito: Suma de pagos
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 27/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    float pagoEf, sumaPag = 0;
    printf("Dame el primer pago: ");
    scanf("%f", &pagoEf);
    while (pagoEf != 0)
    {
        sumaPag = sumaPag + pagoEf;
        printf("Dame el siguiente pago: ");
        scanf("%f", &pagoEf);
    }
    printf("\nLa suma total de pagos del mes es: %2.f", sumaPag);

}