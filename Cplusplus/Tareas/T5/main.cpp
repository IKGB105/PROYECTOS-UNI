/*##############################################
| main.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 26/04/2024 IKGB
#############################################*/
#include<iostream>
#include"fecha.cpp"
using namespace std;

int main() {
    cout << "------------------- Las fechas se van a imprimir dia/mes/año -------------------" << endl;
    
    Fecha fecha2(15,3, 2024);
    fecha2.mostrarFecha();
    
    Fecha fecha1(10,20,30);
    fecha1.mostrarFecha();

    fecha1.setDia(6);
    fecha1.setMes(5);
    fecha1.setAnio(7);
    fecha1.mostrarFecha();

    fecha2.setAnio(2099);
    fecha2.mostrarFecha();

    cin.get();
    return 0;
}