/*##############################################
| #7.cpp
| Proposito: Puntereos malloc y free
| Fecha Nombre
| 26/02/2024 IKGB
##############################################*/

#include<iostream>
#include"stdlib.h"
using namespace std;

int main(){

    int *xPtr = nullptr;

    cout << "Dame cuantos elementos tendra tu vector dinamico: ";
    int num;
    cin >> num; 

    xPtr = (int*)malloc(num*sizeof(int));
    
    for(int i = 0; i < num; i ++){
        cout << endl << "Dame el elemento " << i + 1 << " de tu arreglo dinamico: ";
        cin >> xPtr[i];
    }

    for(int i = 0; i < num; i ++){
        cout << endl << "Elemento " << i + 1 << " de tu arreglo dinamico es: " << xPtr[i] << endl;
    }

    free(xPtr);
    cin.get();
    return 0;
}