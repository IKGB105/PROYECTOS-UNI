/*##############################################
| main.cpp
| Proposito: Ejemplo de constructores
| Fecha Nombre
| 11/03/2024 IKGB
##############################################*/
#include<iostream>
#include"Circulo.cpp"
using namespace std;

int main(){

    Circulo obj1, obj2(5), obj3;
    cout << obj1.getRadio() << endl;
    cout << "El area del circulo 2 es: " << obj2.calcularArea() << endl;
    cout << "La circunferencia del circulo 2 es: " << obj2.calcularCircunferencia() << endl;
    cout << obj3.getRadio() << endl;
    
    obj1.setRadio(10);
    cout << "El radio del circulo 1 es: " << obj1.getRadio() << endl;

    obj3.setRadio(15);
    cout << "El radio del circulo 3 es: " << obj3.getRadio() << endl;
    cin.get();
    return 0;
}