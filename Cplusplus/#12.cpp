/*##############################################
| #12.cpp
| Proposito: Ejemplo clase C++
| Fecha Nombre
| 06/03/2024 IKGB
##############################################*/

#include <iostream>
using namespace std;

class Caja{
    private: 
        double largo, ancho, alto;
        // Estos son mis metodos de mi clase
    public: 
        //Toda clase debe tener como minimo un constructor
        Caja(double largo = 0.0, double ancho = 0.0, double alto = 0.0); // Constructor

        // Interfas
        double volumenCaja();
};

Caja::Caja(double largo = 0.0, double ancho = 0.0, double alto = 0.0){
}

//Implementacion 
double Caja::volumenCaja(){
    return largo*ancho*alto;
}

int main(){
    Caja obj;
    cout << obj.volumenCaja();
    cin.get();
    return 0;
}
