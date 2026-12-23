#ifndef PERSONA__HH
#define PERSONA__HH
#include<iostream>
using namespace std;

class Persona{
    private:
        double ahorro;
    
    protected:
        int edad;
        string nombre;
    
    //metodos
    public:
        //Constructor de Persona
        Persona(string = "", int = 0, double = 0.0);
        //Metodos get y set
        string getNombre();
        int getEdad();
        double getAhorro();

        void setNombre(string);
        void getEdad(int);
        void getAhorro(double);

        //metodos propios de la clase
        string metodoPersonaPublic();
    
    private: 
        string metodoPersonaPrivate();

    protected:
        string metodoPersonaProtected();

};

#endif