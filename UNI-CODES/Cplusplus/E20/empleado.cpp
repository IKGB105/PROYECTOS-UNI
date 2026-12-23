#include <iostream>
 #include "empleado.hh"
 using namespace std;

 Empleado::Empleado(int id, double sueldo)
 {
    this->id = id;
    this->sueldo = sueldo;
 }

//get
int Empleado:: getId()
{
    return this->id;
}
double Empleado::getSueldo()
{
    return this->sueldo;
}

        //set
void Empleado::setId (int)
{
    this->id = id;
}
void Empleado:: setSueldo(double)
{
    this->sueldo = sueldo;
}

string Empleado::metodoEmpleadoPublic()
{
    return "Hola soy un metodo empleado publico!! \n";
}
string Empleado::metodoEmpleadoPrivate()
{
    return "Hola soy un metodo empleado privado!! \n";
}

string Empleado:: metodoEmpleadoProtected()
{
    return "Hola soy un metodo empleado protegido!! \n";
}