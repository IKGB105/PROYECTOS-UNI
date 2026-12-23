/*##############################################
| #6.cpp
| Proposito: Ejemplo con pointers
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 21/02/2024 IKGB
##############################################*/

#include<iostream>
using namespace std;

int main(){

    int x =3, y = 7;
    int z[5] = {2, 4, 6, 8, 10}; 
    int *xPtr = nullptr;
    
    cout << x << " " << y << endl;
    
    xPtr = &x; // a xPtr le paso la direccion de x
    cout << xPtr << endl;

    y = *xPtr;
    cout << y << endl;

    *xPtr = 1; // Modificamos la direccion osea a x 
    cout << xPtr << endl;
    cout << x << endl;

    xPtr = &z[2]; // Cambiamos la direccion del apuntador xPtr -> &z[2]
    cout << xPtr << endl;

    y = *xPtr; // y Toma el valor a donde apunta xPtr (z[2])
    cout << y << endl;

    *xPtr = 15; // Cambio el contenido a donde apunta xPtr (z[2] = 15)
    cout << *xPtr << endl;

    x = *xPtr + 5;
    cout << x << endl;

    *xPtr = *xPtr - 5; // z[2] = z[2] -5 = 10
    cout << z[2] << endl;

    ++*xPtr; //z[2] = <[2]+1
    cout << z[2] << endl;

    *xPtr += 1; // es igual a ++*xPtr;

    x = *(xPtr + 1); // x = z[3] el puntero no cambia
    cout << x << endl;

    y = *xPtr; // y = z[2] el puntero no cambia
    cout << y << endl;

    xPtr = xPtr + 1; //xPtr++
    cout << xPtr << endl;

    y = *xPtr;
    cout << y << endl;

    cin.get();
    return 0;
}
