/*##############################################
| #10.cpp
| Proposito: Estructuras dinamicas
| Fecha Nombre
| 29/02/2024 IKGB
##############################################*/

#include<iostream>
using namespace std;

struct Data
{
    int *xPtr = nullptr; //nullptr es el vacio
};

int main()
{
    cout <<"Dame cuantos numeros quieres resevar en tu estructura dinamica"<<endl;
    int num;
    cin>>num;

    Data nuevo;
    nuevo.xPtr = new int[num];

    for (int i = 0; i < num; i++)
        *(nuevo.xPtr + i) = i;

    for (int i = 0; i < num; i++)
        cout << endl<< nuevo.xPtr[i];
    delete[] nuevo.xPtr;
    
    cin.get();
    return 0;
}