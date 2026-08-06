/*##############################################
| T3.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 11/04/2024 IKGB
##############################################*/
#include<iostream>
using namespace std;

class Rectangulo{

    //Atributos
    float longitud, anchura;
    //metodos
    public:
        Rectangulo(float = 1, float = 1); //Implicitos

        void setlongitud(float);
        void setanchura(float);

        float getlongitud();
        float getanchura();

        float Perimetro();
        float Area();
        void ImprimirDatos();
};

//Implementacion

Rectangulo::Rectangulo(float longitud, float anchura){
    this->longitud = longitud;
    this->anchura = anchura;
}

void Rectangulo::setanchura(float anchura){
    if(anchura > 0.0 && anchura < 20.0){
        this-> anchura = anchura;
    }
    else{
        cout << endl << "Has introducido un numero menor/igual a 0 o un numero mayor/igual a 20, Intente otra vez" <<endl;
        this-> anchura = 0;
    }
}


void Rectangulo::setlongitud(float longitud){
    if(longitud > 0.0 && longitud < 20.0){
        this-> longitud = longitud;
    }
    else{
        cout << endl << "Has introducido un numero menor/igual a 0 o un numero mayor/igual a 20, Intente otra vez" <<endl;
        this-> longitud = 0;
    }
}

float Rectangulo::getanchura(){
    return this-> anchura;
}

float Rectangulo::getlongitud(){
    return this-> longitud;
}

float Rectangulo::Perimetro(){
    return this->longitud + this->longitud + this->anchura + this->anchura; 
}

float Rectangulo::Area(){
    return this->longitud *this->anchura; 
}

void Rectangulo::ImprimirDatos(){
    if(this->anchura != 0 && this->longitud !=0){
        cout << "La longitud del rectangulo es: " << this->longitud << endl ;
        cout << "La anchura del rectangulo es: " << this->anchura << endl ;
        cout << "El perimetro del rectangulo es: " << Perimetro() << endl ;
        cout << "El area del rectangulo es: " << Area() << endl ;
    }
}

int main(){
    //Puse varios ejemplos para los casos donde son menor o igual a 0 y otro donde es mayor a igual a 20 y otro normal
    Rectangulo Rect1;
    Rect1.getanchura();
    Rect1.getlongitud();
    Rect1.ImprimirDatos();

    cout << endl;
    
    Rect1.setanchura(5);
    Rect1.setlongitud(6);
    Rect1.ImprimirDatos();

    cout << endl;

    Rect1.setanchura(0);
    Rect1.setlongitud(6);
    Rect1.ImprimirDatos();

    cout << endl;

    Rect1.setanchura(5);
    Rect1.setlongitud(20);
    Rect1.ImprimirDatos();    

    cin.get();
    return 0;
}   

