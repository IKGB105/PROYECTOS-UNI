#include <iostream>
 #include "herencia.hh"
 using namespace std;

 Persona :: Persona(string nombre, int edad, double ahorro)
 {
    this->nombre = nombre;
    this->edad = edad;
    this->ahorro = ahorro;
 }

//Metodos get 
int  Persona ::  getedad()
{
    this->edad = edad;
}
double Persona :: getahorro()
{
    this->ahorro = ahorro;
}
string Persona :: getnombre()
{
    this->nombre = nombre;
}

//Metodos set
void Persona :: setedad(int edad)
{
    this->edad = edad;
}
void Persona :: setahorro(double ahorro)
{
    this->ahorro = ahorro;
}

void Persona :: setnombre(string nombre)
{
    this->nombre = nombre;
}

//Metodos propios de la clase 
string Persona :: metodoPersonaPublic()
{
    return "Hola soy un metodo persona publico!! \n";
}
 
string Persona :: metodoPersonaPrivate()
{
    return "Hola soy un metodo persona publico!! \n";
}

string Persona :: metodoPersonaProtected()
{
    return "Hola soy un metodo persona publico!! \n";
}