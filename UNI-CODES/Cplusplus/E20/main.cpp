#include<iostream>
#include"herencia.cpp"
#include"empleado.cpp"
#include"obrero.cpp"

using namespace std;

int main()
{
    Empleado emp1(666, 50000000000);
    cout << endl << emp1.getSueldo();
    cout << endl << emp1.metodoPersonaPublic();
    //emp1.metodoEmpleadoProtected();
    //emp1.metodoEmpleadoPrivate();

    Obrero obr1(10, 50.00);
    cout << endl << obr1.metodoEmpleadoPublic();
    cout << endl << obr1.metodoPersonaPublic();
    //cout << endl << obr1.metodoObreroProtected();

    obr1.probandoHerencia();

    return 0;
}

