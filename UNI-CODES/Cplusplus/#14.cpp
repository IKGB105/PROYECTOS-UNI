/*##############################################
| #14.cpp
| Proposito: Ejemplo de constructores
| Fecha Nombre
| 11/03/2024 IKGB
##############################################*/
#include<iostream>
using namespace std;
const float pi = 3.141592; 
class Circulo{

    //Atributos
    private:
        float radio;

    //Metodos (Interfaz)
    public:
        Circulo(float radio = 0.0);
        
        //Circulo();  EL constructor por Default 

        float getRadio(); // Metodo get
        void setRadio(float); // Metodo set 

        //Metodos propios de la clase
        float calcularArea();
        float calcularCircunferencia();
};

// Implementaciones de mi clase
Circulo::Circulo(float radio){ //:: es el operador de resolucion de alcance
    this->radio = radio;
}

float Circulo::getRadio(){
    return this->radio;
}

void Circulo::setRadio(float radio){
    this->radio = radio;
}

float Circulo::calcularArea(){
    return pi*this->radio*this->radio;
}

float Circulo::calcularCircunferencia(){
    return 2*pi*this->radio;
}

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
