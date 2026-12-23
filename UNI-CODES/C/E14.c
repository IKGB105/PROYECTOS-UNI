/*##############################################
| Nombre del programa: E14.c
| Proposito: Ciclos de for para obtener la nomina de los salarios de profesores
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 22/09/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    int i;
    float salProf, nomUn; //salProf es = Salario de profesor y nomUm = Nomina de ina Universidad

    nomUn = 0;

    for (i = 1; i <= 15; i++)
    {
        printf("Dame el salario del profesor %d: \t", i);
        scanf("%f", &salProf);
        nomUn = nomUn + salProf;
    }
    
    printf("La nomida de la universidad es: %2f", nomUn);

    return 0;
}