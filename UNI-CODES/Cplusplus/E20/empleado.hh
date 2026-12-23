#ifndef EMPLEADO_HH
#define EMPLEADO_HH
#include<iostream>
using namespace std;
#include"herencia.hh"

class Empleado: public Persona //Empleado hereda caracteristics de persona 
{
    //atributos
    protected: 
        int id;
        double sueldo;
    //metodos
    public:
    //constructor
        Empleado(int id = 0, double sueldo = 0.0);

        //get
        int getId();
        double getSueldo();

        //set
        void setId (int);
        void setSueldo(double);

        string metodoEmpleadoPublic();
    private: 
        string metodoEmpleadoPrivate();
    protected:
        string metodoEmpleadoProtected();

};
#endif