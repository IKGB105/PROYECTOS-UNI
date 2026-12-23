/*##############################################
| E24 -- main.cpp
| Proposito: Sobrecarga de operadores cin cout 
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 30/04/2024 IKGB
##############################################*/

#include<iostream>
#include"flujo.cpp"
using namespace std;

int main(){

    Coordenada obj1, obj2, obj3(5, 6);
    cout << endl << "Capturando con dos lineas de cin Independientes!!";
    cout << endl << "Dame los datos para el obj1: ";
    cin >> obj1; //operator >> (cin, obj1)
    
    cout << endl << "Dame los datos para el obj2: ";
    cin >> obj2;

    cout << endl << obj1;
    cout << endl << obj2;
    cout << endl <<obj3;

    cout << endl << "Coordenadas del obj1 (x, y): " << obj1 << endl;

    cout << endl << "Coordenadas del obj1 (x, y): ";
    operator << (cout, obj2);

    //En cascada
    cout << endl << "Capturando en cascada 2 datos!";
    cin >> obj1 >> obj2;

    //Imprimir en cascada
    cout << endl << "Imprimiendo en cascada";
    cout << obj1 << obj2;

    cin.get();
    return 0;
}

// Entonces una sobrecarga ya sea de funciones o de operadores me indica que le puedo 
// asignar mas tareas para que las desempñe correctamente