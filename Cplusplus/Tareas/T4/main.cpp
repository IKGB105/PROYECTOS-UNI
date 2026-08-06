/*##############################################
| main.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 25/04/2024 IKGB
##############################################*/
#include<iostream>
#include"complejo.cpp"
using namespace std;

int main() {

    cout << "------------------------ Impresion de numeros complejos ------------------------" << endl;

    complejo *c1 = new complejo(1.0, 1.0);
    complejo *c2 = new complejo(2.0, 2.0);
    complejo *c3;
    
    c3 = c1->sumar(c2);
    c3->toString();

    c3 = c1->restar(c2);
    c3->toString();

    c3 = c1->dividir(c2);
    c3->toString();

    c3 = c1->multiplicar(c2);
    c3->toString();

    c3 = c1->multiplicar(3.5);
    c3->toString();
    
    if (c2->equals(c3)) {
        cout << endl << "Los números complejos c2 y c3 son iguales." << endl;
    } else {
        cout << endl << "Los números complejos c2 y c3 son distintos." << endl;
    }

    cout << endl << "------------------------------- Fin del programa -------------------------------";
    
    delete c1;
    delete c2;
    delete c3;

    cin.get();
    return 0;
}
