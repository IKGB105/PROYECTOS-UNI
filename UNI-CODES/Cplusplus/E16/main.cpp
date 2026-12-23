/*##############################################
| main.cpp
| Proposito: Ejemplo de constructores
| Fecha Nombre
| 20/03/2024 IKGB
##############################################*/
#include<iostream>
#include"automovil.cpp"
using namespace std;

int main(){
    Automovil carro1, carro2("Mazda", "2", 2018, "Rojo", 126000.50, "Manual");
    carro2.imprimirAuto();
    carro1.setMarca("Chevrolet");
    carro1.SetYear(2023);
    carro1.setModelo("Corvette");
    carro1.imprimirAuto();

    cout << endl << carro2.getModelo();
    cin.get();
    return 0;
}


