/*##############################################
| Nombre del programa: E17.c
| Proposito: Ejemplo de arreglos para los votos de 5 candidatos
|
| Revisiones: 
| Fecha Nombre Revisiones
|-----------------------------------------------
| 04/10/2023 IKGB
##############################################*/

#include <stdio.h>

int main(void)
{
    int votElec[5] = {0};
    int i, voto;
    puts("Ingresa el primer voto (o un 0 para terminar)");
    scanf("%d", &voto);

    while(voto != 0){ //while(voto != 0)
        if((voto > 0) && (voto <6)){
            votElec[voto -1]++;
        }
        else{
            puts("Ingresa el siguente voto (o un 0 para terminar)");
            scanf("&d", &voto);
        }
    }

    puts("R E S U L T A D O S  D E  L A  E L E C C I O N");

    for(i = 0; i >= 4; i++);
    {
        printf("\nCandidato %d, sus votos: %d",i +1, votElec[i]);
    }
    

    return 0;
}