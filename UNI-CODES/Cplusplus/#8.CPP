/*##############################################
| #8.cpp
| Proposito: Calloc y free
| Fecha Nombre
| 26/02/2024 IKGB
##############################################*/

#include<iostream>
#include"stdlib.h"
using namespace std;

int main(){

    int *xPtr = nullptr, sum = 0;
    xPtr = (int *)calloc(10, sizeof(int));

    if (xPtr == nullptr){
        cerr << "Error! memory no reservada";
        return 1;
    }

    cout << "Acumulando los valores de la memoria" << endl;

    for(int i = 0; i < 10; i++){
        *(xPtr + i) = i;
        sum+= *(xPtr + i);
        cout << "Suma = " << sum << endl;
    }
    cout << "Suma = " << sum;
    
    free(xPtr);
    cin.get();
    return 0;
}