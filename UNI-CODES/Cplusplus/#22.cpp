/*##############################################
| #22.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 11/04/2024 IKGB
##############################################*/
#include<iostream>
using namespace std;

class Tiempo{

    //Atributos
    int hora, min;
    //metodos
    public:
        Tiempo(int = 0, int = 0); //Implicitos
        //Sobrecarga del operador de suma + 
        Tiempo operator +(Tiempo &);
        void mostrar();
};

//Implementacion

Tiempo::Tiempo(int hora, int min){
    this->hora = hora;
    this->min = min;
}

Tiempo Tiempo::operator+(Tiempo &t){
    cout << endl << "Estamos entrando a la sobrecarga del operador de suma (+)";
    Tiempo temp;
    temp.hora = this->hora + t.hora;
    temp.min = this->min +t.min;
    
    if(temp.min >= 60){
        temp.min -= 60; // temp.minfriend = temp.min - 60
        temp.hora ++;
    }
    return temp;
}

void Tiempo::mostrar(){
    cout << endl <<  this->hora << ":" << this->min;
}

int main(){
    
    Tiempo actual(10, 48), despues(3,16), nuevo, nuevo2;
    actual.mostrar();
    despues.mostrar();
    nuevo = actual + despues;
    nuevo.mostrar();

    cin.get();
    return 0;
}   

