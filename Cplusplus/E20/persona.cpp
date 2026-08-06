#include"persona.hh"
#include<iostream>
using namespace std;

Persona::Persona(string nombre = "", int edad = 0, double ahorro =0.0){
    this -> nombre = nombre;
    this -> edad = edad;
    this -> ahorro = ahorro;
}

string Persona::getNombre(){
    return this -> nombre;
}

int Persona::getEdad(){
    return this -> edad;
}

double Persona::getAhorro(){
    return this -> ahorro;
}

void Persona::setNombre(string nombre){
    this -> nombre = nombre;
}
    
void Persona::getEdad(int edad){
    this -> edad = edad;
}

void Persona::getAhorro(double ahorro){
    this -> ahorro = ahorro;
}

        //metodos propios de la clase
string Persona::metodoPersonaPublic(){
    return "soy un metodo Persona publica!! \n";
}
    
string Persona::metodoPersonaPrivate(){
    return "soy un metodo Persona privada!! \n";
}

string Persona::metodoPersonaProtected(){
    return "soy un metodo Persona Protegida!! \n";
}

