/*##############################################
| #11.cpp
| Proposito: Estructuras dinamicas
| Fecha Nombre
| 29/02/2024 IKGB
##############################################*/

#include <iostream>
using namespace std;

int cuadradoValor(int);
void cuadradoPuntero(int *);
void cuadradoReferencia(int &);

int main (){
    int x = 2, y = 3, z = 4;
    cout << "x = " << x;
    cout << "x cuadrado por valor: " << cuadradoValor(x) << endl;
    cout << "x = " << x << " Antes de la llamada de la funcion \n";
    cout << "y = " << y << " Valor devuelto por cuadradoValor" << cuadradoValor(x) << "\nx = ";

    cuadradoPuntero(&y);

    cout << "y = " << y << " Desdepues de la llamada a la funcion cuadradoPuntero\n";
    cout << "z = " << z << " Antes de la llamada a la funcion cuadradoReferencia\n";

    cuadradoReferencia(z);

    cout << "z = " << z << " Despues de la llamada a la funcion cuadradoReferencia\n";

    cin.get();
    return 0;
}

int cuadradoValor(int a){
    return a *= a; //Argumento de la llamada no modificada
}

void cuadradoPuntero(int *bPtr){
    *bPtr *= *bPtr; // Argumento de llamada modificado
}

void cuadradoReferencia(int &cRef){
    cRef *= cRef;
}