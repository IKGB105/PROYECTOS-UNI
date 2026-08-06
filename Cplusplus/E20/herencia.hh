#ifndef HERENCIA_HH
#define HERENCIA_HH
#include<iostream>
using namespace std;

class Persona
{
    // Atributos
    private:
        double ahorro;
    protected:
        int edad;
        string nombre;
    // Metodos
    public:
    // Constructor
        Persona(string nombre ="", int edad = 0, double ahorro = 0.0);
    //Metodos get y set
        int getedad();
        double getahorro();
        string getnombre();
        void setedad(int);
        void setahorro(double);
        void setnombre(string);
        
        //Metodos propios de la clase
        string metodoPersonaPublic();
    private:
        string metodoPersonaPrivate();
    protected:
        string metodoPersonaProtected();
        

};


#endif
