/*##############################################
| #5.cpp
| Proposito: Ejemplo con apuntadores
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 20/02/2024 IKGB
##############################################*/

#include<iostream>
#include<string>
using namespace std;

int main(){

    int y, x;
    int *yPtr = nullptr;
    int *xPtr = nullptr;

    y = 10;
    x = 9;

    yPtr = &y;
    xPtr = &x;

    cout << *yPtr << endl;
    cout << y << endl;

    cout << yPtr << endl;
    cout << &y << endl;

    cout << x << endl;
    *xPtr = 20;
    cout << x << endl;

    cin.get();
    return 0;
}