/*##############################################
| #9.cpp
| Proposito: 
| Fecha Nombre
| 28/02/2024 IKGB
##############################################*/

#include<iostream>
using namespace std;

int main(){
    
    cout << "Dame la cantidad de numeros que quieres en tu vector: \t";
    int num;
    cin >> num;

    int *arrayPtr;
    arrayPtr = new int [num];

    for(int i = 0; i < num; i++){
        *(arrayPtr + i) = i;
    }

    for(int i = 0; i < num; i++){
        cout << arrayPtr[i] << " , ";
    }

    delete[]arrayPtr;

    cin.get();
    return 0;
}
